//
// Copyright (C) 2026 The LineageOS Project
//
// SPDX-License-Identifier: Apache-2.0
//

#include <dlfcn.h>
#include <stdint.h>
#include <utils/Thread.h>

namespace android {

namespace {
constexpr int32_t kInitialStrongValue = (1 << 28);
#if defined(__LP64__)
constexpr const char* kThreadRunSym = "_ZN7android6Thread3runEPKcim";
#else
constexpr const char* kThreadRunSym = "_ZN7android6Thread3runEPKcij";
#endif
using ThreadRunFn = status_t (*)(Thread*, const char*, int32_t, size_t);
}  // namespace

status_t Thread::run(const char* name, int32_t priority, size_t stack) {
    static ThreadRunFn orig_run = []() -> ThreadRunFn {
        void* sym = dlsym(RTLD_NEXT, kThreadRunSym);
        if (!sym) {
            void* handle = dlopen("libutils.so", RTLD_LAZY | RTLD_NOLOAD);
            if (handle) {
                sym = dlsym(handle, kThreadRunSym);
            }
        }
        return reinterpret_cast<ThreadRunFn>(sym);
    }();

    if (!orig_run) {
        return UNKNOWN_ERROR;
    }

    const bool was_initial = (getStrongCount() == kInitialStrongValue);
    if (was_initial) {
        incStrong(this);
    }

    const status_t res = orig_run(this, name, priority, stack);

    if (was_initial && getStrongCount() > 1) {
        decStrong(this);
    }

    return res;
}

}  // namespace android
