/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: aidl --lang=ndk --structured --stability=vintf --min_sdk_version=31 --version=4 --hash=ac25616dda1c45dc2915d3f5ac82687a1a6f6e46 -I src/aidl/bt_audio_v4 -I src/aidl/audio_common_v3 -I src/aidl/media_audio_common_v3 -I src/aidl/common_v2 -I src/aidl/fmq_v1 -h gen/include -o gen/src src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpConfigurationHint.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpRemoteCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpStatus.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpStreamConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacObjectType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveInputMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveLeCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveLeConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveTimeToPlay.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxSinkBuffering.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioContext.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioLocation.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/BluetoothAudioStatus.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/BroadcastCapability.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/ChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecId.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecInfo.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecParameters.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecSpecificCapabilitiesLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecSpecificConfigurationLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/ConfigurationFlags.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/HfpConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioPort.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioProvider.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioProviderFactory.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LatencyMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Lc3Capabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Lc3Configuration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacQualityIndex.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioAseConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioBisConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioBroadcastConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioCodecCapabilitiesSetting.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioCodecConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/MetadataLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/OpusCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/OpusConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PcmCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PcmConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Phy.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PresentationPosition.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcAllocMethod.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SessionType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/UnicastCapability.aidl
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
#include <aidl/android/hardware/bluetooth/audio/AptxAdaptiveChannelMode.h>
#include <aidl/android/hardware/bluetooth/audio/AptxAdaptiveInputMode.h>
#include <aidl/android/hardware/bluetooth/audio/AptxAdaptiveTimeToPlay.h>
#include <aidl/android/hardware/bluetooth/audio/AptxMode.h>
#include <aidl/android/hardware/bluetooth/audio/AptxSinkBuffering.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::bluetooth::audio {
class AptxAdaptiveTimeToPlay;
class AptxSinkBuffering;
}  // namespace aidl::android::hardware::bluetooth::audio
namespace aidl {
namespace android {
namespace hardware {
namespace bluetooth {
namespace audio {
class AptxAdaptiveConfiguration {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  int32_t sampleRateHz = 0;
  ::aidl::android::hardware::bluetooth::audio::AptxAdaptiveChannelMode channelMode = ::aidl::android::hardware::bluetooth::audio::AptxAdaptiveChannelMode(0);
  int8_t bitsPerSample = 0;
  ::aidl::android::hardware::bluetooth::audio::AptxMode aptxMode = ::aidl::android::hardware::bluetooth::audio::AptxMode(0);
  ::aidl::android::hardware::bluetooth::audio::AptxSinkBuffering sinkBufferingMs;
  ::aidl::android::hardware::bluetooth::audio::AptxAdaptiveTimeToPlay ttp;
  ::aidl::android::hardware::bluetooth::audio::AptxAdaptiveInputMode inputMode = ::aidl::android::hardware::bluetooth::audio::AptxAdaptiveInputMode(0);
  int32_t inputFadeDurationMs = 0;
  std::vector<uint8_t> aptxAdaptiveConfigStream;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const AptxAdaptiveConfiguration& _rhs) const {
    return std::tie(sampleRateHz, channelMode, bitsPerSample, aptxMode, sinkBufferingMs, ttp, inputMode, inputFadeDurationMs, aptxAdaptiveConfigStream) == std::tie(_rhs.sampleRateHz, _rhs.channelMode, _rhs.bitsPerSample, _rhs.aptxMode, _rhs.sinkBufferingMs, _rhs.ttp, _rhs.inputMode, _rhs.inputFadeDurationMs, _rhs.aptxAdaptiveConfigStream);
  }
  inline bool operator<(const AptxAdaptiveConfiguration& _rhs) const {
    return std::tie(sampleRateHz, channelMode, bitsPerSample, aptxMode, sinkBufferingMs, ttp, inputMode, inputFadeDurationMs, aptxAdaptiveConfigStream) < std::tie(_rhs.sampleRateHz, _rhs.channelMode, _rhs.bitsPerSample, _rhs.aptxMode, _rhs.sinkBufferingMs, _rhs.ttp, _rhs.inputMode, _rhs.inputFadeDurationMs, _rhs.aptxAdaptiveConfigStream);
  }
  inline bool operator!=(const AptxAdaptiveConfiguration& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const AptxAdaptiveConfiguration& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const AptxAdaptiveConfiguration& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const AptxAdaptiveConfiguration& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "AptxAdaptiveConfiguration{";
    _aidl_os << "sampleRateHz: " << ::android::internal::ToString(sampleRateHz);
    _aidl_os << ", channelMode: " << ::android::internal::ToString(channelMode);
    _aidl_os << ", bitsPerSample: " << ::android::internal::ToString(bitsPerSample);
    _aidl_os << ", aptxMode: " << ::android::internal::ToString(aptxMode);
    _aidl_os << ", sinkBufferingMs: " << ::android::internal::ToString(sinkBufferingMs);
    _aidl_os << ", ttp: " << ::android::internal::ToString(ttp);
    _aidl_os << ", inputMode: " << ::android::internal::ToString(inputMode);
    _aidl_os << ", inputFadeDurationMs: " << ::android::internal::ToString(inputFadeDurationMs);
    _aidl_os << ", aptxAdaptiveConfigStream: " << ::android::internal::ToString(aptxAdaptiveConfigStream);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace audio
}  // namespace bluetooth
}  // namespace hardware
}  // namespace android
}  // namespace aidl
