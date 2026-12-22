/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <cstddef>
#include <cstdint>

// Functions provided by the native host the WebAssembly module is embedded in.
#define TV_IMPORT(name) __attribute__((import_module("tv"), import_name(#name)))

extern "C"
{
  //! Create the GLES2 context and make it current on the calling thread. Returns 0 on failure.
  int tv_gl_init(int* width, int* height) TV_IMPORT(gl_init);
  //! Present the back buffer and wait until the display took it.
  void tv_gl_swap() TV_IMPORT(gl_swap);
  //! Fetch one input event. Returns 0 if there is none. type: 1 key down, 2 key up, 3 quit.
  int tv_next_event(int* type, int* sym, int* unicode) TV_IMPORT(next_event);
  //! Open 16 bit stereo output. Returns the period size in frames, 0 on failure.
  int tv_audio_open(int sampleRate) TV_IMPORT(audio_open);
  //! Queue frames, blocking while the buffer is full. Returns the frames consumed.
  int tv_audio_write(const int16_t* data, int frames) TV_IMPORT(audio_write);
  //! Frames queued but not played yet.
  int tv_audio_queued() TV_IMPORT(audio_queued);
  //! setsockopt() with the musl constants. Returns 0 or a negative error number.
  int tv_setsockopt(int fd, int level, int option, intptr_t value, size_t length)
      TV_IMPORT(setsockopt);
  void tv_audio_close() TV_IMPORT(audio_close);
}
