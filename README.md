# Project Infinity-X 3.12 (Android 16 QPR2 / BP4A) Device Tree for Motorola Moto G31 (`coful` / `cofud`)

<p align="center">
  <img src=".github/coful.jpg" alt="Motorola Moto G31 (coful / cofud)" width="600" />
</p>

Device tree for **Motorola Moto G31** (`coful` / `cofud`, MediaTek Helio G85 / `mt6768`), verified against stock firmware `motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys` (`VENDOR_SECURITY_PATCH := 2023-12-01`).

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
| Proprietary Vendor | [`Gamehacker271/proprietary_vendor_motorola_coful`](https://github.com/Gamehacker271/proprietary_vendor_motorola_coful) | `lineage-23.2` |
| Stock Moto Camera 4 (Git LFS) | [`Gamehacker271/vendor_motorola_motcamera`](https://gitlab.com/Gamehacker271/vendor_motorola_motcamera) | `lineage-21` |
| Custom Kernel | [`Gamehacker271/android_kernel_motorola_coful`](https://github.com/Gamehacker271/android_kernel_motorola_coful) | `main` |
| LineageOS MediaTek Hardware | [`LineageOS/android_hardware_mediatek`](https://github.com/LineageOS/android_hardware_mediatek) | `lineage-23.2` |
| LineageOS MediaTek SEPolicy | [`LineageOS/android_device_mediatek_sepolicy_vndr`](https://github.com/LineageOS/android_device_mediatek_sepolicy_vndr) | `lineage-23.2` |
| LineageOS Motorola Hardware | [`LineageOS/android_hardware_motorola`](https://github.com/LineageOS/android_hardware_motorola) | `lineage-23.2` |

## Build Instructions (`infinityx-16`)

### Prerequisites
- Linux build host with `repo` and `git-lfs` installed (`git lfs install`).

### 1. Initialize Workspace & Local Manifest
```bash
mkdir -p ~/coful-infinity16 && cd ~/coful-infinity16
repo init --depth=1 --no-repo-verify --git-lfs -u https://github.com/ProjectInfinity-X/manifest -b 16 -g default,-mips,-darwin,-notdefault
mkdir -p .repo/local_manifests
curl -fL -o .repo/local_manifests/coful.xml \
  https://raw.githubusercontent.com/Gamehacker271/android_device_motorola_coful/infinityx-16/local_manifests/coful.xml
```

> **Note on Moto Camera 4 (`vendor/motorola/motcamera`):** `local_manifests/coful.xml` automatically fetches stock Moto Camera 4 via Git LFS. If you prefer to build without it (falling back to the ROM's default camera app), remove the `vendor_motorola_motcamera` line from `.repo/local_manifests/coful.xml` before running `repo sync`.

### 2. Sync Sources
```bash
repo sync -c --force-sync --optimized-fetch --no-tags --no-clone-bundle --prune
```

### Optional: Release Signing Keys
If you want to sign builds with your own private keys (instead of test keys), place them under `vendor/lineage-priv/keys` and create the compatibility symlink:
```bash
ln -sf lineage-priv vendor/infinity-priv
```

### 3. Pre-Build Tree Patches
Infinity-X 16 already includes the `BpfHandler.cpp` (kernel `4.19`) and `BLASTBufferQueue.cpp` (`epoll_wait_with_timeout`) fixes. Apply these remaining 4 patches before compiling:

```bash
# VendorTree ships stock android.hardware.vibrator-service.mediatek; avoid duplicate IVibrator/default VINTF entry
rm -rf hardware/mediatek/aidl/vibrator

# Relax strict kernel 5.4 check in NetBpfLoad (kernel 4.19 compatibility)
sed -i '/Android 25Q2 requires kernel 5.4/{s/ALOGE/ALOGW/;n;/return 6;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp

# Bluetooth MT6768: convert CommandStatus(UNKNOWN_HCI_COMMAND) to CommandComplete for READ_DEFAULT_ERRONEOUS_DATA_REPORTING (b/277589118)
sed -i 's/if (is_vendor_specific && (is_status && waiting_for == WaitingFor::COMPLETE)/if ((is_vendor_specific || op_code == OpCode::READ_DEFAULT_ERRONEOUS_DATA_REPORTING) \&\& (is_status \&\& waiting_for == WaitingFor::COMPLETE)/' packages/modules/Bluetooth/system/gd/hci/hci_layer.cc

# IMS/VoLTE MTK compat: restore TelephonyMetrics stub removed in Android 16 (required by ImsService.apk)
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

### 4. Build ROM
```bash
source build/envsetup.sh
lunch infinity_coful-userdebug
mka bacon
```

- **Output ZIP:** `out/target/product/coful/Project_Infinity-X-*.zip`
- **Important:** Infinity-X resolves `bp4a` internally; use `infinity_coful-userdebug` (do **not** pass `-bp4a-`).
- **Variants:** Builds **GApps** by default (`WITH_GAPPS ?= true`). For **Vanilla**, run `export WITH_GAPPS=false` before `source build/envsetup.sh`.

### Optional: MicroG + Aurora Store Build (No F-Droid)
Infinity-X automatically loads `vendor/extra/product.mk`. To build a MicroG + Aurora Store variant alongside GApps and Vanilla:

```bash
# Place vendor/partner_gms with GmsCore, GsfProxy, FakeStore, and AuroraStore (see lineage-23.2 README)
mkdir -p vendor/extra
cat << 'EOF' > vendor/extra/product.mk
ifeq ($(WITH_MICROG),true)
$(call inherit-product, vendor/partner_gms/products/gms.mk)
endif
EOF
export WITH_GAPPS=false
export WITH_MICROG=true
source build/envsetup.sh
lunch infinity_coful-userdebug
mka installclean
mka bacon
```

## Verified Status

- [x] SELinux `Enforcing`
- [x] 100% EROFS dynamic partitions
- [x] RIL / Baseband / LTE & VoLTE / IMS
- [x] Wi-Fi (2.4 / 5 GHz)
- [x] Bluetooth & SCO audio
- [x] Audio & Dolby Atmos
- [x] Moto Camera 4 (6 camera devices)
- [x] Hardware Media C2 (encoder & decoder)
- [x] Fingerprint (Chipone) & GateKeeper
- [x] 31/31 Sensors & Auto-Brightness
- [x] FM Radio
- [x] MotoActions

## Installation

- **Prerequisites:** Unlocked bootloader and **stock Android 12 firmware base** (`S3RWBS32.125-29-2-4-3` or equivalent).
- **Clean Install:** Flash the generated ZIP from recovery (Lineage Recovery / TWRP) and perform **Format Data**, then reboot to system.
