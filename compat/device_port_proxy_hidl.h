#pragma once
#include <hardware/audio.h>
#include "device_port_proxy.h"

namespace android {
namespace bluetooth {
namespace audio {
namespace hidl {

class BluetoothAudioPortHidl : public BluetoothAudioPort {
 public:
  BluetoothAudioPortHidl() = default;
  virtual ~BluetoothAudioPortHidl() = default;
  bool SetUp(audio_devices_t) override { return false; }
  void TearDown() override {}
  void ForcePcmStereoToMono(bool) override {}
  bool Start() override { return false; }
  bool Suspend() override { return false; }
  void Stop() override {}
  bool GetPresentationPosition(uint64_t*, uint64_t*, timespec*) const override { return false; }
  void UpdateTracksMetadata(const source_metadata*) const {}
  void UpdateSourceMetadata(const source_metadata*) const override {}
  void UpdateSinkMetadata(const sink_metadata*) const override {}
  BluetoothStreamState GetState() const override { return BluetoothStreamState::DISABLED; }
  void SetState(BluetoothStreamState) override {}
  bool IsA2dp() const override { return false; }
  bool GetPreferredDataIntervalUs(size_t*) const override { return false; }
  bool LoadAudioConfig(audio_config_t*) const override { return false; }
  bool in_use() const override { return false; }
};

class BluetoothAudioPortHidlOut : public BluetoothAudioPortHidl {
 public:
  ~BluetoothAudioPortHidlOut() override = default;
  size_t WriteData(const void*, size_t) const { return 0; }
};

class BluetoothAudioPortHidlIn : public BluetoothAudioPortHidl {
 public:
  ~BluetoothAudioPortHidlIn() override = default;
  size_t ReadData(void*, size_t) const { return 0; }
};

} // namespace hidl
} // namespace audio
} // namespace bluetooth
} // namespace android
