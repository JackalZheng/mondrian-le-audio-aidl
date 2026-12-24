#define LOG_TAG "android.hardware.bluetooth@1.0-service"

#include "hidl_bt_v11.h"

#include <android/log.h>
#include <cutils/properties.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>
#include <string>

#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO,  LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN,  LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// External QTI helper (libqti_vndfwk_detect_vendor.so)
extern "C" int getVendorEnhancedInfo();

::android::sp<::android::hardware::bluetooth::V1_1::IBluetoothHci> createBluetoothHciV11();

static void registerCompanion(const char* desc, const char* label) {
    ALOGI("Registering %s Service (%s)", label, desc);
    std::string d(desc);
    std::string inst("default");
    ::android::status_t st = ::android::hardware::registerPassthroughServiceImplementation(d, d, inst);
    if (st != 0) {
        ALOGW("Error while registering %s service: %d", label, st);
    }
}

int main() {
    umask(022);

    // Match stock QTI service mmap size (256144 = 0x3e890) and threadpool
    ::android::hardware::ProcessState::initWithMmapSize(256144);
    ::android::hardware::configureRpcThreadpool(1, true /* callerWillJoin */);

    char soc_prop[PROPERTY_VALUE_MAX] = {0};
    int len = property_get("persist.vendor.qcom.bluetooth.soc", soc_prop, "");
    ALOGI("persist.vendor.qcom.bluetooth.soc = '%s' (len=%d)", soc_prop, len);

    int vnd_info = getVendorEnhancedInfo();
    ALOGI("vendorEnhancedInfo: %d", vnd_info);

    // Register android.hardware.bluetooth@1.1::IBluetoothHci (also serves @1.0::IBluetoothHci)
    ALOGI("Registering BT HCI @1.1 Service (TX+RX ISO 0x05)");
    ::android::sp<::android::hardware::bluetooth::V1_1::IBluetoothHci> hci = createBluetoothHciV11();
    ::android::status_t status = hci->registerAsService("default");
    if (status != 0) {
        // v0.7.1 fallback: never leave Bluetooth without an HCI HAL.
        // If @1.1 registration is rejected (e.g. VINTF manifest lacks @1.1),
        // register the stock QTI @1.0::IBluetoothHci passthrough instead.
        ALOGE("Error while registering BT @1.1 service: %d (VINTF manifest missing @1.1?)", status);
        ALOGE("Falling back to stock passthrough android.hardware.bluetooth@1.0::IBluetoothHci/default");
        hci.clear();
        std::string d10("android.hardware.bluetooth@1.0::IBluetoothHci");
        std::string inst10("default");
        ::android::status_t st10 = ::android::hardware::registerPassthroughServiceImplementation(d10, d10, inst10);
        if (st10 != 0) {
            ALOGE("Fallback @1.0 registration also failed: %d", st10);
            return 1;
        }
        ALOGI("Fallback OK: registered @1.0::IBluetoothHci (ISO 0x05 unavailable in fallback mode)");
    } else {
        ALOGI("Registered BT HCI @1.1 Service OK");
    }

    // Register QTI companion services identically to stock service-qti
    registerCompanion("vendor.qti.hardware.fm@1.0::IFmHci", "FM");
    registerCompanion("com.dsi.ant@1.0::IAnt", "ANT");
    registerCompanion("vendor.qti.hardware.bluetooth_sar@1.1::IBluetoothSar", "BT SAR");

    {
        ALOGI("Registering BT Configstore 2.0 Service");
        std::string d2("vendor.qti.hardware.btconfigstore@2.0::IBTConfigStore");
        std::string inst("default");
        ::android::status_t st2 = ::android::hardware::registerPassthroughServiceImplementation(d2, d2, inst);
        if (st2 != 0) {
            ALOGW("BT Configstore 2.0 failed (%d), falling back to 1.0", st2);
            registerCompanion("vendor.qti.hardware.btconfigstore@1.0::IBTConfigStore", "BT Configstore 1.0");
        }
    }

    ::android::hardware::joinRpcThreadpool();
    return 1;
}

#include <cstdlib>
namespace std {
inline namespace __1 {
[[noreturn]] void __libcpp_verbose_abort(const char*, ...) {
    ::abort();
}
} // namespace __1
} // namespace std
