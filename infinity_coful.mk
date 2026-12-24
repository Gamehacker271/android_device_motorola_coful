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

# Project Infinity-X flags
INFINITY_BUILD_TYPE := UNOFFICIAL
INFINITY_MAINTAINER := Gamehacker271
TARGET_SUPPORTS_BLUR := false
WITH_GAPPS ?= false
TARGET_SHIPS_FULL_GAPPS := false

# Inherit some common Infinity-X stuff.
$(call inherit-product, vendor/infinity/config/common_full_phone.mk)

PRODUCT_NAME := infinity_coful
PRODUCT_DEVICE := coful
PRODUCT_MANUFACTURER := motorola
PRODUCT_BRAND := motorola
PRODUCT_MODEL := moto g(31)

PRODUCT_GMS_CLIENTID_BASE := android-motorola

# About Phone (Project Infinity-X)
PRODUCT_SYSTEM_PROPERTIES += \
    ro.product.marketname=moto g(31) \
    ro.infinity.soc=MediaTek Helio G85 \
    ro.infinity.battery=5000 mAh \
    ro.infinity.display=1080 x 2400, 60 Hz \
    ro.infinity.camera=50MP + 8MP + 2MP

PRODUCT_BUILD_PROP_OVERRIDES += \
    BuildDesc="coful_g-user 12 S3RWBS32.125-29-2-4-3 3c754f release-keys" \
    BuildFingerprint=motorola/coful_g/coful:12/S3RWBS32.125-29-2-4-3/3c754f:user/release-keys
