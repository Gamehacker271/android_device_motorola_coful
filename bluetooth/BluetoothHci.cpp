/*
 * Copyright 2022 The Android Open Source Project
 * Copyright 2024-2025 NXP
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "android.hardware.bluetooth.service.mediatek"

#include "BluetoothHci.h"

#include <cutils/properties.h>

#include "log/log.h"
#include "vendor_interface.h"

using namespace ::android::hardware::bluetooth::hci;
using namespace ::android::hardware::bluetooth::async;
using aidl::android::hardware::bluetooth::Status;

namespace aidl::android::hardware::bluetooth::impl {

void OnDeath(void* cookie);
std::optional<std::string> GetSystemProperty(const std::string& property) {
    std::array<char, PROPERTY_VALUE_MAX> value_array{0};
    auto value_len = property_get(property.c_str(), value_array.data(), nullptr);
    if (value_len <= 0) {
        return std::nullopt;
    }
    return std::string(value_array.data(), value_len);
}
bool starts_with(const std::string& str, const std::string& prefix) {
    return str.compare(0, prefix.length(), prefix) == 0;
}

class BluetoothDeathRecipient {
  public:
    BluetoothDeathRecipient(BluetoothHci* hci) : mHci(hci) {}

    void LinkToDeath(const std::shared_ptr<IBluetoothHciCallbacks>& cb) {
        std::lock_guard<std::mutex> guard(mDeathMutex);
        if (clientDeathRecipient_ != nullptr) {
            if (mCb != nullptr) {
                AIBinder_unlinkToDeath(mCb->asBinder().get(), clientDeathRecipient_, this);
            }
            AIBinder_DeathRecipient_delete(clientDeathRecipient_);
            clientDeathRecipient_ = nullptr;
        }
        mCb = cb;
        has_died_ = false;
        clientDeathRecipient_ = AIBinder_DeathRecipient_new(OnDeath);
        auto linkToDeathReturnStatus = AIBinder_linkToDeath(
                mCb->asBinder().get(), clientDeathRecipient_, this /* cookie */);
        LOG_ALWAYS_FATAL_IF(linkToDeathReturnStatus != STATUS_OK,
                            "Unable to link to death recipient");
    }

    void UnlinkToDeath(const std::shared_ptr<IBluetoothHciCallbacks>& cb) {
        std::lock_guard<std::mutex> guard(mDeathMutex);
        if (clientDeathRecipient_ != nullptr) {
            auto target = (mCb != nullptr) ? mCb : cb;
            if (target != nullptr) {
                AIBinder_unlinkToDeath(target->asBinder().get(), clientDeathRecipient_, this);
            }
            AIBinder_DeathRecipient_delete(clientDeathRecipient_);
            clientDeathRecipient_ = nullptr;
        }
        mCb = nullptr;
    }

    void serviceDied() {
        {
            std::lock_guard<std::mutex> guard(mDeathMutex);
            if (mCb != nullptr && !AIBinder_isAlive(mCb->asBinder().get())) {
                ALOGE("Bluetooth remote service has died");
            } else {
                ALOGE("BluetoothDeathRecipient::serviceDied called but service not dead");
                return;
            }
            has_died_ = true;
        }
        mHci->close();
    }

    BluetoothHci* mHci;
    std::shared_ptr<IBluetoothHciCallbacks> mCb;
    AIBinder_DeathRecipient* clientDeathRecipient_{nullptr};

    bool getHasDied() {
        std::lock_guard<std::mutex> guard(mDeathMutex);
        return has_died_;
    }

  private:
    std::mutex mDeathMutex;
    bool has_died_{false};
};

void OnDeath(void* cookie) {
    auto* death_recipient = static_cast<BluetoothDeathRecipient*>(cookie);
    death_recipient->serviceDied();
}

BluetoothHci::BluetoothHci() {
    mDeathRecipient = std::make_shared<BluetoothDeathRecipient>(this);
}

