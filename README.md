# RisingOS-Revived 17 QPR2 (`seventeen-qpr2` / Android 17 QPR2 / CP4A) Device Tree for Motorola Moto G31 (`coful` / `cofud`)

<p align="center">
  <img src=".github/coful.jpg" alt="Motorola Moto G31 (coful / cofud)" width="600" />
</p>

Device tree for **Motorola Moto G31** (`coful` / `cofud`, MediaTek Helio G85 / `mt6768`), adapted from `lineage-24.0` for **RisingOS-Revived 17 QPR2** (`seventeen-qpr2`) and verified against stock firmware `motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys` (`VENDOR_SECURITY_PATCH := 2023-12-01`).

## Available Branches

| Android | ROM | Device Tree Branch | Vendor Tree Branch |
|---|---|---|---|
| Android 13 | LineageOS 20.0 | [`lineage-20`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-20) | `lineage-20` |
| Android 13 | crDroid 9 | [`crdroid-9`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/crdroid-9) | `lineage-20` |
| Android 13 | AlphaDroid 1.x (`alpha-13`) | [`alphadroid-13`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/alphadroid-13) | `lineage-20` |
| Android 13 | AICP 18.0 (`t13.0`) | [`aicp-18`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/aicp-18) | `lineage-20` |
| Android 13 | BaikalOS 13.0 (`13.0`) | [`baikalos-13`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/baikalos-13) | `lineage-20` |
| Android 13 | LeafOS 2.0 (`leaf-2.0`) | [`leafos-2.0`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/leafos-2.0) | `lineage-20` |
| Android 13 | LMODroid 4.0 (`thirteen`) | [`lmodroid-13`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lmodroid-13) | `lineage-20` |
| Android 13 | LineageOS-UL 20.0 (`lineage-20.0`) | [`lineage-ul-20`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-ul-20) | `lineage-20` |
| Android 13 | ForkLineageOS 20.0 (`lineage-20.0`) | [`forklineage-20`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/forklineage-20) | `lineage-20` |
| Android 13 | Havoc-OS 6.x (`thirteen`) | [`havoc-13`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/havoc-13) | `lineage-20` |
| Android 13 | SparkOS 13 (`pyro`) | [`spark-13`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/spark-13) | `lineage-20` |
| Android 13 | /e/OS (`v1-t`) | [`eos-13`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/eos-13) | `lineage-20` |
| Android 13 | iodéOS 4 (`v4-staging`) | [`iode-4`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/iode-4) | `lineage-20` |
| Android 14 | LineageOS 21.0 | [`lineage-21`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-21) | `lineage-21` |
| Android 14 | Evolution X 9.x (`udc`) | [`evox-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/evox-14) | `lineage-21` |
| Android 14 | crDroid 10 (`14.0`) | [`crdroid-10`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/crdroid-10) | `lineage-21` |
| Android 14 | AlphaDroid 2.x (`alpha-14`) | [`alphadroid-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/alphadroid-14) | `lineage-21` |
| Android 14 | RisingOS 14 (`fourteen`) | [`rising-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/rising-14) | `lineage-21` |
| Android 14 | AICP 19.0 (`u14.0`) | [`aicp-19`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/aicp-19) | `lineage-21` |
| Android 14 | LeafOS 3.2 (`leaf-3.2`) | [`leafos-3.2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/leafos-3.2) | `lineage-21` |
| Android 14 | LMODroid 5.0 (`fourteen`) | [`lmodroid-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lmodroid-14) | `lineage-21` |
| Android 14 | LineageOS-UL 21.0 (`lineage-21.0`) | [`lineage-ul-21`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-ul-21) | `lineage-21` |
| Android 14 | /e/OS U (`v1-u`) | [`eos-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/eos-14) | `lineage-21` |
| Android 14 | iodéOS 5 (`v5-staging`) | [`iode-5`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/iode-5) | `lineage-21` |
| Android 14 | EverestOS 14 (`14`) | [`everest-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/everest-14) | `lineage-21` |
| Android 14 | OrionOS 14 (`14.0`) | [`orion-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/orion-14) | `lineage-21` |
| Android 14 | ProjectSakura 14 (`14`) | [`sakura-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/sakura-14) | `lineage-21` |
| Android 14 | BlackIron 4.9 (`u14_QPR3`) | [`blackiron-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/blackiron-14) | `lineage-21` |
| Android 14 | WitAqua 1.0 (`14`) | [`witaqua-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/witaqua-14) | `lineage-21` |
| Android 14 QPR2 | PixelBuilds 14 (`unity`) | [`pixelbuilds-14`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/pixelbuilds-14) | `lineage-21` |
| Android 15 | LineageOS 22.2 | [`lineage-22.2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-22.2) | `lineage-22.2` |
| Android 15 | Project Infinity-X 2.9 | [`infinityx-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/infinityx-15) | `lineage-22.2` |
| Android 15 | crDroid 11 (`15.0`) | [`crdroid-11`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/crdroid-11) | `lineage-22.2` |
| Android 15 | Evolution X 10.x (`vic`) | [`evox-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/evox-15) | `lineage-22.2` |
| Android 15 | AlphaDroid 3.x (`alpha-15.2`) | [`alphadroid-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/alphadroid-15) | `lineage-22.2` |
| Android 15 | DerpFest 15.2 (`15.2`) | [`derpfest-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/derpfest-15) | `lineage-22.2` |
| Android 15 | WitAqua 2.x (`15.2`) | [`witaqua-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/witaqua-15) | `lineage-22.2` |
| Android 15 | AxionAOSP 15 (`lineage-22.2`) | [`axion-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/axion-15) | `lineage-22.2` |
| Android 15 | AICP 20.0 (`v15.0`) | [`aicp-20`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/aicp-20) | `lineage-22.2` |
| Android 15 | BlackIron 15 (`v15_QPR2`) | [`blackiron-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/blackiron-15) | `lineage-22.2` |
| Android 15 | SuperiorOS 15 (`fifteen-los`) | [`superior-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/superior-15) | `lineage-22.2` |
| Android 15 | LMODroid 6.0 (`fifteen-qpr2`) | [`lmodroid-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lmodroid-15) | `lineage-22.2` |
| Android 15 | BaikalOS 15.0 (`15.0`) | [`baikalos-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/baikalos-15) | `lineage-22.2` |
| Android 15 | ProjectSakura 15 (`15`) | [`sakura-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/sakura-15) | `lineage-22.2` |
| Android 15 | MistOS 15 (`vic`) | [`mistos-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/mistos-15) | `lineage-22.2` |
| Android 15 | iodéOS 6 (`v6-staging`) | [`iode-6`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/iode-6) | `lineage-22.2` |
| Android 15 | /e/OS A15 (`a15`) | [`eos-15`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/eos-15) | `lineage-22.2` |
| Android 16 | LineageOS 23.2 | [`lineage-23.2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-23.2) | `lineage-23.2` |
| Android 16 | Project Infinity-X 3.12 | [`infinityx-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/infinityx-16) | `lineage-23.2` |
| Android 16 | crDroid 12 (`16.0`) | [`crdroid-12`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/crdroid-12) | `lineage-23.2` |
| Android 16 | Evolution X 11.x (`bka`) | [`evox-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/evox-16) | `lineage-23.2` |
| Android 16 | AlphaDroid 4.x (`alpha-16.2`) | [`alphadroid-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/alphadroid-16) | `lineage-23.2` |
| Android 16 | RisingOS-Revived 16 (`sixteen-qpr2`) | [`rising-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/rising-16) | `lineage-23.2` |
| Android 16 | Project Matrixx 12 (`16.2`) | [`matrixx-12`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/matrixx-12) | `lineage-23.2` |
| Android 16 | DerpFest 16.2 (`16.2`) | [`derpfest-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/derpfest-16) | `lineage-23.2` |
| Android 16 | Lunaris-AOSP 16.2 (`16.2`) | [`lunaris-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lunaris-16) | `lineage-23.2` |
| Android 16 | AxionAOSP 16 (`lineage-23.2`) | [`axion-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/axion-16) | `lineage-23.2` |
| Android 16 | WitAqua 3.x (`16.2`) | [`witaqua-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/witaqua-16) | `lineage-23.2` |
| Android 16 | MistOS 16.2 (`16.2`) | [`mistos-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/mistos-16) | `lineage-23.2` |
| Android 16 | AICP 21.0 (`w16.2`) | [`aicp-21`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/aicp-21) | `lineage-23.2` |
| Android 16 QPR0 | LeafOS 5.0 (`leaf-5.0`) | [`leafos-5.0`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/leafos-5.0) | `lineage-23.2` |
| Android 16 | LMODroid 7.0 (`sixteen-qpr2`) | [`lmodroid-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lmodroid-16) | `lineage-23.2` |
| Android 16 | /e/OS A16.2 (`a16.2`) | [`eos-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/eos-16) | `lineage-23.2` |
| Android 16 | iodéOS 7 (`v7-staging`) | [`iode-7`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/iode-7) | `lineage-23.2` |
| Android 16 | BaikalOS 16.0 (`16.0`) | [`baikalos-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/baikalos-16) | `lineage-23.2` |
| Android 16 | ProjectSakura 16.3 (`16.3`) | [`sakura-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/sakura-16) | `lineage-23.2` |
| Android 16 | SuperiorOS 16.2 (`16.2`) | [`superior-16`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/superior-16) | `lineage-23.2` |
| Android 17 | LineageOS 24.0 | [`lineage-24.0`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lineage-24.0) | `lineage-24.0` |
| Android 17 QPR2 | Evolution X 12.6 (`cnb-q2`) | [`evox-17-qpr2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/evox-17-qpr2) | `lineage-24.0` |
| Android 17 QPR2 | PixelOS 17.2 (`seventeen-qpr2`) | [`pixelos-17-qpr2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/pixelos-17-qpr2) | `lineage-24.0` |
| Android 17 | crDroid 13 (`17.0`) | [`crdroid-13`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/crdroid-13) | `lineage-24.0` |
| Android 17 | Project Infinity-X 17 (`17`) | [`infinityx-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/infinityx-17) | `lineage-24.0` |
| Android 17 QPR2 | RisingOS-Revived 17 QPR2 (`seventeen-qpr2`) | [`rising-17-qpr2`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/rising-17-qpr2) | `lineage-24.0` |
| Android 17 | DerpFest 17 (`17`) | [`derpfest-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/derpfest-17) | `lineage-24.0` |
| Android 17 | AxionAOSP 17 (`lineage-24.0`) | [`axion-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/axion-17) | `lineage-24.0` |
| Android 17 | WitAqua 17.0 (`17.0`) | [`witaqua-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/witaqua-17) | `lineage-24.0` |
| Android 17 | MistOS 17.0 (`17.0`) | [`mistos-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/mistos-17) | `lineage-24.0` |
| Android 17 | LMODroid 8.0 (`seventeen-qpr0`) | [`lmodroid-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/lmodroid-17) | `lineage-24.0` |
| Android 17 | /e/OS A17 (`a17`) | [`eos-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/eos-17) | `lineage-24.0` |
| Android 17 | iodéOS 8 (`v8-staging`) | [`iode-8`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/iode-8) | `lineage-24.0` |
| Android 17 | BaikalOS 17.0 (`17.0`) | [`baikalos-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/baikalos-17) | `lineage-24.0` |
| Android 17 | ProjectSakura 17 (`17`) | [`sakura-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/sakura-17) | `lineage-24.0` |
| Android 17 | SuperiorOS 17.0 (`17.0`) | [`superior-17`](https://github.com/Gamehacker271/android_device_motorola_coful/tree/superior-17) | `lineage-24.0` |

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

## Build Instructions (`rising-17-qpr2`)

### Prerequisites
- Linux build host with `repo` and `git-lfs` installed (`git lfs install`).

### 1. Initialize Workspace & Local Manifest
```bash
mkdir -p ~/coful-a17 && cd ~/coful-a17
repo init -u https://github.com/RisingOS-Revived/android.git -b seventeen-qpr2 --git-lfs
mkdir -p .repo/local_manifests
curl -fL -o .repo/local_manifests/coful.xml \
  https://raw.githubusercontent.com/Gamehacker271/android_device_motorola_coful/rising-17-qpr2/local_manifests/coful.xml
```

> **Note:** `coful.xml` defines the `gitlab` remote only because RisingOS-Revived already defines `github`.
> **Note on Moto Camera 4 (`vendor/motorola/motcamera`):** `local_manifests/coful.xml` automatically fetches stock Moto Camera 4 via Git LFS. If you prefer to build without it (falling back to the ROM's default camera app), remove the `vendor_motorola_motcamera` line from `.repo/local_manifests/coful.xml` before running `repo sync`.

### 2. Sync Sources
```bash
repo sync -c --force-sync --optimized-fetch --no-tags --no-clone-bundle --prune
```

### Optional: Release Signing Keys
If you want to sign builds with your own private keys (instead of test keys), place them under `vendor/lineage-priv/keys` before compiling.

### 3. Pre-Build Tree Patches
Neither `BLASTBufferQueue.cpp` (`epoll_pwait2` is natively backported in KernelOSS Build #16+) nor `packages/modules/Bluetooth` patches are needed in Android 17. Apply these required QPR2 kernel `4.19` and MTK IMS patches before compiling:

```bash
# VendorTree ships stock android.hardware.vibrator-service.mediatek; avoid duplicate IVibrator/default VINTF entry
rm -rf hardware/mediatek/aidl/vibrator

# Relax strict kernel 5.4 / 5.10 / 5.15 / 6.1 checks in NetBpfLoad and BpfHandler (kernel 4.19 compatibility)
sed -i '/Android 25Q2 requires kernel 5.4/{s/ALOGE/ALOGW/;n;/return 6;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i '/Android 25Q4 requires kernel 5.10/{s/ALOGE/ALOGW/;n;/return 7;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i '/Android 26Q3 requires kernel 5.15/{s/ALOGE/ALOGW/;n;/return 7;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i '/Android 27Q2 requires kernel 6.1/{s/ALOGE/ALOGW/;n;/return 7;/d}' packages/modules/Connectivity/bpf/loader/NetBpfLoad.cpp
sed -i 's|return Error() << "25Q2+ platform with kernel version < 5.4.0 is unsupported";|// 4.19 compat: allow < 5.4.0|' packages/modules/Connectivity/bpf/netd/BpfHandler.cpp
sed -i 's/if (isAtLeast26Q4 || (isAtLeast26Q2 && isAtLeastKernelVersion(6, 1)))/if ((isAtLeast26Q4 \&\& isAtLeastKernelVersion(5, 15)) || (isAtLeast26Q2 \&\& isAtLeastKernelVersion(6, 1)))/g' packages/modules/Connectivity/bpf/netd/BpfHandler.cpp
sed -i 's/4_19, 5_4, T, 25Q2)/4_19, 5_4, T, MAXAPI)/g' packages/modules/Connectivity/bpf/progs/netd.c

# Kernel 4.19 compat: mark bpfRingbufProg.bpf non-critical and do not abort in Loader.cpp for filterPowerSupplyEvents.o
sed -i 's/critical: true,/critical: false,/' system/bpf/loader/bpfloader.rs
sed -i 's/if (critical) success = false;/if (critical) ALOGW("4.19 compat: ignoring critical vendor bpf failure");/' system/bpf/loader/Loader.cpp

# Kernel 4.19 compat: skip BPF ringbuf (Linux 5.8+) in LocalNetEventHandler and LoopbackEventHandler
sed -i 's/return GetRingbuf()->GetDuplicateFd();/auto *rb = GetRingbuf(); return rb ? rb->GetDuplicateFd() : android::base::unique_fd();/' packages/modules/Connectivity/service/native/libs/libeventpolling/include/libeventpolling/LocalNetEventHandler.h
sed -i 's/static LocalNetEventRingbuf \*const sRingbuf =/if (android::bpf::kernelVersion() < KVER(5, 8, 0)) return nullptr;\n    static LocalNetEventRingbuf *const sRingbuf =/' packages/modules/Connectivity/service/native/libs/libeventpolling/LocalNetEventHandler.cpp
sed -i 's/std::vector<uint32_t> uids_pids;/std::vector<uint32_t> uids_pids;\n    if (!GetRingbuf()) return {};/' packages/modules/Connectivity/service/native/libs/libeventpolling/LocalNetEventHandler.cpp
sed -i 's/static bpf::RingbufEventPoller<LoopbackAccessEvent> \*const sPoller =/if (android::bpf::kernelVersion() < KVER(5, 8, 0)) return nullptr;\n    static bpf::RingbufEventPoller<LoopbackAccessEvent> *const sPoller =/' packages/modules/Connectivity/service/native/libs/libeventpolling/LoopbackEventHandler.cpp
sed -i 's/if (mMetricsEnabled || mNoteOpsEnabled)/if (mRingbufFd != null \&\& (mMetricsEnabled || mNoteOpsEnabled))/' packages/modules/Connectivity/service/src/com/android/server/connectivity/LocalNetEventListener.java

# Kernel 4.19 compat (Android 17 QPR2): remove cgroup2 "memory_recursiveprot" (requires Linux 5.7+)
sed -i 's/"memory_recursiveprot"/nullptr/' system/core/libprocessgroup/setup/cgroup_map_write.cpp

# Android 17 QPR2 compat: disable optimize_signaled_fence in LayerSnapshot.cpp (prevents SurfaceFlinger abort)
sed -i 's/FlagManager::getInstance().optimize_signaled_fence()/(false)/' frameworks/native/services/surfaceflinger/FrontEnd/LayerSnapshot.cpp

# Android 17 QPR2 vendor compat: export non-const unwindstack::Elf::GetRelPc alias for libudf.so (camerahalserver)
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

# IMS/VoLTE MTK compat: restore TelephonyMetrics stub removed in Android 16/17 (required by ImsService.apk)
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
lunch lineage_coful-cp4a-userdebug
mka bacon
```

- **Output ZIP:** `out/target/product/coful/RisingOS_Revived-*.zip`

## Build Variants (Core GApps + Gboard / Vanilla / microG)

### 1. Core GApps + Gboard (default)
GApps is enabled by default in `*_coful.mk`. Trim `vendor/gms` to **Core GApps + Gboard** (removing Chrome, YouTube, Gmail, Drive, Maps, Photos, etc. while keeping `LatinIMEGooglePrebuilt`, GMS Core, Play Store, SetupWizard, and WebView) before building:

```bash
python3 - << 'PY'
from pathlib import Path
import re

BLOAT = {
    "Chrome", "Chrome-Stub", "TrichromeChrome", "TrichromeChrome-Stub",
    "YouTube", "YouTubeMusicPrebuilt", "Music2", "Videos",
    "PrebuiltGmail", "Gmail2", "Drive", "Docs", "Sheets", "Slides", "Keep",
    "FilesPrebuilt", "Photos", "Maps",
    "CalendarGooglePrebuilt", "CalendarGoogle", "PrebuiltDeskClockGoogle",
    "CalculatorGooglePrebuilt", "GoogleContacts", "GoogleDialer", "PrebuiltBugle",
    "GoogleTTS", "Velvet", "QuickSearchBox", "RecorderPrebuilt",
    "Meet", "Duo", "News", "PlayGames", "Books",
    "WellbeingPrebuilt", "DigitalWellbeing", "SafetyHubPrebuilt",
    "WeatherPixelPrebuilt", "PixelWeather", "AiCorePrebuilt",
    "AndroidAutoStubPrebuilt", "MarkupGoogle", "MarkupGoogle_v2",
    "SoundAmplifierPrebuilt", "SwitchAccess", "talkback", "LiveTranscribe",
    "HealthConnect", "PixelBuds", "TipsPrebuilt", "ScribePrebuilt", "Tycho",
    "GoogleCamera", "PixelCameraServices", "DreamlinerUpdater",
    "DreamlinerDreams", "DiagnosticsToolPrebuilt", "TurboPrebuilt",
    "LocationHistoryPrebuilt", "ArCore",
}
KEEP = {"LatinIMEGooglePrebuilt"}  # Always keep Gboard

root = Path("vendor/gms")
if not root.exists():
    print(f"WARN: {root} not found; skipping trim")
else:
    touched = 0
    for mk in sorted(root.rglob("*.mk")):
        if "blobs" in mk.parts:
            continue
        lines = mk.read_text(encoding="utf-8", errors="ignore").splitlines(keepends=True)
        out = []
        removed = 0
        for line in lines:
            tok = line.strip().rstrip("\\").strip()
            if tok in BLOAT and tok not in KEEP:
                had_bs = line.rstrip("\r\n").endswith("\\")
                if not had_bs and out:
                    prev = out[-1].rstrip("\r\n")
                    if prev.rstrip().endswith("\\"):
                        nl = "\n" if out[-1].endswith("\n") else ""
                        out[-1] = prev.rstrip()[:-1].rstrip() + nl
                removed += 1
                continue
            out.append(line)
        if removed:
            mk.write_text("".join(out), encoding="utf-8")
            touched += 1
            print(f"Trimmed {removed} bloat entries from {mk}")
    print(f"Core GApps + Gboard trim done ({touched} files updated)")
PY
```

```bash
source build/envsetup.sh
lunch lineage_coful-cp4a-userdebug
mka bacon
```

### 2. Vanilla (no GApps)
```bash
export WITH_GMS=false
source build/envsetup.sh
lunch lineage_coful-cp4a-userdebug
mka installclean
mka bacon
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
mka bacon
```

## Bring-Up Status

- [x] Device tree adapted from verified `lineage-24.0` base
- [ ] First compilation verified on `rising-17-qpr2`
- [ ] First boot & SELinux `Enforcing` verified on hardware

## Known Issues

- **Moto Camera 4 Slow Motion (`120fps` SMVR):** Recording slow-motion video freezes `camerahalserver` (`P2SMNode` / `fpipe.p2g.tuning` buffer pool timeout) until the camera HAL restarts. Normal photo and video recording work fine.

## Installation

- **Prerequisites:** Unlocked bootloader and **stock Android 12 firmware base** (`S3RWBS32.125-29-2-4-3` or equivalent).
- **Clean Install:** Flash the generated ZIP from recovery (Lineage Recovery / TWRP) and perform **Format Data**, then reboot to system.
