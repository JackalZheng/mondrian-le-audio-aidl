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
enum class AudioOutputFlags : int32_t {
  DIRECT = 0,
  PRIMARY = 1,
  FAST = 2,
  DEEP_BUFFER = 3,
  COMPRESS_OFFLOAD = 4,
  NON_BLOCKING = 5,
  HW_AV_SYNC = 6,
  TTS = 7,
  RAW = 8,
  SYNC = 9,
  IEC958_NONAUDIO = 10,
  DIRECT_PCM = 11,
  MMAP_NOIRQ = 12,
  VOIP_RX = 13,
  INCALL_MUSIC = 14,
  GAPLESS_OFFLOAD = 15,
  SPATIALIZER = 16,
  ULTRASOUND = 17,
  BIT_PERFECT = 18,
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
[[nodiscard]] static inline std::string toString(AudioOutputFlags val) {
  switch(val) {
  case AudioOutputFlags::DIRECT:
    return "DIRECT";
  case AudioOutputFlags::PRIMARY:
    return "PRIMARY";
  case AudioOutputFlags::FAST:
    return "FAST";
  case AudioOutputFlags::DEEP_BUFFER:
    return "DEEP_BUFFER";
  case AudioOutputFlags::COMPRESS_OFFLOAD:
    return "COMPRESS_OFFLOAD";
  case AudioOutputFlags::NON_BLOCKING:
    return "NON_BLOCKING";
  case AudioOutputFlags::HW_AV_SYNC:
    return "HW_AV_SYNC";
  case AudioOutputFlags::TTS:
    return "TTS";
  case AudioOutputFlags::RAW:
    return "RAW";
  case AudioOutputFlags::SYNC:
    return "SYNC";
  case AudioOutputFlags::IEC958_NONAUDIO:
    return "IEC958_NONAUDIO";
  case AudioOutputFlags::DIRECT_PCM:
    return "DIRECT_PCM";
  case AudioOutputFlags::MMAP_NOIRQ:
    return "MMAP_NOIRQ";
  case AudioOutputFlags::VOIP_RX:
    return "VOIP_RX";
  case AudioOutputFlags::INCALL_MUSIC:
    return "INCALL_MUSIC";
  case AudioOutputFlags::GAPLESS_OFFLOAD:
    return "GAPLESS_OFFLOAD";
  case AudioOutputFlags::SPATIALIZER:
    return "SPATIALIZER";
  case AudioOutputFlags::ULTRASOUND:
    return "ULTRASOUND";
  case AudioOutputFlags::BIT_PERFECT:
    return "BIT_PERFECT";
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
constexpr inline std::array<aidl::android::media::audio::common::AudioOutputFlags, 19> enum_values<aidl::android::media::audio::common::AudioOutputFlags> = {
  aidl::android::media::audio::common::AudioOutputFlags::DIRECT,
  aidl::android::media::audio::common::AudioOutputFlags::PRIMARY,
  aidl::android::media::audio::common::AudioOutputFlags::FAST,
  aidl::android::media::audio::common::AudioOutputFlags::DEEP_BUFFER,
  aidl::android::media::audio::common::AudioOutputFlags::COMPRESS_OFFLOAD,
  aidl::android::media::audio::common::AudioOutputFlags::NON_BLOCKING,
  aidl::android::media::audio::common::AudioOutputFlags::HW_AV_SYNC,
  aidl::android::media::audio::common::AudioOutputFlags::TTS,
  aidl::android::media::audio::common::AudioOutputFlags::RAW,
  aidl::android::media::audio::common::AudioOutputFlags::SYNC,
  aidl::android::media::audio::common::AudioOutputFlags::IEC958_NONAUDIO,
  aidl::android::media::audio::common::AudioOutputFlags::DIRECT_PCM,
  aidl::android::media::audio::common::AudioOutputFlags::MMAP_NOIRQ,
  aidl::android::media::audio::common::AudioOutputFlags::VOIP_RX,
  aidl::android::media::audio::common::AudioOutputFlags::INCALL_MUSIC,
  aidl::android::media::audio::common::AudioOutputFlags::GAPLESS_OFFLOAD,
  aidl::android::media::audio::common::AudioOutputFlags::SPATIALIZER,
  aidl::android::media::audio::common::AudioOutputFlags::ULTRASOUND,
  aidl::android::media::audio::common::AudioOutputFlags::BIT_PERFECT,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
