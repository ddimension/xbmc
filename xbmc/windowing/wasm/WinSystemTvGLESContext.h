/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "rendering/gles/RenderSystemGLES.h"
#include "windowing/WinSystem.h"

#include <memory>
#include <string>

class CWinSystemTvGLESContext : public CWinSystemBase, public CRenderSystemGLES
{
public:
  CWinSystemTvGLESContext();
  ~CWinSystemTvGLESContext() override = default;

  static void Register();
  static std::unique_ptr<CWinSystemBase> CreateWinSystem();

  CRenderSystemBase* GetRenderSystem() override { return this; }
  bool InitWindowSystem() override;
  bool CreateNewWindow(const std::string& name, bool fullScreen, RESOLUTION_INFO& res) override;
  bool ResizeWindow(int newWidth, int newHeight, int newLeft, int newTop) override;
  bool SetFullScreen(bool fullScreen, RESOLUTION_INFO& res, bool blankOtherDisplays) override;
  void UpdateResolutions() override;
  bool MessagePump() override;
  bool HasCursor() override { return false; }
  void Register(IDispResource* resource) override {}
  void Unregister(IDispResource* resource) override {}

protected:
  void SetVSyncImpl(bool enable) override {}
  void PresentRenderImpl(bool rendered) override;

private:
  int m_displayWidth{0};
  int m_displayHeight{0};
};
