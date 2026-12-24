/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: aidl --lang=ndk --structured --stability=vintf --min_sdk_version=31 --version=4 --hash=ac25616dda1c45dc2915d3f5ac82687a1a6f6e46 -I src/aidl/bt_audio_v4 -I src/aidl/audio_common_v3 -I src/aidl/media_audio_common_v3 -I src/aidl/common_v2 -I src/aidl/fmq_v1 -h gen/include -o gen/src src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpConfigurationHint.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpRemoteCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpStatus.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/A2dpStreamConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AacObjectType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveInputMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveLeCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveLeConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxAdaptiveTimeToPlay.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AptxSinkBuffering.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioContext.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/AudioLocation.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/BluetoothAudioStatus.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/BroadcastCapability.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/ChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecId.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecInfo.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecParameters.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecSpecificCapabilitiesLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecSpecificConfigurationLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/CodecType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/ConfigurationFlags.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/HfpConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioPort.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioProvider.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/IBluetoothAudioProviderFactory.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LatencyMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Lc3Capabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Lc3Configuration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LdacQualityIndex.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioAseConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioBisConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioBroadcastConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioCodecCapabilitiesSetting.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioCodecConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/LeAudioConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/MetadataLtv.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/OpusCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/OpusConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PcmCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PcmConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/Phy.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/PresentationPosition.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcAllocMethod.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcCapabilities.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcChannelMode.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SbcConfiguration.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/SessionType.aidl src/aidl/bt_audio_v4/android/hardware/bluetooth/audio/UnicastCapability.aidl
 */
#pragma once

#include <array>
#include <cassert>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
#include <android/binder_enums.h>
#include <android/binder_interface_utils.h>
#include <android/binder_parcelable_utils.h>
#include <android/binder_to_string.h>
#include <aidl/android/hardware/bluetooth/audio/AudioContext.h>
#include <aidl/android/hardware/bluetooth/audio/MetadataLtv.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

#ifndef __BIONIC__
#define __assert2(a,b,c,d) ((void)0)
#endif

