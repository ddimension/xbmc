/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "ProcessInfoTv.h"

CProcessInfo* CProcessInfoTv::Create()
{
  return new CProcessInfoTv();
}

void CProcessInfoTv::Register()
{
  CProcessInfo::RegisterProcessControl("tv", CProcessInfoTv::Create);
}

EINTERLACEMETHOD CProcessInfoTv::GetFallbackDeintMethod()
{
  return EINTERLACEMETHOD::VS_INTERLACEMETHOD_DEINTERLACE_HALF;
}
