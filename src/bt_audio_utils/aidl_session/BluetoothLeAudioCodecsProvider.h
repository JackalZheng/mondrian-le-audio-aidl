#pragma once
#include <aidl/android/hardware/bluetooth/audio/CodecInfo.h>
#include <aidl/android/hardware/bluetooth/audio/LeAudioCodecCapabilitiesSetting.h>
#include <aidl/android/hardware/bluetooth/audio/SessionType.h>
#include <optional>
#include <unordered_map>
#include <vector>
namespace aidl::android::hardware::bluetooth::audio {
namespace setting { struct LeAudioOffloadSetting {}; }
class BluetoothLeAudioCodecsProvider {
 public:
  static std::optional<setting::LeAudioOffloadSetting> ParseFromLeAudioOffloadSettingFile() { return std::nullopt; }
  static std::vector<LeAudioCodecCapabilitiesSetting> GetLeAudioCodecCapabilities(
      const std::optional<setting::LeAudioOffloadSetting>&) { return {}; }
  static std::unordered_map<SessionType, std::vector<CodecInfo>> GetLeAudioCodecInfo(
      const std::optional<setting::LeAudioOffloadSetting>&) { return {}; }
  static void ClearLeAudioCodecCapabilities() {}
};
}
