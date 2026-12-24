#define LOG_TAG "audiohalservice"

#include <dlfcn.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <string>
#include <utility>
#include <vector>

#include <android/binder_process.h>
#include <android/log.h>
#include <cutils/properties.h>
#include <utils/Errors.h>
#include <utils/RefBase.h>
#include <utils/StrongPointer.h>

// Binary-exact layout of Android 12 VNDK v31 std::__1::basic_string<char> (long-mode)
// Verified by llvm-objdump on device_libs/libc++.so (offset 0: cap|1, offset 8: size, offset 16: data)
struct VndkStdString {
  uint64_t cap_flag;
  uint64_t size;
  const char* data;
  explicit VndkStdString(const char* s)
      : cap_flag(((strlen(s) + 16) & ~1ULL) | 1ULL), size(strlen(s)), data(s) {}
};
static_assert(sizeof(VndkStdString) == 24, "VndkStdString must be 24 bytes");

namespace android {
class ProcessState : public virtual RefBase {
 public:
  static sp<ProcessState> self();
  static sp<ProcessState> initWithDriver(const char* driver);
  void startThreadPool();
};

namespace hardware {
class ProcessState : public virtual RefBase {
 public:
  static sp<ProcessState> initWithMmapSize(size_t mmapSize);
};
void configureRpcThreadpool(size_t maxThreads, bool callerWillJoin);
void joinRpcThreadpool();
}  // namespace hardware
}  // namespace android

extern "C" android::status_t vndk_registerPassthroughServiceImplementation(
    const VndkStdString& interfaceName,
    const VndkStdString& expectInterfaceName,
    const VndkStdString& serviceName)
    asm("_ZN7android8hardware40registerPassthroughServiceImplementationERKNSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_S9_");

#define ALOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

using android::OK;
using namespace android::hardware;
using InterfacesList = std::vector<const char*>;

static bool registerPassthroughServiceImplementations(const InterfacesList& list) {
  static const VndkStdString kDefault("default");
  for (size_t i = 1; i < list.size(); ++i) {
    VndkStdString iface(list[i]);
    // arg1=interfaceName, arg2=expectInterfaceName (must equal iface!), arg3=serviceName ("default")
    if (vndk_registerPassthroughServiceImplementation(iface, iface, kDefault) == OK) {
      ALOGI("Registered passthrough HIDL %s/default", list[i]);
      return true;
    }
  }
  return false;
}

static bool registerExternalServiceImplementation(const char* libName,
                                                  const char* funcName) {
  dlerror();
  std::string libPath = std::string(libName) + ".so";
  void* handle = dlopen(libPath.c_str(), RTLD_LAZY);
  if (handle == nullptr) {
    const char* err = dlerror();
    ALOGE("Failed to dlopen %s: %s", libPath.c_str(), err ? err : "unknown error");
    return false;
  }
  binder_status_t (*factoryFunction)() = nullptr;
  *(void**)(&factoryFunction) = dlsym(handle, funcName);
  if (!factoryFunction) {
    const char* err = dlerror();
    ALOGE("Factory function %s not found in %s: %s", funcName, libPath.c_str(),
          err ? err : "unknown error");
    dlclose(handle);
    return false;
  }
  return ((*factoryFunction)() == STATUS_OK);
}

int main(int /*argc*/, char* /*argv*/[]) {
  signal(SIGPIPE, SIG_IGN);

  // Preserve stock VNDK v31 vndbinder init
  ::android::ProcessState::initWithDriver("/dev/vndbinder");
  ::android::ProcessState::self()->startThreadPool();

  // Start NDK Binder threadpool for AIDL Bluetooth Audio HAL
  ABinderProcess_setThreadPoolMaxThreadCount(4);
  ABinderProcess_startThreadPool();

  const int32_t defaultValue = -1;
  int32_t value =
      property_get_int32("persist.vendor.audio.service.hwbinder.size_kbyte", defaultValue);
  if (value != defaultValue) {
    ALOGD("Configuring hwbinder with mmap size %d KBytes", value);
    ::android::hardware::ProcessState::initWithMmapSize(static_cast<size_t>(value) * 1024);
  }
  configureRpcThreadpool(16, true /*callerWillJoin*/);

  // Exact mandatory HIDL interfaces from stock android.hardware.audio.service_64
  const std::vector<InterfacesList> mandatoryInterfaces = {
      {
          "Audio Core API",
          "android.hardware.audio@7.0::IDevicesFactory",
          "android.hardware.audio@6.0::IDevicesFactory",
          "android.hardware.audio@5.0::IDevicesFactory",
          "android.hardware.audio@4.0::IDevicesFactory",
      },
      {
          "Audio Effect API",
          "android.hardware.audio.effect@7.0::IEffectsFactory",
          "android.hardware.audio.effect@6.0::IEffectsFactory",
          "android.hardware.audio.effect@5.0::IEffectsFactory",
          "android.hardware.audio.effect@4.0::IEffectsFactory",
      },
  };

  // Exact optional HIDL interfaces from stock android.hardware.audio.service_64
  const std::vector<InterfacesList> optionalInterfaces = {
      {
          "Soundtrigger API",
          "android.hardware.soundtrigger@2.3::ISoundTriggerHw",
          "android.hardware.soundtrigger@2.2::ISoundTriggerHw",
          "android.hardware.soundtrigger@2.1::ISoundTriggerHw",
          "android.hardware.soundtrigger@2.0::ISoundTriggerHw",
      },
      {
          "Bluetooth Audio API",
          "android.hardware.bluetooth.audio@2.1::IBluetoothAudioProvidersFactory",
          "android.hardware.bluetooth.audio@2.0::IBluetoothAudioProvidersFactory",
      },
      {
          "Bluetooth Audio Offload API",
          "android.hardware.bluetooth.a2dp@1.0::IBluetoothAudioOffload",
      },
  };

  for (const auto& list : mandatoryInterfaces) {
    if (!registerPassthroughServiceImplementations(list)) {
      ALOGE("FATAL: Could not register %s", list[0]);
      abort();
    }
  }

  for (const auto& list : optionalInterfaces) {
    if (!registerPassthroughServiceImplementations(list)) {
      ALOGW("Could not register %s", list[0]);
    }
  }

  // Non-fatal AIDL Bluetooth Audio HAL registration (in-process with audio.bluetooth.default.so)
  if (registerExternalServiceImplementation("android.hardware.bluetooth.audio-impl",
                                            "createIBluetoothAudioProviderFactory")) {
    ALOGI("createIBluetoothAudioProviderFactory() from android.hardware.bluetooth.audio-impl success");
  } else {
    ALOGW("createIBluetoothAudioProviderFactory() from android.hardware.bluetooth.audio-impl failed (HIDL fallback active)");
  }

  joinRpcThreadpool();
  return 0;
}
