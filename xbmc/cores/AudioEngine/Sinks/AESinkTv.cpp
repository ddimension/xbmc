/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "AESinkTv.h"

#include "cores/AudioEngine/AESinkFactory.h"
#include "utils/log.h"

#include "platform/wasm/TvHost.h"

#include <chrono>
#include <thread>

namespace
{
// The host keeps this many periods queued before AddPackets blocks.
constexpr int HOST_PERIODS = 4;
} // namespace

void CAESinkTv::Register()
{
  AE::AESinkRegEntry entry;
  entry.sinkName = "TV";
  entry.createFunc = CAESinkTv::Create;
  entry.enumerateFunc = CAESinkTv::EnumerateDevicesEx;
  AE::CAESinkFactory::RegisterSink(entry);
}

std::unique_ptr<IAESink> CAESinkTv::Create(std::string& device, AEAudioFormat& desiredFormat)
{
  auto sink = std::make_unique<CAESinkTv>();
  if (sink->Initialize(desiredFormat, device))
    return sink;
  return {};
}

void CAESinkTv::EnumerateDevicesEx(AEDeviceInfoList& list, bool force)
{
  CAEDeviceInfo info;
  info.m_deviceName = "default";
  info.m_displayName = "TV";
  info.m_deviceType = AE_DEVTYPE_PCM;
  info.m_channels = AE_CH_LAYOUT_2_0;
  info.m_sampleRates = {44100, 48000};
  info.m_dataFormats = {AE_FMT_S16NE};
  info.m_wantsIECPassthrough = false;
  list.push_back(info);
}

bool CAESinkTv::Initialize(AEAudioFormat& format, std::string& device)
{
  // The Pepper audio API offers these two rates only.
  format.m_sampleRate = format.m_sampleRate == 44100 ? 44100 : 48000;
  format.m_dataFormat = AE_FMT_S16NE;
  format.m_channelLayout = AE_CH_LAYOUT_2_0;
  format.m_frameSize = 2 * sizeof(int16_t);

  const int period = tv_audio_open(static_cast<int>(format.m_sampleRate));
  if (period <= 0)
  {
    CLog::LogF(LOGERROR, "the host cannot open the audio output");
    return false;
  }
  format.m_frames = period;
  m_format = format;
  m_open = true;
  return true;
}

void CAESinkTv::Deinitialize()
{
  if (m_open)
    tv_audio_close();
  m_open = false;
}

double CAESinkTv::GetCacheTotal()
{
  return static_cast<double>(HOST_PERIODS * m_format.m_frames) / m_format.m_sampleRate;
}

unsigned int CAESinkTv::AddPackets(uint8_t** data, unsigned int frames, unsigned int offset)
{
  const auto* samples = reinterpret_cast<const int16_t*>(data[0]) + offset * 2;
  const int written = tv_audio_write(samples, static_cast<int>(frames));
  return written > 0 ? static_cast<unsigned int>(written) : 0;
}

void CAESinkTv::GetDelay(AEDelayStatus& status)
{
  status.SetDelay(static_cast<double>(tv_audio_queued()) / m_format.m_sampleRate);
}

void CAESinkTv::Drain()
{
  std::this_thread::sleep_for(
      std::chrono::duration<double>(static_cast<double>(tv_audio_queued()) / m_format.m_sampleRate));
}
