/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: aidl --lang=ndk --structured --stability=vintf --min_sdk_version=31 --version=4 --hash=ac25616dda1c45dc2915d3f5ac82687a1a6f6e46 -I src/aidl/bt_audio_v4 -I src/aidl/audio_common_v3 -I src/aidl/media_audio_common_v3 -I src/aidl/common_v2 -I src/aidl/fmq_v1 -h gen/include -o gen/src src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpConfigurationHint.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpRemoteCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpStatus.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpStreamConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacObjectType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveInputMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveLeCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveLeConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveTimeToPlay.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxSinkBuffering.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioContext.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioLocation.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/BluetoothAudioStatus.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/BroadcastCapability.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/ChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecId.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecInfo.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecParameters.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecSpecificCapabilitiesLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecSpecificConfigurationLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/ConfigurationFlags.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/HfpConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioPort.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioProvider.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioProviderFactory.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LatencyMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Lc3Capabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Lc3Configuration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacQualityIndex.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioAseConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioBisConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioBroadcastConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioCodecCapabilitiesSetting.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioCodecConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/MetadataLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/OpusCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/OpusConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PcmCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PcmConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Phy.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PresentationPosition.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcAllocMethod.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SessionType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/UnicastCapability.aidl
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
#include <aidl/android/hardware/bluetooth/audio/CodecId.h>
#include <aidl/android/hardware/bluetooth/audio/CodecSpecificConfigurationLtv.h>
#include <aidl/android/hardware/bluetooth/audio/LeAudioAseConfiguration.h>
#include <aidl/android/hardware/bluetooth/audio/MetadataLtv.h>
#include <aidl/android/hardware/bluetooth/audio/Phy.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl {
namespace android {
namespace hardware {
namespace bluetooth {
namespace audio {
class LeAudioAseConfiguration {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  enum class TargetLatency : int8_t {
    UNDEFINED = 0,
    LOWER = 1,
    BALANCED_LATENCY_RELIABILITY = 2,
    HIGHER_RELIABILITY = 3,
  };

  ::aidl::android::hardware::bluetooth::audio::LeAudioAseConfiguration::TargetLatency targetLatency = ::aidl::android::hardware::bluetooth::audio::LeAudioAseConfiguration::TargetLatency(0);
  ::aidl::android::hardware::bluetooth::audio::Phy targetPhy = ::aidl::android::hardware::bluetooth::audio::Phy(0);
  std::optional<::aidl::android::hardware::bluetooth::audio::CodecId> codecId;
  std::vector<::aidl::android::hardware::bluetooth::audio::CodecSpecificConfigurationLtv> codecConfiguration;
  std::optional<std::vector<uint8_t>> vendorCodecConfiguration;
  std::optional<std::vector<std::optional<::aidl::android::hardware::bluetooth::audio::MetadataLtv>>> metadata;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const LeAudioAseConfiguration& _rhs) const {
    return std::tie(targetLatency, targetPhy, codecId, codecConfiguration, vendorCodecConfiguration, metadata) == std::tie(_rhs.targetLatency, _rhs.targetPhy, _rhs.codecId, _rhs.codecConfiguration, _rhs.vendorCodecConfiguration, _rhs.metadata);
  }
  inline bool operator<(const LeAudioAseConfiguration& _rhs) const {
    return std::tie(targetLatency, targetPhy, codecId, codecConfiguration, vendorCodecConfiguration, metadata) < std::tie(_rhs.targetLatency, _rhs.targetPhy, _rhs.codecId, _rhs.codecConfiguration, _rhs.vendorCodecConfiguration, _rhs.metadata);
  }
  inline bool operator!=(const LeAudioAseConfiguration& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const LeAudioAseConfiguration& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const LeAudioAseConfiguration& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const LeAudioAseConfiguration& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "LeAudioAseConfiguration{";
    _aidl_os << "targetLatency: " << ::android::internal::ToString(targetLatency);
    _aidl_os << ", targetPhy: " << ::android::internal::ToString(targetPhy);
    _aidl_os << ", codecId: " << ::android::internal::ToString(codecId);
    _aidl_os << ", codecConfiguration: " << ::android::internal::ToString(codecConfiguration);
    _aidl_os << ", vendorCodecConfiguration: " << ::android::internal::ToString(vendorCodecConfiguration);
    _aidl_os << ", metadata: " << ::android::internal::ToString(metadata);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace audio
}  // namespace bluetooth
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace aidl {
namespace android {
namespace hardware {
namespace bluetooth {
namespace audio {
[[nodiscard]] static inline std::string toString(LeAudioAseConfiguration::TargetLatency val) {
  switch(val) {
  case LeAudioAseConfiguration::TargetLatency::UNDEFINED:
    return "UNDEFINED";
  case LeAudioAseConfiguration::TargetLatency::LOWER:
    return "LOWER";
  case LeAudioAseConfiguration::TargetLatency::BALANCED_LATENCY_RELIABILITY:
    return "BALANCED_LATENCY_RELIABILITY";
  case LeAudioAseConfiguration::TargetLatency::HIGHER_RELIABILITY:
    return "HIGHER_RELIABILITY";
  default:
    return std::to_string(static_cast<int8_t>(val));
  }
}
}  // namespace audio
}  // namespace bluetooth
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace ndk {
namespace internal {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc++17-extensions"
template <>
constexpr inline std::array<aidl::android::hardware::bluetooth::audio::LeAudioAseConfiguration::TargetLatency, 4> enum_values<aidl::android::hardware::bluetooth::audio::LeAudioAseConfiguration::TargetLatency> = {
  aidl::android::hardware::bluetooth::audio::LeAudioAseConfiguration::TargetLatency::UNDEFINED,
  aidl::android::hardware::bluetooth::audio::LeAudioAseConfiguration::TargetLatency::LOWER,
  aidl::android::hardware::bluetooth::audio::LeAudioAseConfiguration::TargetLatency::BALANCED_LATENCY_RELIABILITY,
  aidl::android::hardware::bluetooth::audio::LeAudioAseConfiguration::TargetLatency::HIGHER_RELIABILITY,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
