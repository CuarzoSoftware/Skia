/*
 * Copyright 2021 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "modules/skunicode/src/SkUnicode_icupriv.h"

// ICU linked at build time (not dlopen()ed): the library is a regular dependency of libcz-skia,
// which every distro's packaging tools pick up (and nothing depends on the unversioned
// libicuuc.so, which only ICU's development package installs)
std::unique_ptr<SkICULib> SkLoadICULib() {
    return std::make_unique<SkICULib>(SkICULib{
        #define SKICU_FUNC(funcname) &funcname,
        SKICU_EMIT_FUNCS
        #undef SKICU_FUNC
#if U_ICU_VERSION_MAJOR_NUM >= 69
        &ubrk_clone,
        nullptr,
#else
        nullptr,
        &ubrk_safeClone,
#endif
        &ubrk_getLocaleByType,
    });
}