namespace aidl::android::hardware::bluetooth::audio {
class AudioContext;
}  // namespace aidl::android::hardware::bluetooth::audio
namespace aidl {
namespace android {
namespace hardware {
namespace bluetooth {
namespace audio {
class MetadataLtv {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  class PreferredAudioContexts {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    ::aidl::android::hardware::bluetooth::audio::AudioContext values;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const PreferredAudioContexts& _rhs) const {
      return std::tie(values) == std::tie(_rhs.values);
    }
    inline bool operator<(const PreferredAudioContexts& _rhs) const {
      return std::tie(values) < std::tie(_rhs.values);
    }
    inline bool operator!=(const PreferredAudioContexts& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const PreferredAudioContexts& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const PreferredAudioContexts& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const PreferredAudioContexts& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "PreferredAudioContexts{";
      _aidl_os << "values: " << ::android::internal::ToString(values);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class StreamingAudioContexts {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    ::aidl::android::hardware::bluetooth::audio::AudioContext values;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const StreamingAudioContexts& _rhs) const {
      return std::tie(values) == std::tie(_rhs.values);
    }
    inline bool operator<(const StreamingAudioContexts& _rhs) const {
      return std::tie(values) < std::tie(_rhs.values);
    }
    inline bool operator!=(const StreamingAudioContexts& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const StreamingAudioContexts& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const StreamingAudioContexts& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const StreamingAudioContexts& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "StreamingAudioContexts{";
      _aidl_os << "values: " << ::android::internal::ToString(values);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class VendorSpecific {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int32_t companyId = 0;
    std::vector<uint8_t> opaqueValue;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const VendorSpecific& _rhs) const {
      return std::tie(companyId, opaqueValue) == std::tie(_rhs.companyId, _rhs.opaqueValue);
    }
    inline bool operator<(const VendorSpecific& _rhs) const {
      return std::tie(companyId, opaqueValue) < std::tie(_rhs.companyId, _rhs.opaqueValue);
    }
    inline bool operator!=(const VendorSpecific& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const VendorSpecific& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const VendorSpecific& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const VendorSpecific& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "VendorSpecific{";
      _aidl_os << "companyId: " << ::android::internal::ToString(companyId);
      _aidl_os << ", opaqueValue: " << ::android::internal::ToString(opaqueValue);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  enum class Tag : int32_t {
    preferredAudioContexts = 0,
    streamingAudioContexts = 1,
    vendorSpecific = 2,
  };

  // Expose tag symbols for legacy code
  static const inline Tag preferredAudioContexts = Tag::preferredAudioContexts;
  static const inline Tag streamingAudioContexts = Tag::streamingAudioContexts;
  static const inline Tag vendorSpecific = Tag::vendorSpecific;

  template<typename _Tp>
  static constexpr bool _not_self = !std::is_same_v<std::remove_cv_t<std::remove_reference_t<_Tp>>, MetadataLtv>;

  MetadataLtv() : _value(std::in_place_index<static_cast<size_t>(preferredAudioContexts)>, ::aidl::android::hardware::bluetooth::audio::MetadataLtv::PreferredAudioContexts()) { }

  template <typename _Tp, typename = std::enable_if_t<_not_self<_Tp>>>
  // NOLINTNEXTLINE(google-explicit-constructor)
  constexpr MetadataLtv(_Tp&& _arg)
      : _value(std::forward<_Tp>(_arg)) {}

  template <size_t _Np, typename... _Tp>
  constexpr explicit MetadataLtv(std::in_place_index_t<_Np>, _Tp&&... _args)
      : _value(std::in_place_index<_Np>, std::forward<_Tp>(_args)...) {}

  template <Tag _tag, typename... _Tp>
  static MetadataLtv make(_Tp&&... _args) {
    return MetadataLtv(std::in_place_index<static_cast<size_t>(_tag)>, std::forward<_Tp>(_args)...);
  }

  template <Tag _tag, typename _Tp, typename... _Up>
  static MetadataLtv make(std::initializer_list<_Tp> _il, _Up&&... _args) {
    return MetadataLtv(std::in_place_index<static_cast<size_t>(_tag)>, std::move(_il), std::forward<_Up>(_args)...);
  }

  Tag getTag() const {
    return static_cast<Tag>(_value.index());
  }

  template <Tag _tag>
  const auto& get() const {
    if (getTag() != _tag) { __assert2(__FILE__, __LINE__, __PRETTY_FUNCTION__, "bad access: a wrong tag"); }
    return std::get<static_cast<size_t>(_tag)>(_value);
  }

  template <Tag _tag>
  auto& get() {
    if (getTag() != _tag) { __assert2(__FILE__, __LINE__, __PRETTY_FUNCTION__, "bad access: a wrong tag"); }
    return std::get<static_cast<size_t>(_tag)>(_value);
  }

  template <Tag _tag, typename... _Tp>
  void set(_Tp&&... _args) {
    _value.emplace<static_cast<size_t>(_tag)>(std::forward<_Tp>(_args)...);
  }

  binder_status_t readFromParcel(const AParcel* _parcel);
  binder_status_t writeToParcel(AParcel* _parcel) const;

  inline bool operator==(const MetadataLtv& _rhs) const {
    return _value == _rhs._value;
  }
  inline bool operator<(const MetadataLtv& _rhs) const {
    return _value < _rhs._value;
  }
  inline bool operator!=(const MetadataLtv& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const MetadataLtv& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const MetadataLtv& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const MetadataLtv& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream os;
    os << "MetadataLtv{";
    switch (getTag()) {
    case preferredAudioContexts: os << "preferredAudioContexts: " << ::android::internal::ToString(get<preferredAudioContexts>()); break;
    case streamingAudioContexts: os << "streamingAudioContexts: " << ::android::internal::ToString(get<streamingAudioContexts>()); break;
    case vendorSpecific: os << "vendorSpecific: " << ::android::internal::ToString(get<vendorSpecific>()); break;
    }
    os << "}";
    return os.str();
  }
private:
  std::variant<::aidl::android::hardware::bluetooth::audio::MetadataLtv::PreferredAudioContexts, ::aidl::android::hardware::bluetooth::audio::MetadataLtv::StreamingAudioContexts, ::aidl::android::hardware::bluetooth::audio::MetadataLtv::VendorSpecific> _value;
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
[[nodiscard]] static inline std::string toString(MetadataLtv::Tag val) {
  switch(val) {
  case MetadataLtv::Tag::preferredAudioContexts:
    return "preferredAudioContexts";
  case MetadataLtv::Tag::streamingAudioContexts:
    return "streamingAudioContexts";
  case MetadataLtv::Tag::vendorSpecific:
    return "vendorSpecific";
  default:
    return std::to_string(static_cast<int32_t>(val));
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
constexpr inline std::array<aidl::android::hardware::bluetooth::audio::MetadataLtv::Tag, 3> enum_values<aidl::android::hardware::bluetooth::audio::MetadataLtv::Tag> = {
  aidl::android::hardware::bluetooth::audio::MetadataLtv::Tag::preferredAudioContexts,
  aidl::android::hardware::bluetooth::audio::MetadataLtv::Tag::streamingAudioContexts,
  aidl::android::hardware::bluetooth::audio::MetadataLtv::Tag::vendorSpecific,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
