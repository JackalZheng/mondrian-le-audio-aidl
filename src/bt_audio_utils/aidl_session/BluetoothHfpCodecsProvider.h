#pragma once
#include <aidl/android/hardware/bluetooth/audio/CodecInfo.h>
#include <optional>
#include <vector>
namespace aidl::android::hardware::bluetooth::audio {
namespace hfp::setting { struct HfpOffloadSetting {}; }
class BluetoothHfpCodecsProvider {
 public:
  static std::optional<hfp::setting::HfpOffloadSetting> ParseFromHfpOffloadSettingFile() { return std::nullopt; }
  static std::vector<CodecInfo> GetHfpAudioCodecInfo(const std::optional<hfp::setting::HfpOffloadSetting>&) { return {}; }
};
}
