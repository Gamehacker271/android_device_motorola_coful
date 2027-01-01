# LMODroid 7.0 (`sixteen-qpr2` / Android 16 QPR2 / BP4A) Device Tree for Motorola Moto G31 (`coful` / `cofud`)

<p align="center">
  <img src=".github/coful.jpg" alt="Motorola Moto G31 (coful / cofud)" width="600" />
</p>

Device tree for **Motorola Moto G31** (`coful` / `cofud`, MediaTek Helio G85 / `mt6768`), adapted from `lineage-23.2` for **LMODroid 7.0** (`sixteen-qpr2`) and verified against stock firmware `motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys` (`VENDOR_SECURITY_PATCH := 2023-12-01`).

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

## Build Instructions (`lmodroid-16`)

### Prerequisites
- Linux build host with `repo` and `git-lfs` installed (`git lfs install`).

### 1. Initialize Workspace & Local Manifest
```bash
mkdir -p ~/coful-a16 && cd ~/coful-a16
repo init -u https://git.libremobileos.com/LMODroid/manifest.git -b sixteen-qpr2 --git-lfs
mkdir -p .repo/local_manifests
curl -fL -o .repo/local_manifests/coful.xml \
  https://raw.githubusercontent.com/Gamehacker271/android_device_motorola_coful/lmodroid-16/local_manifests/coful.xml
```

> **Note:** `coful.xml` defines both `github` and `gitlab` remotes because LMODroid's manifest does not define them.
> **Note on Moto Camera 4 (`vendor/motorola/motcamera`):** `local_manifests/coful.xml` automatically fetches stock Moto Camera 4 via Git LFS. If you prefer to build without it (falling back to the ROM's default camera app), remove the `vendor_motorola_motcamera` line from `.repo/local_manifests/coful.xml` before running `repo sync`.

### 2. Sync Sources
```bash
repo sync -c --force-sync --optimized-fetch --no-tags --no-clone-bundle --prune
```

### Optional: Release Signing Keys
If you want to sign builds with your own private keys (instead of test keys), place them under `vendor/lmodroid-priv/keys` before compiling (rewrite paths inside `keys.mk` if reusing `vendor/lineage-priv/keys`).

### 3. Pre-Build Tree Patches
Apply these required compatibility patches for kernel `4.19` and MTK IMS (`ImsService.apk`) before compiling (unsupported MT6768 Bluetooth HCI commands are masked natively in `bluetooth/BluetoothHci.cpp`):

```bash
# VendorTree ships stock android.hardware.vibrator-service.mediatek; avoid duplicate IVibrator/default VINTF entry
rm -rf hardware/mediatek/aidl/vibrator

# Relax strict kernel 5.4 checks in NetBpfLoad and BpfHandler (kernel 4.19 compatibility)
sed -i '/Android 25Q2 requires kernel 5.4/{s/ALOGE/ALOGW/;n;/return 6;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i -E 's|return (Status|Error)\(\) << "25Q2\+ platform with kernel version < 5\.4\.0 is unsupported";|// 4.19 compat: allow < 5.4.0|; s|return Status\("25Q2\+ platform with kernel version < 5\.4\.0 is unsupported"\);|// 4.19 compat: allow < 5.4.0|' packages/modules/Connectivity/bpf/netd/BpfHandler.cpp

# Note: epoll_pwait2 (syscall 441) is natively backported in KernelOSS (Build #16+), so BLASTBufferQueue.cpp no longer needs patching.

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
lunch lmodroid_coful-bp4a-userdebug
mka bacon
```

- **Output ZIP:** `out/target/product/coful/lmodroid-*.zip`
- **Notes:** Based on the verified `lineage-23.2` device tree (`vbmeta` with `--flags 3`, 100% EROFS dynamic partitions, `ro.adb.secure=0` on `userdebug`).

## Build Variants (Vanilla / Core GApps + Gboard / microG)

### 1. Vanilla (default)
Upstream manifest does not bundle `vendor/gms`; running the standard build produces a clean Vanilla ZIP:

```bash
source build/envsetup.sh
lunch lmodroid_coful-bp4a-userdebug
mka bacon
```

### 2. Core GApps + Gboard
Since this ROM's manifest is Vanilla-only, flash **NikGapps Core + Addon Gboard** (or MindTheGapps) immediately after flashing the ROM ZIP and before the first boot (before formatting/booting into system).

### 3. microG + Aurora Store (no F-Droid)
Uses `WITH_COFUL_MICROG=true` via `vendor/partner_gms` (keeping F-Droid excluded):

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
export WITH_COFUL_MICROG=true
export TARGET_UNOFFICIAL_BUILD_ID=MicroG
source build/envsetup.sh
lunch lmodroid_coful-bp4a-userdebug
mka installclean
mka bacon
```

## Bring-Up Status

- [x] Device tree adapted from verified `lineage-23.2` base
- [ ] First compilation verified on `lmodroid-16`
- [ ] First boot & SELinux `Enforcing` verified on hardware

## Installation

- **Prerequisites:** Unlocked bootloader and **stock Android 12 firmware base** (`S3RWBS32.125-29-2-4-3` or equivalent).
- **Clean Install:** Flash the generated ZIP from recovery (Lineage Recovery / TWRP) and perform **Format Data**, then reboot to system.
