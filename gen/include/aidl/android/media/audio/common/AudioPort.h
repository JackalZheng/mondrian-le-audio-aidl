/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: aidl --lang=ndk --structured --stability=vintf --min_sdk_version=31 --version=3 --hash=0c86a38729dd5d560fe3a0eca6aa9d8cf83efb00 -I src/aidl/media_audio_common_v3 -I src/aidl/common_v2 -h gen/include -o gen/src src/aidl/media_audio_common_v3/android/media/audio/common/AudioAttributes.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioChannelLayout.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioConfig.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioConfigBase.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioContentType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDevice.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDeviceAddress.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDeviceDescription.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDeviceType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioDualMonoMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioEncapsulationMetadataType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioEncapsulationMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioEncapsulationType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioFlag.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioFormatDescription.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioFormatType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioGain.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioGainConfig.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioGainMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalAttributesGroup.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalCapCriterion.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalCapCriterionType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalEngineConfig.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalProductStrategy.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalVolumeCurve.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioHalVolumeGroup.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioInputFlags.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioIoFlags.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioLatencyMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioMMapPolicy.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioMMapPolicyInfo.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioMMapPolicyType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioMode.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioOffloadInfo.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioOutputFlags.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPlaybackRate.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPort.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortConfig.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortDeviceExt.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortExt.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortMixExt.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioPortMixExtUseCase.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioProductStrategyType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioProfile.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioSource.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioStandard.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioStreamType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioUsage.aidl src/aidl/media_audio_common_v3/android/media/audio/common/AudioUuid.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Boolean.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Byte.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Double.aidl src/aidl/media_audio_common_v3/android/media/audio/common/ExtraAudioDescriptor.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Float.aidl src/aidl/media_audio_common_v3/android/media/audio/common/HeadTracking.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Int.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Long.aidl src/aidl/media_audio_common_v3/android/media/audio/common/MicrophoneDynamicInfo.aidl src/aidl/media_audio_common_v3/android/media/audio/common/MicrophoneInfo.aidl src/aidl/media_audio_common_v3/android/media/audio/common/PcmType.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Spatialization.aidl src/aidl/media_audio_common_v3/android/media/audio/common/Void.aidl
 */
#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <android/binder_interface_utils.h>
#include <android/binder_parcelable_utils.h>
#include <android/binder_to_string.h>
#include <aidl/android/media/audio/common/AudioGain.h>
#include <aidl/android/media/audio/common/AudioIoFlags.h>
#include <aidl/android/media/audio/common/AudioPortExt.h>
#include <aidl/android/media/audio/common/AudioProfile.h>
#include <aidl/android/media/audio/common/ExtraAudioDescriptor.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::media::audio::common {
class AudioGain;
class AudioProfile;
class ExtraAudioDescriptor;
}  // namespace aidl::android::media::audio::common
namespace aidl {
namespace android {
namespace media {
namespace audio {
namespace common {
class AudioPort {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  int32_t id = 0;
  std::string name;
  std::vector<::aidl::android::media::audio::common::AudioProfile> profiles;
  ::aidl::android::media::audio::common::AudioIoFlags flags;
  std::vector<::aidl::android::media::audio::common::ExtraAudioDescriptor> extraAudioDescriptors;
  std::vector<::aidl::android::media::audio::common::AudioGain> gains;
  ::aidl::android::media::audio::common::AudioPortExt ext;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const AudioPort& _rhs) const {
    return std::tie(id, name, profiles, flags, extraAudioDescriptors, gains, ext) == std::tie(_rhs.id, _rhs.name, _rhs.profiles, _rhs.flags, _rhs.extraAudioDescriptors, _rhs.gains, _rhs.ext);
  }
  inline bool operator<(const AudioPort& _rhs) const {
    return std::tie(id, name, profiles, flags, extraAudioDescriptors, gains, ext) < std::tie(_rhs.id, _rhs.name, _rhs.profiles, _rhs.flags, _rhs.extraAudioDescriptors, _rhs.gains, _rhs.ext);
  }
  inline bool operator!=(const AudioPort& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const AudioPort& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const AudioPort& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const AudioPort& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "AudioPort{";
    _aidl_os << "id: " << ::android::internal::ToString(id);
    _aidl_os << ", name: " << ::android::internal::ToString(name);
    _aidl_os << ", profiles: " << ::android::internal::ToString(profiles);
    _aidl_os << ", flags: " << ::android::internal::ToString(flags);
    _aidl_os << ", extraAudioDescriptors: " << ::android::internal::ToString(extraAudioDescriptors);
    _aidl_os << ", gains: " << ::android::internal::ToString(gains);
    _aidl_os << ", ext: " << ::android::internal::ToString(ext);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace common
}  // namespace audio
}  // namespace media
}  // namespace android
}  // namespace aidl
