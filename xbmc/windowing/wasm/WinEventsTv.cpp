/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "WinEventsTv.h"

#include "ServiceBroker.h"
#include "application/AppInboundProtocol.h"

#include "platform/wasm/TvHost.h"

bool CWinEventsTv::MessagePump()
{
  const auto port = CServiceBroker::GetAppPort();
  if (!port)
    return false;

  bool handled = false;
  int type = 0;
  int sym = 0;
  int unicode = 0;
  while (tv_next_event(&type, &sym, &unicode))
  {
    XBMC_Event event = {};
    if (type == 3)
    {
      event.type = XBMC_QUIT;
    }
    else
    {
      event.type = type == 1 ? XBMC_KEYDOWN : XBMC_KEYUP;
      event.key.keysym.sym = static_cast<XBMCKey>(sym);
      event.key.keysym.unicode = static_cast<uint16_t>(unicode);
    }
    port->OnEvent(event);
    handled = true;
  }
  return handled;
}
