//
// Copyright (C) 2026 The LineageOS Project
//
// SPDX-License-Identifier: Apache-2.0
//

#include <android-base/file.h>
#include <android-base/strings.h>
#include <cstring>
#include <string>
#include <string_view>

namespace android {
namespace base {

bool StartsWith(const std::string& s, const char* prefix) {
    return strncmp(s.c_str(), prefix, strlen(prefix)) == 0;
}

std::string Trim(const std::string& s) {
    return Trim(std::string_view(s));
}

std::string Basename(const std::string& path) {
    return Basename(std::string_view(path));
}

std::string Dirname(const std::string& path) {
    return Dirname(std::string_view(path));
}

bool WriteStringToFd(const std::string& content, borrowed_fd fd) {
    return WriteStringToFd(std::string_view(content), fd);
}

}  // namespace base
}  // namespace android
