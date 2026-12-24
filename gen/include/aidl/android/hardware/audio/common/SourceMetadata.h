/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: aidl --lang=ndk --structured --stability=vintf --min_sdk_version=31 --version=3 --hash=57ce9506b87e721f0d994b16d7cd16a494f699b9 -I src/aidl/audio_common_v3 -I src/aidl/media_audio_common_v3 -I src/aidl/common_v2 -h gen/include -o gen/src src/aidl/audio_common_v3/android/hardware/audio/common/AudioOffloadMetadata.aidl src/aidl/audio_common_v3/android/hardware/audio/common/PlaybackTrackMetadata.aidl src/aidl/audio_common_v3/android/hardware/audio/common/RecordTrackMetadata.aidl src/aidl/audio_common_v3/android/hardware/audio/common/SinkMetadata.aidl src/aidl/audio_common_v3/android/hardware/audio/common/SourceMetadata.aidl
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
#include <aidl/android/hardware/audio/common/PlaybackTrackMetadata.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::audio::common {
class PlaybackTrackMetadata;
}  // namespace aidl::android::hardware::audio::common
namespace aidl {
namespace android {
namespace hardware {
namespace audio {
namespace common {
class SourceMetadata {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  std::vector<::aidl::android::hardware::audio::common::PlaybackTrackMetadata> tracks;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const SourceMetadata& _rhs) const {
    return std::tie(tracks) == std::tie(_rhs.tracks);
  }
  inline bool operator<(const SourceMetadata& _rhs) const {
    return std::tie(tracks) < std::tie(_rhs.tracks);
  }
  inline bool operator!=(const SourceMetadata& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const SourceMetadata& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const SourceMetadata& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const SourceMetadata& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "SourceMetadata{";
    _aidl_os << "tracks: " << ::android::internal::ToString(tracks);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace common
}  // namespace audio
}  // namespace hardware
}  // namespace android
}  // namespace aidl
