/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "CPUInfoWasm.h"


std::shared_ptr<CCPUInfo> CCPUInfo::GetCPUInfo()
{
  return std::make_shared<CCPUInfoWasm>();
}

CCPUInfoWasm::CCPUInfoWasm()
{
  // The host has no query for this; Tizen TVs of this generation have four cores.
  m_cpuCount = 4;

  m_cpuModel = "WebAssembly";

  for (int core = 0; core < m_cpuCount; core++)
  {
    CoreInfo coreInfo;
    coreInfo.m_id = core;
    m_cores.emplace_back(coreInfo);
  }
}

int CCPUInfoWasm::GetUsedPercentage()
{
  return 0;
}

float CCPUInfoWasm::GetCPUFrequency()
{
  return 0.0f;
}
