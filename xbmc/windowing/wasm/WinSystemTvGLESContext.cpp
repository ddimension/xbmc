/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "WinSystemTvGLESContext.h"

#include "WinEventsTv.h"
#include "cores/VideoPlayer/Process/wasm/ProcessInfoTv.h"
#include "cores/VideoPlayer/VideoRenderers/HwDecRender/RendererWasmMedia.h"
#include "cores/VideoPlayer/VideoRenderers/LinuxRendererGLES.h"
#include "cores/VideoPlayer/VideoRenderers/RenderFactory.h"
#include "rendering/gles/ScreenshotSurfaceGLES.h"
#include "settings/DisplaySettings.h"
#include "utils/log.h"
#include "windowing/GraphicContext.h"
#include "windowing/WindowSystemFactory.h"

#include "platform/wasm/TvHost.h"

#include <chrono>
#include <thread>

using namespace std::chrono_literals;

namespace
{
constexpr float REFRESH_RATE = 50.0f;
} // namespace

void CWinSystemTvGLESContext::Register()
{
  KODI::WINDOWING::CWindowSystemFactory::RegisterWindowSystem(CreateWinSystem);
}

std::unique_ptr<CWinSystemBase> CWinSystemTvGLESContext::CreateWinSystem()
{
  return std::make_unique<CWinSystemTvGLESContext>();
}

CWinSystemTvGLESContext::CWinSystemTvGLESContext()
{
  m_winEvents = std::make_unique<CWinEventsTv>();
}

bool CWinSystemTvGLESContext::InitWindowSystem()
{
  if (!tv_gl_init(&m_displayWidth, &m_displayHeight))
  {
    CLog::Log(LOGERROR, "TV: the host provides no GLES context");
    return false;
  }

  VIDEOPLAYER::CRendererFactory::ClearRenderer();
  CProcessInfoTv::Register();
  CLinuxRendererGLES::Register();
  CRendererWasmMedia::Register();
  CScreenshotSurfaceGLES::Register();

  CLog::Log(LOGINFO, "TV: GLES context {}x{}", m_displayWidth, m_displayHeight);
  return CWinSystemBase::InitWindowSystem();
}

void CWinSystemTvGLESContext::UpdateResolutions()
{
  CWinSystemBase::UpdateResolutions();
  UpdateDesktopResolution(CDisplaySettings::GetInstance().GetResolutionInfo(RES_DESKTOP), "TV",
                          m_displayWidth, m_displayHeight, REFRESH_RATE, 0);
}

bool CWinSystemTvGLESContext::CreateNewWindow(const std::string& name,
                                              bool fullScreen,
                                              RESOLUTION_INFO& res)
{
  m_nWidth = m_displayWidth;
  m_nHeight = m_displayHeight;
  m_bFullScreen = true;
  m_fRefreshRate = REFRESH_RATE;
  m_bWindowCreated = true;
  return true;
}

bool CWinSystemTvGLESContext::ResizeWindow(int newWidth, int newHeight, int newLeft, int newTop)
{
  CRenderSystemGLES::ResetRenderSystem(m_displayWidth, m_displayHeight);
  return true;
}

bool CWinSystemTvGLESContext::SetFullScreen(bool fullScreen,
                                            RESOLUTION_INFO& res,
                                            bool blankOtherDisplays)
{
  CreateNewWindow("", fullScreen, res);
  CRenderSystemGLES::ResetRenderSystem(m_displayWidth, m_displayHeight);
  return true;
}

bool CWinSystemTvGLESContext::MessagePump()
{
  return m_winEvents->MessagePump();
}

void CWinSystemTvGLESContext::PresentRenderImpl(bool rendered)
{
  if (rendered)
    tv_gl_swap();
  else
    std::this_thread::sleep_for(16ms);
}
