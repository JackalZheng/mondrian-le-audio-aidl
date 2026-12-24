/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: aidl --lang=ndk --structured --stability=vintf --min_sdk_version=31 --version=3 --hash=0c86a38729dd5d560fe3a0eca6aa9d8cf83efb00 -I src/aidl/media_audio_common_v3 -I src/aidl/common_v2 -h gen/include -o gen/src src/aidl/media_audio_common_v3/android/media/audio/common/AudioAttributes.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioChannelLayout.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioConfig.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioConfigBase.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioContentType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDevice.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDeviceAddress.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDeviceDescription.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDeviceType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDualMonoMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioEncapsulationMetadataType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioEncapsulationMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioEncapsulationType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioFlag.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioFormatDescription.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioFormatType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioGain.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioGainConfig.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioGainMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalAttributesGroup.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalCapCriterion.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalCapCriterionType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalEngineConfig.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalProductStrategy.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalVolumeCurve.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalVolumeGroup.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioInputFlags.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioIoFlags.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioLatencyMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioMMapPolicy.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioMMapPolicyInfo.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioMMapPolicyType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioOffloadInfo.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioOutputFlags.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPlaybackRate.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPort.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortConfig.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortDeviceExt.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortExt.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortMixExt.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortMixExtUseCase.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioProductStrategyType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioProfile.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioSource.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioStandard.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioStreamType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioUsage.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioUuid.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Boolean.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Byte.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Double.aidl src/aidl/media_audio_common_v3/android/media/audio/common/ExtraAudioDescriptor.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Float.aidl src/aidl/media_audio_common_v3/android/media/audio/common/HeadTracking.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Int.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Long.aidl src/aidl/media_audio_common_v3/android/media/audio/common/MicrophoneDynamicInfo.aidl src/aidl/media_audio_common_v3/android/media/audio/common/MicrophoneInfo.aidl src/aidl/media_audio_common_v3/android/media/audio/common/PcmType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Spatialization.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Void.aidl
 */
