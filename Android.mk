#
# Copyright (C) 2026 The LineageOS Project
#
# SPDX-License-Identifier: Apache-2.0
#

LOCAL_PATH := $(call my-dir)

ifeq ($(TARGET_DEVICE),coful)
include $(call all-makefiles-under,$(LOCAL_PATH))

include $(CLEAR_VARS)

VULKAN_32_SYMLINK := $(TARGET_OUT_VENDOR)/lib/hw/vulkan.$(TARGET_BOARD_PLATFORM).so
$(VULKAN_32_SYMLINK): $(LOCAL_INSTALLED_MODULE)
	@echo "Vulkan 32-bit lib link: $@"
	@mkdir -p $(dir $@)
	@rm -rf $@
	$(hide) ln -sf /vendor/lib/egl/libGLES_mali.so $@

VULKAN_64_SYMLINK := $(TARGET_OUT_VENDOR)/lib64/hw/vulkan.$(TARGET_BOARD_PLATFORM).so
$(VULKAN_64_SYMLINK): $(LOCAL_INSTALLED_MODULE)
	@echo "Vulkan 64-bit lib link: $@"
	@mkdir -p $(dir $@)
	@rm -rf $@
	$(hide) ln -sf /vendor/lib64/egl/libGLES_mali.so $@

ALL_DEFAULT_INSTALLED_MODULES += $(VULKAN_32_SYMLINK) $(VULKAN_64_SYMLINK)
endif
