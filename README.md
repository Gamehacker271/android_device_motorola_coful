# PixelBuilds 14 (`unity` / Android 14 QPR2) Device Tree for Motorola Moto G31 (`coful` / `cofud`)

<p align="center">
  <img src=".github/coful.jpg" alt="Motorola Moto G31 (coful / cofud)" width="600" />
</p>

Device tree for **Motorola Moto G31** (`coful` / `cofud`, MediaTek Helio G85 / `mt6768`), adapted from `lineage-21` for **PixelBuilds 14** (`unity`) and verified against stock firmware `motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys` (`VENDOR_SECURITY_PATCH := 2023-12-01`).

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

## Build Instructions (`pixelbuilds-14`)

### Prerequisites
- Linux build host with `repo` and `git-lfs` installed (`git lfs install`).

### 1. Initialize Workspace & Local Manifest
```bash
mkdir -p ~/coful && cd ~/coful
repo init -u https://github.com/PixelBuildsROM/android_manifest.git -b unity --git-lfs
mkdir -p .repo/local_manifests
curl -fL -o .repo/local_manifests/coful.xml \
  https://raw.githubusercontent.com/Gamehacker271/android_device_motorola_coful/pixelbuilds-14/local_manifests/coful.xml
```

> **Note:** `coful.xml` omits `<remote>` declarations because PixelBuilds already defines both `github` and `gitlab` in its manifest.
> **Note on Moto Camera 4 (`vendor/motorola/motcamera`):** `local_manifests/coful.xml` automatically fetches stock Moto Camera 4 via Git LFS. If you prefer to build without it (falling back to the ROM's default camera app), remove the `vendor_motorola_motcamera` line from `.repo/local_manifests/coful.xml` before running `repo sync`.

### 2. Sync Sources
```bash
repo sync -c --force-sync --optimized-fetch --no-tags --no-clone-bundle --prune
```

### Optional: Release Signing Keys
If you want to sign builds with your own private keys (instead of test keys), place them under `vendor/lineage-priv/keys` before compiling.

### 3. Build ROM
```bash
source build/envsetup.sh
lunch aosp_coful-ap1a-userdebug
mka bacon
```

- **Output ZIP:** `out/target/product/coful/PixelBuilds_coful-*.zip`
- **Important:** Do **not** use `eng` builds on Android 14 (disables dexpreopt and selects `libartd`).
- **Notes:** Based on the verified `lineage-21` device tree (`vbmeta` with `--flags 3`, 100% EROFS dynamic partitions, `ro.adb.secure=0` on `userdebug`).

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
lunch aosp_coful-ap1a-userdebug
mka bacon
```

### 2. Vanilla (no GApps)
*(Upstream includes GMS unconditionally; this comments it out. Re-enable with `git -C vendor/gms checkout -- .` when switching back to Core GApps.)*

```bash
sed -i 's|^\(include vendor/gms/products/gms.mk\)|# \1|' vendor/pb/config/common.mk
source build/envsetup.sh
lunch aosp_coful-ap1a-userdebug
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
sed -i 's|^\(include vendor/gms/products/gms.mk\)|# \1|' vendor/pb/config/common.mk
export WITH_COFUL_MICROG=true
export TARGET_UNOFFICIAL_BUILD_ID=MicroG
source build/envsetup.sh
lunch aosp_coful-ap1a-userdebug
mka installclean
mka bacon
```

## Bring-Up Status

- [x] Device tree adapted from verified `lineage-21` base
- [ ] First compilation verified on `pixelbuilds-14`
- [ ] First boot & SELinux `Enforcing` verified on hardware

## Installation

- **Prerequisites:** Unlocked bootloader and **stock Android 12 firmware base** (`S3RWBS32.125-29-2-4-3` or equivalent).
- **Clean Install:** Flash the generated ZIP from recovery (Lineage Recovery / TWRP) and perform **Format Data**, then reboot to system.
