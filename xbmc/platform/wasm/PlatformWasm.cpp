/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "PlatformWasm.h"

#include <time.h>

#include "cores/AudioEngine/Sinks/AESinkTv.h"
#include "platform/wasm/TvHost.h"
#include "windowing/wasm/WinSystemTvGLESContext.h"

#include <cstdlib>

CPlatform* CPlatform::CreateInstance()
{
  return new CPlatformWasm();
}

bool CPlatformWasm::InitStageOne()
{
  if (!std::getenv("HOME"))
    setenv("HOME", "/home/web_user", 1);

  if (!CPlatformPosix::InitStageOne())
    return false;

  CWinSystemTvGLESContext::Register();
  CAESinkTv::Register();
  return true;
}

// Emscripten's clock_gettime() fails for the coarse and raw clocks although it declares them. libnfs,
// libmicrohttpd and spdlog use them without checking and would continue with an uninitialised time.
extern "C" int __clock_gettime(clockid_t clock, struct timespec* ts);
extern "C" int clock_gettime(clockid_t clock, struct timespec* ts)
{
  if (clock == CLOCK_REALTIME_COARSE)
    clock = CLOCK_REALTIME;
  else if (clock == CLOCK_MONOTONIC_RAW || clock == CLOCK_MONOTONIC_COARSE ||
           clock == CLOCK_BOOTTIME)
    clock = CLOCK_MONOTONIC;
  return __clock_gettime(clock, ts);
}

// Emscripten's own version always fails. The TCP and buffer size options matter for network files.
extern "C" int __syscall_setsockopt(
    int fd, int level, int option, intptr_t value, size_t length, int /*unused*/)
{
  return tv_setsockopt(fd, level, option, value, length);
}
