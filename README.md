# iodéOS 5 (`v5-staging` / Android 14) Device Tree for Motorola Moto G31 (`coful` / `cofud`)

<p align="center">
  <img src=".github/coful.jpg" alt="Motorola Moto G31 (coful / cofud)" width="600" />
</p>

Device tree for **Motorola Moto G31** (`coful` / `cofud`, MediaTek Helio G85 / `mt6768`), adapted from `lineage-21` for **iodéOS 5** (`v5-staging`) and verified against stock firmware `motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys` (`VENDOR_SECURITY_PATCH := 2023-12-01`).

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

## Build Instructions (`iode-5`)

### Prerequisites
- Linux build host with `repo` and `git-lfs` installed (`git lfs install`).

### 1. Initialize Workspace & Local Manifest
```bash
mkdir -p ~/coful && cd ~/coful
repo init -u https://gitlab.iode.tech/os/public/manifests/android.git -b v5-staging --git-lfs
mkdir -p .repo/local_manifests
curl -fL -o .repo/local_manifests/coful.xml \
  https://raw.githubusercontent.com/Gamehacker271/android_device_motorola_coful/iode-5/local_manifests/coful.xml
```

> **Note:** `coful.xml` defines the `gitlab` remote only because iodéOS already defines `github`.
> **Note on Moto Camera 4 (`vendor/motorola/motcamera`):** `local_manifests/coful.xml` automatically fetches stock Moto Camera 4 via Git LFS. If you prefer to build without it (falling back to the ROM's default camera app), remove the `vendor_motorola_motcamera` line from `.repo/local_manifests/coful.xml` before running `repo sync`.

### 2. Sync Sources
```bash
repo sync -c --force-sync --optimized-fetch --no-tags --no-clone-bundle --prune
# Optional: if vendor/extra contains Git LFS pointers after sync
(cd vendor/extra && git lfs pull)

```

### Optional: Release Signing Keys
If you want to sign builds with your own private keys (instead of test keys), place them under `vendor/lineage-priv/keys` before compiling.

### 3. Build ROM
```bash
source build/envsetup.sh
lunch lineage_coful-ap2a-userdebug
mka bacon
```

- **Output ZIP:** `out/target/product/coful/iode-5.*.zip`
- **Important:** Do **not** use `eng` builds on Android 14 (disables dexpreopt and selects `libartd`).
- **Notes:** Based on the verified `lineage-21` device tree (`vbmeta` with `--flags 3`, 100% EROFS dynamic partitions, `ro.adb.secure=0` on `userdebug`).

## Build Variants (microG Native)

- **microG (default / built-in):** This privacy-focused ROM ships **microG** and its app store natively from upstream (no `vendor/partner_gms` setup or extra flags required).
- **Google GApps:** Not supported by upstream design.

## Bring-Up Status

- [x] Device tree adapted from verified `lineage-21` base
- [ ] First compilation verified on `iode-5`
- [ ] First boot & SELinux `Enforcing` verified on hardware

## Installation

- **Prerequisites:** Unlocked bootloader and **stock Android 12 firmware base** (`S3RWBS32.125-29-2-4-3` or equivalent).
- **Clean Install:** Flash the generated ZIP from recovery (Lineage Recovery / TWRP) and perform **Format Data**, then reboot to system.
