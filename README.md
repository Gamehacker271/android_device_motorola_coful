# LineageOS 20 (Android 13) Device Tree for Motorola Moto G31 (`coful` / `cofud`)

Device tree for **Motorola Moto G31** (MediaTek Helio G85 / `mt6768`, `MT6769V/CZ`), verified against stock firmware `motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys`.

## Companion Repositories
- **Custom Kernel:** [`Gamehacker271/android_kernel_motorola_coful`](https://github.com/Gamehacker271/android_kernel_motorola_coful) (`main`) — Linux 4.19.191 with **EROFS**, **`CONFIG_RD_LZMA=y`**, **BakaSU**, **BPF/CGROUP_BPF**, **PSI**, **MEMCG**, and **BinderFS** enabled.
- **TWRP 12.1:** [`Gamehacker271/android_device_motorola_coful-twrp`](https://github.com/Gamehacker271/android_device_motorola_coful-twrp) (`twrp-12.1`) — Boot-as-recovery with FBEv2 decryption, EROFS + ext4, and MTP/ADB.
- **LineageOS MediaTek Base:**
  - [`LineageOS/android_hardware_mediatek`](https://github.com/LineageOS/android_hardware_mediatek) (`lineage-20`)
  - [`LineageOS/android_device_mediatek_sepolicy_vndr`](https://github.com/LineageOS/android_device_mediatek_sepolicy_vndr) (`lineage-20`)

## Device Specifications
| Component | Details |
|---|---|
| SoC | MediaTek Helio G85 (`mt6768` / `MT6769V/CZ`, 6x Cortex-A55 + 2x Cortex-A75) |
| GPU | ARM Mali-G52 MC2 (`ro.hardware.egl=meow`) |
| Display | 6.4" OLED `1080x2400` @ 60Hz (`420 dpi`), punch-hole cutout |
| Battery | `5010` mAh (`max_brightness=2047`) |
| Boot & Partitions | Boot Header v2, Recovery-as-Boot (`32 MiB` `boot`, LZMA ramdisk), A/B Dynamic Partitions (`super` `11.0 GiB`, **100% EROFS `lz4hc,9` / 4K pcluster**) |
| Security / TEE | Trustonic TEE (`vendor.trustonic.tee@1.1-service`), Keymaster 4.1, Gatekeeper 1.0, FBEv2 + Metadata Encryption (`md_udc`) |
| First API Level | Android 11 (SDK 30), Stock Vendor VNDK 31 |

## How to Sync and Build (on a Linux / Cloud Build Machine)
1. Initialize LineageOS 20 (`repo init -u https://github.com/LineageOS/android.git -b lineage-20.0 --git-lfs`).
2. Copy `local_manifests/coful.xml` to `.repo/local_manifests/coful.xml` and run `repo sync -c -j$(nproc)` (already includes [`Gamehacker271/proprietary_vendor_motorola_coful`](https://github.com/Gamehacker271/proprietary_vendor_motorola_coful), no phone connection required).
3. Build (generates 100% EROFS logical partitions automatically):
   ```bash
   source build/envsetup.sh
   lunch lineage_coful-userdebug
   mka bacon -j$(nproc)
   ```

## Bring-Up Status
- [x] Stock hardware, VINTF HALs, properties, display cutout, brightness, audio/media configs, and `proprietary-files.txt` extracted and validated
- [x] Kernel (`4.19.191`) verified with Android 13 requirements (eBPF, PSI, MEMCG, BinderFS, EROFS)
- [ ] First LineageOS 20 ROM build & hardware bring-up on a Linux/cloud build host
- [ ] SELinux `Enforcing` policy rules finalized from `logcat`/`avc` audits
