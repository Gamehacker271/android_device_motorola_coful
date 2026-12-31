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

# Inherit some common Lineage stuff.
# Optional microG + Aurora Store (no F-Droid) via vendor/partner_gms
ifeq ($(WITH_COFUL_MICROG),true)
$(call inherit-product-if-exists, vendor/partner_gms/products/gms.mk)
endif

$(call inherit-product, vendor/lineage/config/common_full_phone.mk)

# AngelOS bundled MindTheGapps (vendor/gapps); disable with WITH_GAPPS=false
ifneq ($(WITH_GAPPS),false)
ifneq ($(WITH_COFUL_MICROG),true)
$(call inherit-product-if-exists, vendor/gapps/arm64/arm64-vendor.mk)
endif
endif

PRODUCT_NAME := lineage_coful
PRODUCT_DEVICE := coful
PRODUCT_MANUFACTURER := motorola
PRODUCT_BRAND := motorola
PRODUCT_MODEL := moto g(31)

PRODUCT_GMS_CLIENTID_BASE := android-motorola

PRODUCT_BUILD_PROP_OVERRIDES += \
    BuildDesc="coful_g-user 12 S3RWBS32.125-29-2-4-3 3c754f release-keys" \
    BuildFingerprint=motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys
