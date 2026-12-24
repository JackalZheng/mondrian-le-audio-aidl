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
#include <android/binder_interface_utils.h>
#include <android/binder_parcelable_utils.h>
#include <android/binder_to_string.h>
#include <aidl/android/media/audio/common/AudioPlaybackRate.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl {
namespace android {
namespace media {
namespace audio {
namespace common {
class AudioPlaybackRate {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  enum class TimestretchMode : int32_t {
    DEFAULT = 0,
    VOICE = 1,
  };

  enum class TimestretchFallbackMode : int32_t {
    SYS_RESERVED_CUT_REPEAT = -1,
    SYS_RESERVED_DEFAULT = 0,
    MUTE = 1,
    FAIL = 2,
  };

  float speed = 0.000000f;
  float pitch = 0.000000f;
  ::aidl::android::media::audio::common::AudioPlaybackRate::TimestretchMode timestretchMode = ::aidl::android::media::audio::common::AudioPlaybackRate::TimestretchMode::DEFAULT;
  ::aidl::android::media::audio::common::AudioPlaybackRate::TimestretchFallbackMode fallbackMode = ::aidl::android::media::audio::common::AudioPlaybackRate::TimestretchFallbackMode::SYS_RESERVED_DEFAULT;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const AudioPlaybackRate& _rhs) const {
    return std::tie(speed, pitch, timestretchMode, fallbackMode) == std::tie(_rhs.speed, _rhs.pitch, _rhs.timestretchMode, _rhs.fallbackMode);
  }
  inline bool operator<(const AudioPlaybackRate& _rhs) const {
    return std::tie(speed, pitch, timestretchMode, fallbackMode) < std::tie(_rhs.speed, _rhs.pitch, _rhs.timestretchMode, _rhs.fallbackMode);
  }
  inline bool operator!=(const AudioPlaybackRate& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const AudioPlaybackRate& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const AudioPlaybackRate& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const AudioPlaybackRate& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "AudioPlaybackRate{";
    _aidl_os << "speed: " << ::android::internal::ToString(speed);
    _aidl_os << ", pitch: " << ::android::internal::ToString(pitch);
    _aidl_os << ", timestretchMode: " << ::android::internal::ToString(timestretchMode);
    _aidl_os << ", fallbackMode: " << ::android::internal::ToString(fallbackMode);
    _aidl_os << "}";
    return _aidl_os.str();
  }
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
[[nodiscard]] static inline std::string toString(AudioPlaybackRate::TimestretchMode val) {
  switch(val) {
  case AudioPlaybackRate::TimestretchMode::DEFAULT:
    return "DEFAULT";
  case AudioPlaybackRate::TimestretchMode::VOICE:
    return "VOICE";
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
constexpr inline std::array<aidl::android::media::audio::common::AudioPlaybackRate::TimestretchMode, 2> enum_values<aidl::android::media::audio::common::AudioPlaybackRate::TimestretchMode> = {
  aidl::android::media::audio::common::AudioPlaybackRate::TimestretchMode::DEFAULT,
  aidl::android::media::audio::common::AudioPlaybackRate::TimestretchMode::VOICE,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
namespace aidl {
namespace android {
namespace media {
namespace audio {
namespace common {
[[nodiscard]] static inline std::string toString(AudioPlaybackRate::TimestretchFallbackMode val) {
  switch(val) {
  case AudioPlaybackRate::TimestretchFallbackMode::SYS_RESERVED_CUT_REPEAT:
    return "SYS_RESERVED_CUT_REPEAT";
  case AudioPlaybackRate::TimestretchFallbackMode::SYS_RESERVED_DEFAULT:
    return "SYS_RESERVED_DEFAULT";
  case AudioPlaybackRate::TimestretchFallbackMode::MUTE:
    return "MUTE";
  case AudioPlaybackRate::TimestretchFallbackMode::FAIL:
    return "FAIL";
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
constexpr inline std::array<aidl::android::media::audio::common::AudioPlaybackRate::TimestretchFallbackMode, 4> enum_values<aidl::android::media::audio::common::AudioPlaybackRate::TimestretchFallbackMode> = {
  aidl::android::media::audio::common::AudioPlaybackRate::TimestretchFallbackMode::SYS_RESERVED_CUT_REPEAT,
  aidl::android::media::audio::common::AudioPlaybackRate::TimestretchFallbackMode::SYS_RESERVED_DEFAULT,
  aidl::android::media::audio::common::AudioPlaybackRate::TimestretchFallbackMode::MUTE,
  aidl::android::media::audio::common::AudioPlaybackRate::TimestretchFallbackMode::FAIL,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
