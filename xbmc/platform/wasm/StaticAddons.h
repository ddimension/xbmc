/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

//! A binary add-on that is linked into Kodi, see tools/wasm/addons.
struct StaticAddon
{
  const char* library; //!< library file name in the add-on's addon.xml
  int (*create)(void*);
  const char* (*getTypeVersion)(int);
  const char* (*getTypeMinVersion)(int);
};

extern "C" const StaticAddon KODI_STATIC_ADDONS[];
