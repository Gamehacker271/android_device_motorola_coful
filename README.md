# Evolution X 12.6 (Android 17 QPR2 / CP4A) Device Tree for Motorola Moto G31 (`coful` / `cofud`)

<p align="center">
  <img src=".github/coful.jpg" alt="Motorola Moto G31 (coful / cofud)" width="600" />
</p>

Device tree for **Motorola Moto G31** (`coful` / `cofud`, MediaTek Helio G85 / `mt6768`), verified against stock firmware `motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys` (`VENDOR_SECURITY_PATCH := 2023-12-01`).

> **Status:** Initial Evolution X 12.6 (`cnb-q2` / Android 17 QPR2) bring-up branch adapted from verified `lineage-24.0`.

## Available Branches

| Android | ROM | Device Tree Branch | Vendor Tree Branch |
|---|---|---|---|
| Android 13 | LineageOS 20.0 | [`lineage-20`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-20) | `lineage-20` |
| Android 13 | crDroid 9 | [`crdroid-9`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/crdroid-9) | `lineage-20` |
| Android 14 | LineageOS 21.0 | [`lineage-21`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-21) | `lineage-21` |
| Android 14 | Evolution X 9.x (`udc`) | [`evox-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/evox-14) | `lineage-21` |
| Android 15 | LineageOS 22.2 | [`lineage-22.2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-22.2) | `lineage-22.2` |
| Android 15 | Project Infinity-X 2.9 | [`infinityx-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/infinityx-15) | `lineage-22.2` |
| Android 16 | LineageOS 23.2 | [`lineage-23.2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-23.2) | `lineage-23.2` |
| Android 16 | Project Infinity-X 3.12 | [`infinityx-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/infinityx-16) | `lineage-23.2` |
| Android 17 | LineageOS 24.0 | [`lineage-24.0`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-24.0) | `lineage-24.0` |
| Android 17 QPR2 | Evolution X 12.6 (`cnb-q2`) | [`evox-17-qpr2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/evox-17-qpr2) | `lineage-24.0` |
| Android 17 QPR2 | PixelOS 17.2 (`seventeen-qpr2`) | [`pixelos-17-qpr2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/pixelos-17-qpr2) | `lineage-24.0` |

## Device Specifications

| Component | Details |
|---|---|
| SoC | MediaTek Helio G85 (`mt6768` / `MT6769V/CZ`, 6x Cortex-A55 + 2x Cortex-A75) |
| GPU | ARM Mali-G52 MC2 (`ro.hardware.egl=meow`) |
| Display | 6.4" OLED `1080x2400` @ 60Hz (`420 dpi`), punch-hole cutout |
| Battery | `5000` mAh (`max_brightness=2047`) |
| Cameras | Rear: 50 MP + 8 MP (ultrawide) + 2 MP (macro) / Front: 13 MP |
| Boot & Partitions | Boot Header v2, Recovery-as-Boot (`32 MiB` `boot`, LZMA ramdisk), A/B Dynamic Partitions (`super` `11.0 GiB`, **100% EROFS `lz4hc,9`**) |
| Kernel | Linux `4.19.191` with EROFS + BakaSU / KernelSU |
| Security / TEE | Trustonic TEE (`vendor.trustonic.tee@1.1-service`), Keymaster 4.1, Gatekeeper 1.0, FBEv2 + Metadata Encryption (`md_udc`) |
| First API Level | Android 11 (SDK 30), Stock Vendor VNDK 31 (`2023-12-01`) |

## Companion Repositories

| Component | Repository | Branch |
|---|---|---|
| Proprietary Vendor | [`Gamehacker271/proprietary_vendor_motorola_coful`](https://github.com/Gamehacker271/proprietary_vendor_motorola_coful) | `lineage-24.0` |
| Stock Moto Camera 4 (Git LFS) | [`Gamehacker271/vendor_motorola_motcamera`](https://gitlab.com/Gamehacker271/vendor_motorola_motcamera) | `lineage-21` |
| Custom Kernel | [`Gamehacker271/android_kernel_motorola_coful`](https://github.com/Gamehacker271/android_kernel_motorola_coful) | `main` |
| LineageOS MediaTek Hardware | [`LineageOS/android_hardware_mediatek`](https://github.com/LineageOS/android_hardware_mediatek) | `lineage-24.0` |
| LineageOS MediaTek SEPolicy | [`LineageOS/android_device_mediatek_sepolicy_vndr`](https://github.com/LineageOS/android_device_mediatek_sepolicy_vndr) | `lineage-24.0` |
| LineageOS Motorola Hardware | [`LineageOS/android_hardware_motorola`](https://github.com/LineageOS/android_hardware_motorola) | `lineage-24.0` |

## Build Instructions (`evox-17-qpr2`)

### Prerequisites
- Linux build host with `repo` and `git-lfs` installed (`git lfs install`).

### 1. Initialize Workspace & Local Manifest
```bash
mkdir -p ~/coful-evox17 && cd ~/coful-evox17
repo init -u https://github.com/Evolution-X/manifest -b cnb-q2 --git-lfs
mkdir -p .repo/local_manifests
curl -fL -o .repo/local_manifests/coful.xml \
  https://raw.githubusercontent.com/Gamehacker271/android_device_motorola_coful/evox-17-qpr2/local_manifests/coful.xml
```

> **Note on `gitlab` remote & Moto Camera 4 (`vendor/motorola/motcamera`):** Evolution X's `snippets/evolution.xml` already declares the `gitlab` remote, so `coful.xml` omits it to avoid duplicate remote errors. If you prefer to build without stock Moto Camera 4, remove the `vendor_motorola_motcamera` line from `.repo/local_manifests/coful.xml` before running `repo sync`.

### 2. Sync Sources
```bash
repo sync -c --force-sync --optimized-fetch --no-tags --no-clone-bundle --prune
```

### Optional: Release Signing Keys
If you want to sign builds with your own private keys (instead of test keys), place them under `vendor/evolution-priv/keys` before compiling. If reusing LineageOS keys (`vendor_lineage-priv_keys`), rewrite the internal paths in `keys.mk`: `sed -i 's|vendor/lineage-priv/keys|vendor/evolution-priv/keys|g' vendor/evolution-priv/keys/keys.mk`.

### 3. Pre-Build Tree Patches
Neither `BLASTBufferQueue.cpp` (`epoll_pwait2` is natively backported in KernelOSS Build #16+) nor `packages/modules/Bluetooth` patches are needed in Android 17 QPR2 (unsupported MT6768 HCI commands `174, 182, 183`, LMP Sniff Subrating bit 41, and unsolicited `0x0408` events are handled natively in `bluetooth/BluetoothHci.cpp`). Apply these remaining patches before compiling:

```bash
rm -rf hardware/mediatek/aidl/vibrator

# Upstream EvoX cnb-q2 fix: commit a185b4f7 references undeclared kP010Venus (0x7FA30C0A = HAL_PIXEL_FORMAT_YCbCr_420_P010_VENUS)
sed -i 's/kP010Venus/0x7FA30C0A/g' frameworks/native/libs/nativewindow/AHardwareBuffer.cpp

# Relax strict kernel 5.4 / 5.10 / 5.15 / 6.1 checks in NetBpfLoad and BpfHandler (kernel 4.19 compatibility)
sed -i '/Android 25Q2 requires kernel 5.4/{s/ALOGE/ALOGW/;n;/return 6;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i '/Android 25Q4 requires kernel 5.10/{s/ALOGE/ALOGW/;n;/return 7;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i '/Android 26Q3 requires kernel 5.15/{s/ALOGE/ALOGW/;n;/return 7;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i '/Android 27Q2 requires kernel 6.1/{s/ALOGE/ALOGW/;n;/return 7;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i 's|return Error() << "25Q2+ platform with kernel version < 5.4.0 is unsupported";|// 4.19 compat: allow < 5.4.0|' packages/modules/Connectivity/bpf/netd/BpfHandler.cpp
sed -i 's/if (isAtLeast26Q4 || (isAtLeast26Q2 && isAtLeastKernelVersion(6, 1)))/if ((isAtLeast26Q4 \&\& isAtLeastKernelVersion(5, 15)) || (isAtLeast26Q2 \&\& isAtLeastKernelVersion(6, 1)))/g' packages/modules/Connectivity/bpf/netd/BpfHandler.cpp
sed -i 's/4_19, 5_4, T, 25Q2)/4_19, 5_4, T, MAXAPI)/g' packages/modules/Connectivity/bpf/progs/netd.c

# Kernel 4.19 compat: mark bpfRingbufProg.bpf non-critical and ignore filterPowerSupplyEvents.o failure
sed -i 's/critical: true,/critical: false,/' system/bpf/loader/bpfloader.rs
sed -i 's/if (critical) success = false;/if (critical) ALOGW("4.19 compat: ignoring critical vendor bpf failure");/' system/bpf/loader/Loader.cpp

# Kernel 4.19 compat: skip BPF ringbuf (Linux 5.8+) in LocalNetEventHandler and LoopbackEventHandler
sed -i 's/return GetRingbuf()->GetDuplicateFd();/auto *rb = GetRingbuf(); return rb ? rb->GetDuplicateFd() : android::base::unique_fd();/' packages/modules/Connectivity/service/native/libs/libeventpolling/include/libeventpolling/LocalNetEventHandler.h
sed -i 's/static LocalNetEventRingbuf \*const sRingbuf =/if (android::bpf::kernelVersion() < KVER(5, 8, 0)) return nullptr;\n    static LocalNetEventRingbuf *const sRingbuf =/' packages/modules/Connectivity/service/native/libs/libeventpolling/LocalNetEventHandler.cpp
sed -i 's/std::vector<uint32_t> uids_pids;/std::vector<uint32_t> uids_pids;\n    if (!GetRingbuf()) return {};/' packages/modules/Connectivity/service/native/libs/libeventpolling/LocalNetEventHandler.cpp
sed -i 's/static bpf::RingbufEventPoller<LoopbackAccessEvent> \*const sPoller =/if (android::bpf::kernelVersion() < KVER(5, 8, 0)) return nullptr;\n    static bpf::RingbufEventPoller<LoopbackAccessEvent> *const sPoller =/' packages/modules/Connectivity/service/native/libs/libeventpolling/LoopbackEventHandler.cpp
sed -i 's/if (mMetricsEnabled || mNoteOpsEnabled)/if (mRingbufFd != null \&\& (mMetricsEnabled || mNoteOpsEnabled))/' packages/modules/Connectivity/service/src/com/android/server/connectivity/LocalNetEventListener.java

# Kernel 4.19 compat (Android 17 QPR2): drop Linux 5.7+ cgroup2 "memory_recursiveprot" mount option
sed -i 's/"memory_recursiveprot"/nullptr/' system/core/libprocessgroup/setup/cgroup_map_write.cpp

# Android 17 QPR2 compat: disable optimize_signaled_fence in LayerSnapshot.cpp (avoids SurfaceFlinger abort)
sed -i 's/FlagManager::getInstance().optimize_signaled_fence()/(false)/' frameworks/native/services/surfaceflinger/FrontEnd/LayerSnapshot.cpp

# Android 17 QPR2 vendor compat: export non-const unwindstack::Elf::GetRelPc alias for stock MTK libudf.so (camerahalserver)
cat << 'EOF' >> system/unwinding/libunwindstack/Elf.cpp

#if defined(__ANDROID__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreserved-identifier"
#pragma clang diagnostic ignored "-Wmissing-declarations"
// Android 17 QPR2 vendor compat: stock MTK libudf.so expects non-const Elf::GetRelPc
#if defined(__LP64__)
extern "C" __attribute__((visibility("default"))) uint64_t
_ZN11unwindstack3Elf8GetRelPcEmPNS_7MapInfoE(const unwindstack::Elf* self, uint64_t pc,
                                             unwindstack::MapInfo* map_info) {
  return self->GetRelPc(pc, map_info);
}
#else
extern "C" __attribute__((visibility("default"))) uint64_t
_ZN11unwindstack3Elf8GetRelPcEyPNS_7MapInfoE(const unwindstack::Elf* self, uint64_t pc,
                                             unwindstack::MapInfo* map_info) {
  return self->GetRelPc(pc, map_info);
}
#endif
#pragma clang diagnostic pop
#endif
EOF

# IMS/VoLTE MTK compat: restore TelephonyMetrics stub
cat << 'EOF' > frameworks/opt/telephony/src/java/com/android/internal/telephony/metrics/TelephonyMetrics.java
package com.android.internal.telephony.metrics;

public class TelephonyMetrics {
    private static TelephonyMetrics sInstance;

    public static synchronized TelephonyMetrics getInstance() {
        if (sInstance == null) {
            sInstance = new TelephonyMetrics();
        }
        return sInstance;
    }

    public void writeOnRilSolicitedResponse(int phoneId, int rilSerial, int rilError, int rilRequest, Object ret) {}
    public void writeOnRilTimeoutResponse(int phoneId, int rilSerial, int rilRequest) {}
    public void writeRilAnswer(int phoneId, int rilSerial) {}
    public void writeRilSendSms(int phoneId, int rilSerial, int tech, int format, long messageId) {}
}
EOF
```

### Optional: Trim Pico GApps to True Core GApps
Evolution X's smallest built-in tier (`gms_pico.mk`) still includes Chrome, Gboard, Google Dialer/Contacts/Clock/Calculator, VelvetGo, Wellbeing, Android Auto, TalkBack, and TTS. To keep only GMS Core, GSF, Play Store (`Phonesky`), SetupWizard, WebView, essential system services, and the EvoX Launcher, overwrite `vendor/gms/gms_pico.mk` before building:

```bash
cat << 'EOF' > vendor/gms/gms_pico.mk
# Core GApps for Evolution X 12.6 (GMS Core + Play Store + essential system services only)
DISABLE_DEXPREOPT_CHECK := true

PRODUCT_PACKAGES += \
    com.google.android.gmssystem.prodvic

# Essential WebView, Gboard & Theme stubs
PRODUCT_PACKAGES += \
    LatinIMEGooglePrebuilt \
    PixelThemesStub2026 \
    TrichromeLibrary \
    TrichromeLibrary-Stub \
    WebViewGoogle \
    WebViewGoogle-Stub

# Core GMS priv-apps & Play Store
PRODUCT_PACKAGES += \
    ConfigUpdater \
    GoogleRestorePrebuilt-v1054408 \
    PartnerSetupPrebuilt \
    Phonesky \
    PrebuiltPixelCoreServices \
    SettingsIntelligenceGooglePrebuilt \
    SetupWizardPrebuilt_cd1a \
    VerifierPrebuiltClassic

# Core system / system_ext GMS services & Launcher
PRODUCT_PACKAGES += \
    GoogleExtShared \
    DocumentsUIGoogle \
    GooglePackageInstaller \
    GoogleFeedback \
    GoogleServicesFramework \
    MoseyApp \
    NexusLauncherRelease \
    SetupWizardPixelPrebuilt_cd1a \
    StorageManagerGoogle \
    WallpaperPickerGoogleRelease

# PrebuiltGmsCore
PRODUCT_PACKAGES += \
    PrebuiltGmsCoreVic_AdsDynamite \
    PrebuiltGmsCoreVic_CronetDynamite \
    PrebuiltGmsCoreVic_DynamiteLoader \
    PrebuiltGmsCoreVic_DynamiteModulesA \
    PrebuiltGmsCoreVic_DynamiteModulesC \
    PrebuiltGmsCoreVic_GoogleCertificates \
    PrebuiltGmsCoreVic_MapsDynamite \
    PrebuiltGmsCoreVic_MeasurementDynamite \
    AndroidPlatformServices

$(call inherit-product, vendor/gms/product/blobs/product_blobs.mk)
$(call inherit-product, vendor/gms/system/blobs/system_blobs.mk)
$(call inherit-product, vendor/gms/system_ext/blobs/system-ext_blobs.mk)
EOF
```

### 4. Build ROM
Core/Pico GApps (`TARGET_USES_PICO_GAPPS := true` → `vendor/gms/gms_pico.mk`) is enabled by default in `lineage_coful.mk`. Export `WITH_GMS=false` before `lunch` if you want a Vanilla build.

```bash
source build/envsetup.sh
lunch lineage_coful-cp4a-userdebug
mka evolution
```

- **Output ZIP:** `out/target/product/coful/EvolutionX-17.0-*.zip`

## Build Variants (Core GApps + Gboard / Vanilla / microG)

### 1. Core GApps + Gboard (default)
Core/Pico GApps (`WITH_GMS ?= true`, `TARGET_USES_PICO_GAPPS := true`) is enabled by default in `lineage_coful.mk`. The hardware-verified `vendor/gms/gms_pico.mk` heredoc in Step 3 keeps only GMS Core, Play Store, Gboard (`LatinIMEGooglePrebuilt`), SetupWizard, WebView, and essential services.

```bash
cat << 'EOF' > vendor/gms/gms_pico.mk
# Core GApps for Evolution X 12.6 (GMS Core + Play Store + essential system services only)
DISABLE_DEXPREOPT_CHECK := true

PRODUCT_PACKAGES += \
    com.google.android.gmssystem.prodvic

# Essential WebView, Gboard & Theme stubs
PRODUCT_PACKAGES += \
    LatinIMEGooglePrebuilt \
    PixelThemesStub2026 \
    TrichromeLibrary \
    TrichromeLibrary-Stub \
    WebViewGoogle \
    WebViewGoogle-Stub

# Core GMS priv-apps & Play Store
PRODUCT_PACKAGES += \
    ConfigUpdater \
    GoogleRestorePrebuilt-v1054408 \
    PartnerSetupPrebuilt \
    Phonesky \
    PrebuiltPixelCoreServices \
    SettingsIntelligenceGooglePrebuilt \
    SetupWizardPrebuilt_cd1a \
    VerifierPrebuiltClassic

# Core system / system_ext GMS services & Launcher
PRODUCT_PACKAGES += \
    GoogleExtShared \
    DocumentsUIGoogle \
    GooglePackageInstaller \
    GoogleFeedback \
    GoogleServicesFramework \
    MoseyApp \
    NexusLauncherRelease \
    SetupWizardPixelPrebuilt_cd1a \
    StorageManagerGoogle \
    WallpaperPickerGoogleRelease

# PrebuiltGmsCore
PRODUCT_PACKAGES += \
    PrebuiltGmsCoreVic_AdsDynamite \
    PrebuiltGmsCoreVic_CronetDynamite \
    PrebuiltGmsCoreVic_DynamiteLoader \
    PrebuiltGmsCoreVic_DynamiteModulesA \
    PrebuiltGmsCoreVic_DynamiteModulesC \
    PrebuiltGmsCoreVic_GoogleCertificates \
    PrebuiltGmsCoreVic_MapsDynamite \
    PrebuiltGmsCoreVic_MeasurementDynamite \
    AndroidPlatformServices

$(call inherit-product, vendor/gms/product/blobs/product_blobs.mk)
$(call inherit-product, vendor/gms/system/blobs/system_blobs.mk)
$(call inherit-product, vendor/gms/system_ext/blobs/system-ext_blobs.mk)
EOF
```

```bash
source build/envsetup.sh
lunch lineage_coful-cp4a-userdebug
mka evolution
```

### 2. Vanilla (no GApps)
```bash
export WITH_GMS=false
source build/envsetup.sh
lunch lineage_coful-cp4a-userdebug
mka installclean
mka evolution
```

### 3. microG + Aurora Store (no F-Droid)
Uses `WITH_COFUL_MICROG=true` (isolated from upstream `WITH_GMS` / `WITH_MICROG` flags):

```bash
git clone https://github.com/lineageos4microg/android_vendor_partner_gms.git vendor/partner_gms
mkdir -p vendor/partner_gms/AuroraStore
AURORA_VER=$(curl -fsSL https://f-droid.org/api/v1/packages/com.aurora.store | python3 -c "import sys,json; print(json.load(sys.stdin)['suggestedVersionCode'])")
curl -fL -o vendor/partner_gms/AuroraStore/AuroraStore.apk "https://f-droid.org/repo/com.aurora.store_${AURORA_VER}.apk"
cat << 'EOF' > vendor/partner_gms/AuroraStore/Android.bp
android_app_import {
    name: "AuroraStore",
    apk: "AuroraStore.apk",
    presigned: true,
    preprocessed: true,
    product_specific: true,
    dex_preopt: {
        enabled: false,
    },
}
EOF
cat << 'EOF' > vendor/partner_gms/products/gms.mk
PRODUCT_PACKAGES += \
    GmsCore \
    GsfProxy \
    FakeStore \
    AuroraStore
EOF
export WITH_GMS=false
export WITH_COFUL_MICROG=true
export TARGET_UNOFFICIAL_BUILD_ID=MicroG
source build/envsetup.sh
lunch lineage_coful-cp4a-userdebug
mka installclean
mka evolution
```

## Verified Status

- [x] First compilation verified on `evox-17-qpr2`
- [x] First boot & SELinux `Enforcing`
- [x] RIL / Baseband / LTE & VoLTE / IMS
- [x] Wi-Fi (2.4 / 5 GHz)
- [x] Bluetooth & Audio / Dolby Atmos
- [x] Moto Camera 4 & Hardware Media C2
- [x] Fingerprint (Chipone), Sensors, FM Radio & MotoActions

## Known Issues

- **Moto Camera 4 Slow Motion (`120fps` SMVR):** Recording slow-motion video freezes `camerahalserver` (`P2SMNode` / `fpipe.p2g.tuning` buffer pool timeout) until the camera HAL restarts. Normal photo and video recording work fine.

## Installation

- **Prerequisites:** Unlocked bootloader and **stock Android 12 firmware base** (`S3RWBS32.125-29-2-4-3` or equivalent).
- **Clean Install:** Flash the generated ZIP from recovery (Lineage Recovery / TWRP) and perform **Format Data**, then reboot to system.
