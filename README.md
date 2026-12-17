# LineageOS 21 (Android 14) Device Tree for Motorola Moto G31 (`coful` / `cofud`)

Device tree for **Motorola Moto G31** (MediaTek Helio G85 / `mt6768`, `MT6769V/CZ`), verified against stock firmware `motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys` (`VENDOR_SECURITY_PATCH := 2023-12-01`).

## Companion Repositories
| Component | Repository | Branch |
|---|---|---|
| Proprietary Vendor | [`Gamehacker271/proprietary_vendor_motorola_coful`](https://github.com/Gamehacker271/proprietary_vendor_motorola_coful) | `lineage-21` |
| Stock Moto Camera 4 (Git LFS) | [`Gamehacker271/vendor_motorola_motcamera`](https://gitlab.com/Gamehacker271/vendor_motorola_motcamera) | `lineage-21` |
| Custom Kernel | [`Gamehacker271/android_kernel_motorola_coful`](https://github.com/Gamehacker271/android_kernel_motorola_coful) | `main` |
| TWRP 12.1 Recovery | [`Gamehacker271/android_device_motorola_coful-twrp`](https://github.com/Gamehacker271/android_device_motorola_coful-twrp) | `twrp-12.1` |
| LineageOS MediaTek Hardware | [`LineageOS/android_hardware_mediatek`](https://github.com/LineageOS/android_hardware_mediatek) | `lineage-21` |
| LineageOS MediaTek SEPolicy | [`LineageOS/android_device_mediatek_sepolicy_vndr`](https://github.com/LineageOS/android_device_mediatek_sepolicy_vndr) | `lineage-21` |
| LineageOS Motorola Hardware | [`LineageOS/android_hardware_motorola`](https://github.com/LineageOS/android_hardware_motorola) | `lineage-21` |

## Device Specifications
| Component | Details |
|---|---|
| SoC | MediaTek Helio G85 (`mt6768` / `MT6769V/CZ`, 6x Cortex-A55 + 2x Cortex-A75) |
| GPU | ARM Mali-G52 MC2 (`ro.hardware.egl=meow`) |
| Display | 6.4" OLED `1080x2400` @ 60Hz (`420 dpi`), punch-hole cutout |
| Battery | `5010` mAh (`max_brightness=2047`) |
| Boot & Partitions | Boot Header v2, Recovery-as-Boot (`32 MiB` `boot`, LZMA ramdisk), A/B Dynamic Partitions (`super` `11.0 GiB`, **100% EROFS `lz4hc,9` / 4K pcluster**) |
| Security / TEE | Trustonic TEE (`vendor.trustonic.tee@1.1-service`), Keymaster 4.1, Gatekeeper 1.0, FBEv2 + Metadata Encryption (`md_udc`) |
| First API Level | Android 11 (SDK 30), Stock Vendor VNDK 31 (`2023-12-01`) |

## Build Instructions (LineageOS 21 / Android 14)

### Prerequisites
- Linux build host with `repo` and `git-lfs` installed (`git lfs install`).

### 1. Initialize Workspace & Local Manifest
```bash
mkdir -p ~/lineage-21 && cd ~/lineage-21
repo init -u https://github.com/LineageOS/android.git -b lineage-21.0 --git-lfs --depth=1
mkdir -p .repo/local_manifests
curl -fL -o .repo/local_manifests/coful.xml \
  https://raw.githubusercontent.com/Gamehacker271/android_device_motorola_coful/lineage-21/local_manifests/coful.xml
```

> **Note on Moto Camera 4 (`vendor/motorola/motcamera`):** `coful.xml` automatically fetches stock Moto Camera 4 (`MotCamera4.apk` + `MotCamera3AI.apk`) from GitLab via Git LFS. If you prefer to build without it (falling back to LineageOS Aperture), remove the `vendor_motorola_motcamera` line from `.repo/local_manifests/coful.xml` before syncing.

### 2. Sync Sources
```bash
repo sync -c --force-sync --optimized-fetch --no-tags --no-clone-bundle --prune -j$(nproc --all)
```

### 3. Build ROM
```bash
source build/envsetup.sh
breakfast coful            # userdebug (recommended for testing)
# Or for a user build:
# breakfast coful user
mka bacon -j$(nproc)
```

## Bring-Up Status (`lineage-21`)
- [x] Inherited verified `lineage-20` baseline: SELinux `Enforcing`, 100% EROFS dynamic partitions, VoLTE/IMS, FM Radio, Dolby Atmos, Moto Camera 4, Bluetooth SCO audio, Fingerprint/GateKeeper, and MotoActions
- [x] `local_manifests/coful.xml` updated to track `lineage-21` branches (keeping `VENDOR_SECURITY_PATCH := 2023-12-01`)
- [ ] First LineageOS 21 (Android 14) compilation and Soong/SELinux verification
- [ ] Live hardware verification on LineageOS 21
