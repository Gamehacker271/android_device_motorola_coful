#
# Copyright (C) 2026 The LineageOS Project
#
# SPDX-License-Identifier: Apache-2.0
#

# Inherit from those products. Most specific first.
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)

# Inherit from coful device
$(call inherit-product, device/motorola/coful/device.mk)

# Disable ADB authentication on userdebug/eng builds for early-boot logcat
ifneq ($(TARGET_BUILD_VARIANT),user)
WITH_ADB_INSECURE := true
endif

# Synkaeon 1.0 (cnb / Android 17 QPR2 / CP4A)
SYNK_BUILD_TYPE := Official
TARGET_USES_PICO_GAPPS := true
TARGET_EXCLUDES_AUDIOFX := true
TARGET_SUPPORTS_QUICK_TAP := false
TARGET_SCREEN_WIDTH := 1080
TARGET_SCREEN_HEIGHT := 2400

# Official maintainer overlay
PRODUCT_PACKAGES += \
    SettingsOverlayCoful

# Inherit some common Lineage stuff.
# Default GApps / Core GApps configuration
WITH_GMS ?= true

# Optional microG + Aurora Store (no F-Droid) via vendor/partner_gms
ifeq ($(WITH_COFUL_MICROG),true)
$(call inherit-product-if-exists, vendor/partner_gms/products/gms.mk)
endif

$(call inherit-product, vendor/lineage/config/common_full_phone.mk)

PRODUCT_NAME := lineage_coful
PRODUCT_DEVICE := coful
PRODUCT_MANUFACTURER := motorola
PRODUCT_BRAND := motorola
PRODUCT_MODEL := moto g(31)

PRODUCT_GMS_CLIENTID_BASE := android-motorola

PRODUCT_BUILD_PROP_OVERRIDES += \
    BuildDesc="coful_g-user 12 S3RWBS32.125-29-2-4-3 3c754f release-keys" \
    BuildFingerprint=motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys
