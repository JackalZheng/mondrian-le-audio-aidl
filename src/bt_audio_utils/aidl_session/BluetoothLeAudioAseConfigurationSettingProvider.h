#pragma once
#include <aidl/android/hardware/bluetooth/audio/IBluetoothAudioProvider.h>
#include <vector>
namespace aidl::android::hardware::bluetooth::audio {
using LeAudioAseConfigurationSetting = IBluetoothAudioProvider::LeAudioAseConfigurationSetting;
class AudioSetConfigurationProviderJson {
 public:
  static std::vector<LeAudioAseConfigurationSetting>
  GetLeAudioAseConfigurationSettings() { return {}; }
};
}
