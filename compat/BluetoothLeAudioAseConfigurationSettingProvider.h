#pragma once
#include <aidl/android/hardware/bluetooth/audio/CodecInfo.h>
#include <aidl/android/hardware/bluetooth/audio/SessionType.h>
#include <vector>
namespace aidl::android::hardware::bluetooth::audio {
class BluetoothLeAudioAseConfigurationSettingProvider {
 public:
  static std::vector<CodecInfo> GetLeAudioCodecInfo(SessionType) { return {}; }
};
}