ndk::ScopedAStatus BluetoothHci::initialize(const std::shared_ptr<IBluetoothHciCallbacks>& cb) {
    ALOGI("Initializing Bluetooth HCI via AIDL");

    if (cb == nullptr) {
        ALOGE("cb == nullptr! -> Unable to call initializationComplete(ERR)");
        return ndk::ScopedAStatus::fromServiceSpecificError(STATUS_BAD_VALUE);
    }

    HalState old_state = HalState::READY;
    {
        std::lock_guard<std::mutex> guard(mStateMutex);
        if (mState != HalState::READY) {
            old_state = mState;
        } else {
            mState = HalState::INITIALIZING;
        }
    }

    if (old_state != HalState::READY) {
        ALOGE("initialize: Unexpected State %d", static_cast<int>(old_state));
        close();
        cb->initializationComplete(Status::ALREADY_INITIALIZED);
        return ndk::ScopedAStatus::ok();
    }

    mPendingCancelCount->store(0, std::memory_order_relaxed);
    std::shared_ptr<std::atomic<int>> pending_cancel = mPendingCancelCount;

    bool rc = VendorInterface::Initialize(
            [cb](bool status) {
                cb->initializationComplete(status ? Status::SUCCESS
                                                  : Status::HARDWARE_INITIALIZATION_ERROR);
            },
            [](const std::vector<uint8_t>&) { LOG_ALWAYS_FATAL("Unexpected command!"); },
            [cb](const std::vector<uint8_t>& raw_acl) { cb->aclDataReceived(raw_acl); },
            [cb](const std::vector<uint8_t>& raw_sco) { cb->scoDataReceived(raw_sco); },
            [cb, pending_cancel](const std::vector<uint8_t>& raw_event) {
                if (raw_event.size() >= 70 && raw_event[0] == 0x0e &&
                    raw_event[3] == 0x02 && raw_event[4] == 0x10 && raw_event[5] == 0x00) {
                    std::vector<uint8_t> patched = raw_event;
                    // Mask MT6768 HCI commands unsupported on A16+ Fluoride:
                    // 174 (byte 17, bit 4): SNIFF_SUBRATING (0x0811)
                    // 182 (byte 18, bit 2): READ_DEFAULT_ERRONEOUS_DATA_REPORTING (0x0c5a)
                    // 183 (byte 18, bit 3): WRITE_DEFAULT_ERRONEOUS_DATA_REPORTING (0x0c5b)
                    patched[6 + 17] &= static_cast<uint8_t>(~(1u << 4));
                    patched[6 + 18] &= static_cast<uint8_t>(~((1u << 2) | (1u << 3)));
                    ALOGI("Masked MT6768 HCI commands (174,182,183): byte17=0x%02x->0x%02x byte18=0x%02x->0x%02x",
                          raw_event[6 + 17], patched[6 + 17],
                          raw_event[6 + 18], patched[6 + 18]);
                    cb->hciEventReceived(patched);
                    return;
                }
                // Mask LMP Sniff Subrating (Page 0, Bit 41 = Byte 5, Bit 1 = 0x02) because
                // ControllerImpl::SupportsSniffSubrating() checks LMP features, not supported commands.
                if (raw_event.size() >= 14 && raw_event[0] == 0x0e &&
                    raw_event[3] == 0x03 && raw_event[4] == 0x10 && raw_event[5] == 0x00) {
                    std::vector<uint8_t> patched = raw_event;
                    patched[11] &= static_cast<uint8_t>(~0x02);
                    ALOGI("Masked LMP Sniff Subrating (0x1003): byte5=0x%02x->0x%02x",
                          raw_event[11], patched[11]);
                    cb->hciEventReceived(patched);
                    return;
                }
                if (raw_event.size() >= 16 && raw_event[0] == 0x0e &&
                    raw_event[3] == 0x04 && raw_event[4] == 0x10 &&
                    raw_event[5] == 0x00 && raw_event[6] == 0x00) {
                    std::vector<uint8_t> patched = raw_event;
                    patched[13] &= static_cast<uint8_t>(~0x02);
                    ALOGI("Masked LMP Sniff Subrating (0x1004 page0): byte5=0x%02x->0x%02x",
                          raw_event[13], patched[13]);
                    cb->hciEventReceived(patched);
                    return;
                }
                if (raw_event.size() >= 5 && raw_event[0] == 0x0e &&
                    raw_event[3] == 0x08 && raw_event[4] == 0x04) {
                    int prev = pending_cancel->load(std::memory_order_acquire);
                    while (prev > 0 && !pending_cancel->compare_exchange_weak(
                                               prev, prev - 1, std::memory_order_acq_rel)) {
                    }
                    if (prev <= 0) {
                        ALOGW("Dropping unsolicited CommandComplete for CREATE_CONNECTION_CANCEL (0x0408)");
                        return;
                    }
                }
                cb->hciEventReceived(raw_event);
            },
            [cb](const std::vector<uint8_t>& raw_iso) { cb->isoDataReceived(raw_iso); },
            [this]() { ALOGI("HCI socket device disconnected"); });
    if (!rc) {
        ALOGE("VendorInterface::Initialize failed");
        VendorInterface::Shutdown();
        {
            std::lock_guard<std::mutex> guard(mStateMutex);
            mState = HalState::READY;
        }
        return ndk::ScopedAStatus::fromServiceSpecificError(STATUS_BAD_VALUE);
    }

    mCb = cb;
    mDeathRecipient->LinkToDeath(cb);
    {
        std::lock_guard<std::mutex> guard(mStateMutex);
        mState = HalState::ONE_CLIENT;
    }

    ALOGI("%s:Bluetooth HCI initialized successfully, state = %d", __func__,
          static_cast<int>(mState));
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus BluetoothHci::close() {
    ALOGI("%s:Bluetooth HCI close sequence initiated via AIDL", __func__);
    {
        std::lock_guard<std::mutex> guard(mStateMutex);
        if (mState != HalState::ONE_CLIENT) {
            ALOGI("Already closed");
            return ndk::ScopedAStatus::ok();
        }
        mState = HalState::CLOSING;
    }
    ALOGI("%s: HalState set moving to CLOSING", __func__);
    mDeathRecipient->UnlinkToDeath(mCb);
    mCb = nullptr;
    mPendingCancelCount->store(0, std::memory_order_relaxed);
    VendorInterface::Shutdown();
    {
        std::lock_guard<std::mutex> guard(mStateMutex);
        mState = HalState::READY;
    }
    ALOGI("%s: Shutdown complete, HalState moving to READY", __func__);
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus BluetoothHci::sendHciCommand(const std::vector<uint8_t>& packet) {
    if (packet.size() >= 2 && packet[0] == 0x08 && packet[1] == 0x04) {
        mPendingCancelCount->fetch_add(1, std::memory_order_acq_rel);
    }
    return send(PacketType::COMMAND, packet);
}

ndk::ScopedAStatus BluetoothHci::sendAclData(const std::vector<uint8_t>& packet) {
    return send(PacketType::ACL_DATA, packet);
}

ndk::ScopedAStatus BluetoothHci::sendScoData(const std::vector<uint8_t>& packet) {
    return send(PacketType::SCO_DATA, packet);
}

ndk::ScopedAStatus BluetoothHci::sendIsoData(const std::vector<uint8_t>& packet) {
    return send(PacketType::ISO_DATA, packet);
}

ndk::ScopedAStatus BluetoothHci::send(PacketType type, const std::vector<uint8_t>& data) {
    VendorInterface::get()->Send(type, data.data(), data.size());
    return ndk::ScopedAStatus::ok();
}

}  // namespace aidl::android::hardware::bluetooth::impl