#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <android/binder_enums.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl {
namespace android {
namespace media {
namespace audio {
namespace common {
enum class AudioDeviceType : int32_t {
  NONE = 0,
  IN_DEFAULT = 1,
  IN_ACCESSORY = 2,
  IN_AFE_PROXY = 3,
  IN_DEVICE = 4,
  IN_ECHO_REFERENCE = 5,
  IN_FM_TUNER = 6,
  IN_HEADSET = 7,
  IN_LOOPBACK = 8,
  IN_MICROPHONE = 9,
  IN_MICROPHONE_BACK = 10,
  IN_SUBMIX = 11,
  IN_TELEPHONY_RX = 12,
  IN_TV_TUNER = 13,
  IN_DOCK = 14,
  IN_BUS = 4,
  OUT_DEFAULT = 129,
  OUT_ACCESSORY = 130,
  OUT_AFE_PROXY = 131,
  OUT_CARKIT = 132,
  OUT_DEVICE = 133,
  OUT_ECHO_CANCELLER = 134,
  OUT_FM = 135,
  OUT_HEADPHONE = 136,
  OUT_HEADSET = 137,
  OUT_HEARING_AID = 138,
  OUT_LINE_AUX = 139,
  OUT_SPEAKER = 140,
  OUT_SPEAKER_EARPIECE = 141,
  OUT_SPEAKER_SAFE = 142,
  OUT_SUBMIX = 143,
  OUT_TELEPHONY_TX = 144,
  OUT_DOCK = 145,
  OUT_BROADCAST = 146,
  OUT_BUS = 133,
};

}  // namespace common
}  // namespace audio
}  // namespace media
}  // namespace android
}  // namespace aidl
namespace aidl {
namespace android {
namespace media {
namespace audio {
namespace common {
[[nodiscard]] static inline std::string toString(AudioDeviceType val) {
  switch(val) {
  case AudioDeviceType::NONE:
    return "NONE";
  case AudioDeviceType::IN_DEFAULT:
    return "IN_DEFAULT";
  case AudioDeviceType::IN_ACCESSORY:
    return "IN_ACCESSORY";
  case AudioDeviceType::IN_AFE_PROXY:
    return "IN_AFE_PROXY";
  case AudioDeviceType::IN_DEVICE:
    return "IN_DEVICE";
  case AudioDeviceType::IN_ECHO_REFERENCE:
    return "IN_ECHO_REFERENCE";
  case AudioDeviceType::IN_FM_TUNER:
    return "IN_FM_TUNER";
  case AudioDeviceType::IN_HEADSET:
    return "IN_HEADSET";
  case AudioDeviceType::IN_LOOPBACK:
    return "IN_LOOPBACK";
  case AudioDeviceType::IN_MICROPHONE:
    return "IN_MICROPHONE";
  case AudioDeviceType::IN_MICROPHONE_BACK:
    return "IN_MICROPHONE_BACK";
  case AudioDeviceType::IN_SUBMIX:
    return "IN_SUBMIX";
  case AudioDeviceType::IN_TELEPHONY_RX:
    return "IN_TELEPHONY_RX";
  case AudioDeviceType::IN_TV_TUNER:
    return "IN_TV_TUNER";
  case AudioDeviceType::IN_DOCK:
    return "IN_DOCK";
  case AudioDeviceType::OUT_DEFAULT:
    return "OUT_DEFAULT";
  case AudioDeviceType::OUT_ACCESSORY:
    return "OUT_ACCESSORY";
  case AudioDeviceType::OUT_AFE_PROXY:
    return "OUT_AFE_PROXY";
  case AudioDeviceType::OUT_CARKIT:
    return "OUT_CARKIT";
  case AudioDeviceType::OUT_DEVICE:
    return "OUT_DEVICE";
  case AudioDeviceType::OUT_ECHO_CANCELLER:
    return "OUT_ECHO_CANCELLER";
  case AudioDeviceType::OUT_FM:
    return "OUT_FM";
  case AudioDeviceType::OUT_HEADPHONE:
    return "OUT_HEADPHONE";
  case AudioDeviceType::OUT_HEADSET:
    return "OUT_HEADSET";
  case AudioDeviceType::OUT_HEARING_AID:
    return "OUT_HEARING_AID";
  case AudioDeviceType::OUT_LINE_AUX:
    return "OUT_LINE_AUX";
  case AudioDeviceType::OUT_SPEAKER:
    return "OUT_SPEAKER";
  case AudioDeviceType::OUT_SPEAKER_EARPIECE:
    return "OUT_SPEAKER_EARPIECE";
  case AudioDeviceType::OUT_SPEAKER_SAFE:
    return "OUT_SPEAKER_SAFE";
  case AudioDeviceType::OUT_SUBMIX:
    return "OUT_SUBMIX";
  case AudioDeviceType::OUT_TELEPHONY_TX:
    return "OUT_TELEPHONY_TX";
  case AudioDeviceType::OUT_DOCK:
    return "OUT_DOCK";
  case AudioDeviceType::OUT_BROADCAST:
    return "OUT_BROADCAST";
  default:
    return std::to_string(static_cast<int32_t>(val));
  }
}
}  // namespace common
}  // namespace audio
}  // namespace media
}  // namespace android
}  // namespace aidl
namespace ndk {
namespace internal {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc++17-extensions"
template <>
constexpr inline std::array<aidl::android::media::audio::common::AudioDeviceType, 35> enum_values<aidl::android::media::audio::common::AudioDeviceType> = {
  aidl::android::media::audio::common::AudioDeviceType::NONE,
  aidl::android::media::audio::common::AudioDeviceType::IN_DEFAULT,
  aidl::android::media::audio::common::AudioDeviceType::IN_ACCESSORY,
  aidl::android::media::audio::common::AudioDeviceType::IN_AFE_PROXY,
  aidl::android::media::audio::common::AudioDeviceType::IN_DEVICE,
  aidl::android::media::audio::common::AudioDeviceType::IN_ECHO_REFERENCE,
  aidl::android::media::audio::common::AudioDeviceType::IN_FM_TUNER,
  aidl::android::media::audio::common::AudioDeviceType::IN_HEADSET,
  aidl::android::media::audio::common::AudioDeviceType::IN_LOOPBACK,
  aidl::android::media::audio::common::AudioDeviceType::IN_MICROPHONE,
  aidl::android::media::audio::common::AudioDeviceType::IN_MICROPHONE_BACK,
  aidl::android::media::audio::common::AudioDeviceType::IN_SUBMIX,
  aidl::android::media::audio::common::AudioDeviceType::IN_TELEPHONY_RX,
  aidl::android::media::audio::common::AudioDeviceType::IN_TV_TUNER,
  aidl::android::media::audio::common::AudioDeviceType::IN_DOCK,
  aidl::android::media::audio::common::AudioDeviceType::IN_BUS,
  aidl::android::media::audio::common::AudioDeviceType::OUT_DEFAULT,
  aidl::android::media::audio::common::AudioDeviceType::OUT_ACCESSORY,
  aidl::android::media::audio::common::AudioDeviceType::OUT_AFE_PROXY,
  aidl::android::media::audio::common::AudioDeviceType::OUT_CARKIT,
  aidl::android::media::audio::common::AudioDeviceType::OUT_DEVICE,
  aidl::android::media::audio::common::AudioDeviceType::OUT_ECHO_CANCELLER,
  aidl::android::media::audio::common::AudioDeviceType::OUT_FM,
  aidl::android::media::audio::common::AudioDeviceType::OUT_HEADPHONE,
  aidl::android::media::audio::common::AudioDeviceType::OUT_HEADSET,
  aidl::android::media::audio::common::AudioDeviceType::OUT_HEARING_AID,
  aidl::android::media::audio::common::AudioDeviceType::OUT_LINE_AUX,
  aidl::android::media::audio::common::AudioDeviceType::OUT_SPEAKER,
  aidl::android::media::audio::common::AudioDeviceType::OUT_SPEAKER_EARPIECE,
  aidl::android::media::audio::common::AudioDeviceType::OUT_SPEAKER_SAFE,
  aidl::android::media::audio::common::AudioDeviceType::OUT_SUBMIX,
  aidl::android::media::audio::common::AudioDeviceType::OUT_TELEPHONY_TX,
  aidl::android::media::audio::common::AudioDeviceType::OUT_DOCK,
  aidl::android::media::audio::common::AudioDeviceType::OUT_BROADCAST,
  aidl::android::media::audio::common::AudioDeviceType::OUT_BUS,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
