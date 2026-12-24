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
#include <aidl/android/hardware/bluetooth/audio/CodecId.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

#ifndef __BIONIC__
#define __assert2(a,b,c,d) ((void)0)
#endif

namespace aidl {
namespace android {
namespace hardware {
namespace bluetooth {
namespace audio {
class CodecId {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  enum class A2dp : int8_t {
    SBC = 0,
    AAC = 2,
  };

  enum class Core : int8_t {
    CVSD = 2,
    MSBC = 5,
    LC3 = 6,
  };

  class Vendor {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int32_t id = 0;
    int32_t codecId = 0;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const Vendor& _rhs) const {
      return std::tie(id, codecId) == std::tie(_rhs.id, _rhs.codecId);
    }
    inline bool operator<(const Vendor& _rhs) const {
      return std::tie(id, codecId) < std::tie(_rhs.id, _rhs.codecId);
    }
    inline bool operator!=(const Vendor& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const Vendor& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const Vendor& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const Vendor& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "Vendor{";
      _aidl_os << "id: " << ::android::internal::ToString(id);
      _aidl_os << ", codecId: " << ::android::internal::ToString(codecId);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  enum class Tag : int32_t {
    a2dp = 0,
    core = 1,
    vendor = 2,
  };

  // Expose tag symbols for legacy code
  static const inline Tag a2dp = Tag::a2dp;
  static const inline Tag core = Tag::core;
  static const inline Tag vendor = Tag::vendor;

  template<typename _Tp>
  static constexpr bool _not_self = !std::is_same_v<std::remove_cv_t<std::remove_reference_t<_Tp>>, CodecId>;

  CodecId() : _value(std::in_place_index<static_cast<size_t>(a2dp)>, ::aidl::android::hardware::bluetooth::audio::CodecId::A2dp(::aidl::android::hardware::bluetooth::audio::CodecId::A2dp::SBC)) { }

  template <typename _Tp, typename = std::enable_if_t<_not_self<_Tp>>>
  // NOLINTNEXTLINE(google-explicit-constructor)
  constexpr CodecId(_Tp&& _arg)
      : _value(std::forward<_Tp>(_arg)) {}

  template <size_t _Np, typename... _Tp>
  constexpr explicit CodecId(std::in_place_index_t<_Np>, _Tp&&... _args)
      : _value(std::in_place_index<_Np>, std::forward<_Tp>(_args)...) {}

  template <Tag _tag, typename... _Tp>
  static CodecId make(_Tp&&... _args) {
    return CodecId(std::in_place_index<static_cast<size_t>(_tag)>, std::forward<_Tp>(_args)...);
  }

  template <Tag _tag, typename _Tp, typename... _Up>
  static CodecId make(std::initializer_list<_Tp> _il, _Up&&... _args) {
    return CodecId(std::in_place_index<static_cast<size_t>(_tag)>, std::move(_il), std::forward<_Up>(_args)...);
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

  inline bool operator==(const CodecId& _rhs) const {
    return _value == _rhs._value;
  }
  inline bool operator<(const CodecId& _rhs) const {
    return _value < _rhs._value;
  }
  inline bool operator!=(const CodecId& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const CodecId& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const CodecId& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const CodecId& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream os;
    os << "CodecId{";
    switch (getTag()) {
    case a2dp: os << "a2dp: " << ::android::internal::ToString(get<a2dp>()); break;
    case core: os << "core: " << ::android::internal::ToString(get<core>()); break;
    case vendor: os << "vendor: " << ::android::internal::ToString(get<vendor>()); break;
    }
    os << "}";
    return os.str();
  }
private:
  std::variant<::aidl::android::hardware::bluetooth::audio::CodecId::A2dp, ::aidl::android::hardware::bluetooth::audio::CodecId::Core, ::aidl::android::hardware::bluetooth::audio::CodecId::Vendor> _value;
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
[[nodiscard]] static inline std::string toString(CodecId::A2dp val) {
  switch(val) {
  case CodecId::A2dp::SBC:
    return "SBC";
  case CodecId::A2dp::AAC:
    return "AAC";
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
constexpr inline std::array<aidl::android::hardware::bluetooth::audio::CodecId::A2dp, 2> enum_values<aidl::android::hardware::bluetooth::audio::CodecId::A2dp> = {
  aidl::android::hardware::bluetooth::audio::CodecId::A2dp::SBC,
  aidl::android::hardware::bluetooth::audio::CodecId::A2dp::AAC,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
namespace aidl {
namespace android {
namespace hardware {
namespace bluetooth {
namespace audio {
[[nodiscard]] static inline std::string toString(CodecId::Core val) {
  switch(val) {
  case CodecId::Core::CVSD:
    return "CVSD";
  case CodecId::Core::MSBC:
    return "MSBC";
  case CodecId::Core::LC3:
    return "LC3";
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
constexpr inline std::array<aidl::android::hardware::bluetooth::audio::CodecId::Core, 3> enum_values<aidl::android::hardware::bluetooth::audio::CodecId::Core> = {
  aidl::android::hardware::bluetooth::audio::CodecId::Core::CVSD,
  aidl::android::hardware::bluetooth::audio::CodecId::Core::MSBC,
  aidl::android::hardware::bluetooth::audio::CodecId::Core::LC3,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
namespace aidl {
namespace android {
namespace hardware {
namespace bluetooth {
namespace audio {
[[nodiscard]] static inline std::string toString(CodecId::Tag val) {
  switch(val) {
  case CodecId::Tag::a2dp:
    return "a2dp";
  case CodecId::Tag::core:
    return "core";
  case CodecId::Tag::vendor:
    return "vendor";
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
constexpr inline std::array<aidl::android::hardware::bluetooth::audio::CodecId::Tag, 3> enum_values<aidl::android::hardware::bluetooth::audio::CodecId::Tag> = {
  aidl::android::hardware::bluetooth::audio::CodecId::Tag::a2dp,
  aidl::android::hardware::bluetooth::audio::CodecId::Tag::core,
  aidl::android::hardware::bluetooth::audio::CodecId::Tag::vendor,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
