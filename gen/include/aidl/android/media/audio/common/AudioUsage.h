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
enum class AudioUsage : int32_t {
  INVALID = -1,
  UNKNOWN = 0,
  MEDIA = 1,
  VOICE_COMMUNICATION = 2,
  VOICE_COMMUNICATION_SIGNALLING = 3,
  ALARM = 4,
  NOTIFICATION = 5,
  NOTIFICATION_TELEPHONY_RINGTONE = 6,
  SYS_RESERVED_NOTIFICATION_COMMUNICATION_REQUEST = 7,
  SYS_RESERVED_NOTIFICATION_COMMUNICATION_INSTANT = 8,
  SYS_RESERVED_NOTIFICATION_COMMUNICATION_DELAYED = 9,
  NOTIFICATION_EVENT = 10,
  ASSISTANCE_ACCESSIBILITY = 11,
  ASSISTANCE_NAVIGATION_GUIDANCE = 12,
  ASSISTANCE_SONIFICATION = 13,
  GAME = 14,
  VIRTUAL_SOURCE = 15,
  ASSISTANT = 16,
  CALL_ASSISTANT = 17,
  EMERGENCY = 1000,
  SAFETY = 1001,
  VEHICLE_STATUS = 1002,
  ANNOUNCEMENT = 1003,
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
[[nodiscard]] static inline std::string toString(AudioUsage val) {
  switch(val) {
  case AudioUsage::INVALID:
    return "INVALID";
  case AudioUsage::UNKNOWN:
    return "UNKNOWN";
  case AudioUsage::MEDIA:
    return "MEDIA";
  case AudioUsage::VOICE_COMMUNICATION:
    return "VOICE_COMMUNICATION";
  case AudioUsage::VOICE_COMMUNICATION_SIGNALLING:
    return "VOICE_COMMUNICATION_SIGNALLING";
  case AudioUsage::ALARM:
    return "ALARM";
  case AudioUsage::NOTIFICATION:
    return "NOTIFICATION";
  case AudioUsage::NOTIFICATION_TELEPHONY_RINGTONE:
    return "NOTIFICATION_TELEPHONY_RINGTONE";
  case AudioUsage::SYS_RESERVED_NOTIFICATION_COMMUNICATION_REQUEST:
    return "SYS_RESERVED_NOTIFICATION_COMMUNICATION_REQUEST";
  case AudioUsage::SYS_RESERVED_NOTIFICATION_COMMUNICATION_INSTANT:
    return "SYS_RESERVED_NOTIFICATION_COMMUNICATION_INSTANT";
  case AudioUsage::SYS_RESERVED_NOTIFICATION_COMMUNICATION_DELAYED:
    return "SYS_RESERVED_NOTIFICATION_COMMUNICATION_DELAYED";
  case AudioUsage::NOTIFICATION_EVENT:
    return "NOTIFICATION_EVENT";
  case AudioUsage::ASSISTANCE_ACCESSIBILITY:
    return "ASSISTANCE_ACCESSIBILITY";
  case AudioUsage::ASSISTANCE_NAVIGATION_GUIDANCE:
    return "ASSISTANCE_NAVIGATION_GUIDANCE";
  case AudioUsage::ASSISTANCE_SONIFICATION:
    return "ASSISTANCE_SONIFICATION";
  case AudioUsage::GAME:
    return "GAME";
  case AudioUsage::VIRTUAL_SOURCE:
    return "VIRTUAL_SOURCE";
  case AudioUsage::ASSISTANT:
    return "ASSISTANT";
  case AudioUsage::CALL_ASSISTANT:
    return "CALL_ASSISTANT";
  case AudioUsage::EMERGENCY:
    return "EMERGENCY";
  case AudioUsage::SAFETY:
    return "SAFETY";
  case AudioUsage::VEHICLE_STATUS:
    return "VEHICLE_STATUS";
  case AudioUsage::ANNOUNCEMENT:
    return "ANNOUNCEMENT";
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
constexpr inline std::array<aidl::android::media::audio::common::AudioUsage, 23> enum_values<aidl::android::media::audio::common::AudioUsage> = {
  aidl::android::media::audio::common::AudioUsage::INVALID,
  aidl::android::media::audio::common::AudioUsage::UNKNOWN,
  aidl::android::media::audio::common::AudioUsage::MEDIA,
  aidl::android::media::audio::common::AudioUsage::VOICE_COMMUNICATION,
  aidl::android::media::audio::common::AudioUsage::VOICE_COMMUNICATION_SIGNALLING,
  aidl::android::media::audio::common::AudioUsage::ALARM,
  aidl::android::media::audio::common::AudioUsage::NOTIFICATION,
  aidl::android::media::audio::common::AudioUsage::NOTIFICATION_TELEPHONY_RINGTONE,
  aidl::android::media::audio::common::AudioUsage::SYS_RESERVED_NOTIFICATION_COMMUNICATION_REQUEST,
  aidl::android::media::audio::common::AudioUsage::SYS_RESERVED_NOTIFICATION_COMMUNICATION_INSTANT,
  aidl::android::media::audio::common::AudioUsage::SYS_RESERVED_NOTIFICATION_COMMUNICATION_DELAYED,
  aidl::android::media::audio::common::AudioUsage::NOTIFICATION_EVENT,
  aidl::android::media::audio::common::AudioUsage::ASSISTANCE_ACCESSIBILITY,
  aidl::android::media::audio::common::AudioUsage::ASSISTANCE_NAVIGATION_GUIDANCE,
  aidl::android::media::audio::common::AudioUsage::ASSISTANCE_SONIFICATION,
  aidl::android::media::audio::common::AudioUsage::GAME,
  aidl::android::media::audio::common::AudioUsage::VIRTUAL_SOURCE,
  aidl::android::media::audio::common::AudioUsage::ASSISTANT,
  aidl::android::media::audio::common::AudioUsage::CALL_ASSISTANT,
  aidl::android::media::audio::common::AudioUsage::EMERGENCY,
  aidl::android::media::audio::common::AudioUsage::SAFETY,
  aidl::android::media::audio::common::AudioUsage::VEHICLE_STATUS,
  aidl::android::media::audio::common::AudioUsage::ANNOUNCEMENT,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
