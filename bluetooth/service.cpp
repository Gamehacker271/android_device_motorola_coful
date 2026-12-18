#define LOG_TAG "bt_hal_mtk_wrapper"

#include <android/hardware/bluetooth/1.1/IBluetoothHci.h>
#include <android/hardware/bluetooth/1.1/IBluetoothHciCallbacks.h>
#include <dlfcn.h>
#include <hidl/HidlTransportSupport.h>
#include <log/log.h>

#include <atomic>
#include <cstdint>

namespace V1_0 = ::android::hardware::bluetooth::V1_0;
namespace V1_1 = ::android::hardware::bluetooth::V1_1;

using ::android::sp;
using ::android::hardware::configureRpcThreadpool;
using ::android::hardware::hidl_vec;
using ::android::hardware::joinRpcThreadpool;
using ::android::hardware::Return;
using ::android::hardware::Void;

namespace {

constexpr const char* kImplLibPath =
    "/vendor/lib64/hw/android.hardware.bluetooth@1.1-impl-mediatek.so";
constexpr const char* kFetchSymbol = "HIDL_FETCH_IBluetoothHci";

class WrappedCallbacks : public V1_1::IBluetoothHciCallbacks {
  public:
    WrappedCallbacks(sp<V1_1::IBluetoothHciCallbacks> cb11,
                     sp<V1_0::IBluetoothHciCallbacks> cb10,
                     std::atomic<uint16_t>& last_ssr_handle)
        : cb11_(std::move(cb11)),
          cb10_(std::move(cb10)),
          last_ssr_handle_(last_ssr_handle) {}

    Return<void> initializationComplete(V1_0::Status status) override {
        if (cb11_) return cb11_->initializationComplete(status);
        if (cb10_) return cb10_->initializationComplete(status);
        return Void();
    }

    Return<void> hciEventReceived(const hidl_vec<uint8_t>& event) override {
        // MT6631 returns illegal Command Status (0x0F) instead of Command Complete (0x0E)
        // for SNIFF_SUBRATING (0x0811) on unsupported peers; mask LMP Sniff Subrating
        // (Page 0, Byte 5, Bit 1 = 0x02) and normalize any 0x0F response for 0x0811.
        if (event.size() >= 14 && event[0] == 0x0E && event[3] == 0x03 &&
            event[4] == 0x10 && event[5] == 0x00) {
            hidl_vec<uint8_t> patched = event;
            patched[11] &= static_cast<uint8_t>(~0x02);
            return forwardEvent(patched);
        }
        if (event.size() >= 16 && event[0] == 0x0E && event[3] == 0x04 &&
            event[4] == 0x10 && event[5] == 0x00 && event[6] == 0x00) {
            hidl_vec<uint8_t> patched = event;
            patched[13] &= static_cast<uint8_t>(~0x02);
            return forwardEvent(patched);
        }
        if (event.size() >= 6 && event[0] == 0x0F && event[1] == 0x04 &&
            event[4] == 0x11 && event[5] == 0x08) {
            uint16_t h = last_ssr_handle_.load();
            hidl_vec<uint8_t> complete(8);
            complete[0] = 0x0E;
            complete[1] = 0x06;
            complete[2] = event[3];
            complete[3] = 0x11;
            complete[4] = 0x08;
            complete[5] = event[2];
            complete[6] = static_cast<uint8_t>(h & 0xFF);
            complete[7] = static_cast<uint8_t>(h >> 8);
            return forwardEvent(complete);
        }
        return forwardEvent(event);
    }

    Return<void> aclDataReceived(const hidl_vec<uint8_t>& data) override {
        if (cb11_) return cb11_->aclDataReceived(data);
        if (cb10_) return cb10_->aclDataReceived(data);
        return Void();
    }

    Return<void> scoDataReceived(const hidl_vec<uint8_t>& data) override {
        if (cb11_) return cb11_->scoDataReceived(data);
        if (cb10_) return cb10_->scoDataReceived(data);
        return Void();
    }

    Return<void> isoDataReceived(const hidl_vec<uint8_t>& data) override {
        if (cb11_) return cb11_->isoDataReceived(data);
        return Void();
    }

  private:
    Return<void> forwardEvent(const hidl_vec<uint8_t>& event) {
        if (cb11_) return cb11_->hciEventReceived(event);
        if (cb10_) return cb10_->hciEventReceived(event);
        return Void();
    }

    sp<V1_1::IBluetoothHciCallbacks> cb11_;
    sp<V1_0::IBluetoothHciCallbacks> cb10_;
    std::atomic<uint16_t>& last_ssr_handle_;
};

class WrappedBluetoothHci : public V1_1::IBluetoothHci {
  public:
    explicit WrappedBluetoothHci(sp<V1_1::IBluetoothHci> impl)
        : impl_(std::move(impl)) {}

    Return<void> initialize(
        const sp<V1_0::IBluetoothHciCallbacks>& callback) override {
        sp<V1_0::IBluetoothHciCallbacks> wrapped =
            new WrappedCallbacks(nullptr, callback, last_ssr_handle_);
        return impl_->initialize(wrapped);
    }

    Return<void> initialize_1_1(
        const sp<V1_1::IBluetoothHciCallbacks>& callback) override {
        sp<V1_1::IBluetoothHciCallbacks> wrapped =
            new WrappedCallbacks(callback, nullptr, last_ssr_handle_);
        return impl_->initialize_1_1(wrapped);
    }

    Return<void> sendHciCommand(const hidl_vec<uint8_t>& command) override {
        if (command.size() >= 5 && command[0] == 0x11 && command[1] == 0x08) {
            uint16_t handle = static_cast<uint16_t>(
                command[3] | (static_cast<uint16_t>(command[4]) << 8));
            last_ssr_handle_.store(handle);
        }
        return impl_->sendHciCommand(command);
    }

    Return<void> sendAclData(const hidl_vec<uint8_t>& data) override {
        return impl_->sendAclData(data);
    }

    Return<void> sendScoData(const hidl_vec<uint8_t>& data) override {
        return impl_->sendScoData(data);
    }

    Return<void> sendIsoData(const hidl_vec<uint8_t>& data) override {
        return impl_->sendIsoData(data);
    }

    Return<void> close() override { return impl_->close(); }

  private:
    sp<V1_1::IBluetoothHci> impl_;
    std::atomic<uint16_t> last_ssr_handle_{0};
};

}  // namespace

int main() {
    configureRpcThreadpool(1, true);

    void* handle = dlopen(kImplLibPath, RTLD_NOW);
    if (!handle) {
        ALOGE("Failed to dlopen %s: %s", kImplLibPath, dlerror());
        return 1;
    }

    using FetchFn = V1_0::IBluetoothHci* (*)(const char*);
    auto fetch = reinterpret_cast<FetchFn>(dlsym(handle, kFetchSymbol));
    if (!fetch) {
        ALOGE("Failed to find %s: %s", kFetchSymbol, dlerror());
        return 1;
    }

    sp<V1_0::IBluetoothHci> base = fetch("default");
    sp<V1_1::IBluetoothHci> impl = V1_1::IBluetoothHci::castFrom(base);
    if (!impl) {
        ALOGE("Failed to obtain V1_1::IBluetoothHci from MTK impl");
        return 1;
    }

    sp<V1_1::IBluetoothHci> wrapper = new WrappedBluetoothHci(impl);
    if (wrapper->registerAsService() != ::android::OK) {
        ALOGE("Failed to register wrapped IBluetoothHci service");
        return 1;
    }

    ALOGI("Registered MTK Bluetooth 1.1 HAL wrapper");
    joinRpcThreadpool();
    return 0;
}
