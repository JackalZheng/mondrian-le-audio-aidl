#define LOG_TAG "android.hardware.bluetooth@1.1-service-qti"

#include "hidl_bt_v11.h"

#include <android/log.h>
#include <dlfcn.h>
#include <cstdint>
#include <functional>
#include <mutex>

#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO,  LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN,  LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {

using ::android::sp;
using ::android::wp;
using ::android::hardware::Return;
using ::android::hardware::Void;
using ::android::hardware::hidl_death_recipient;
using ::android::hardware::hidl_vec;
using ::android::hidl::base::V1_0::IBase;
namespace V1_0 = ::android::hardware::bluetooth::V1_0;
namespace V1_1 = ::android::hardware::bluetooth::V1_1;

// Exact QTI enums from android.hardware.bluetooth@1.0-impl-qti.so
enum ProtocolType : uint32_t {
    TYPE_BT = 0,
};

enum HciPacketType : uint8_t {
    HCI_PACKET_TYPE_UNKNOWN  = 0,
    HCI_PACKET_TYPE_COMMAND  = 1,
    HCI_PACKET_TYPE_ACL_DATA = 2,
    HCI_PACKET_TYPE_SCO_DATA = 3,
    HCI_PACKET_TYPE_EVENT    = 4,
    HCI_PACKET_TYPE_ISO_DATA = 5,
};

struct QtiDataHandler;

using InitCb = std::function<void(bool)>;
using DataCb = std::function<void(HciPacketType, const hidl_vec<uint8_t>*)>;

using FnDataHandlerInit    = bool (*)(ProtocolType, InitCb, DataCb);
using FnDataHandlerGet     = QtiDataHandler* (*)();
using FnDataHandlerSend    = size_t (*)(QtiDataHandler*, ProtocolType, HciPacketType, const uint8_t*, size_t);
using FnDataHandlerCleanUp = void (*)(ProtocolType);

struct QtiImplApi {
    void* handle = nullptr;
    FnDataHandlerInit    init    = nullptr;
    FnDataHandlerGet     get     = nullptr;
    FnDataHandlerSend    send    = nullptr;
    FnDataHandlerCleanUp cleanup = nullptr;

    bool load() {
        if (handle) return true;
        const char* kPaths[] = {
            "/vendor/lib64/hw/android.hardware.bluetooth@1.0-impl-qti.so",
            "android.hardware.bluetooth@1.0-impl-qti.so",
        };
        for (const char* path : kPaths) {
            handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
            if (handle) {
                ALOGI("Loaded QTI BT impl: %s", path);
                break;
            }
            ALOGW("dlopen(%s) failed: %s", path, dlerror());
        }
        if (!handle) {
            ALOGE("Failed to dlopen android.hardware.bluetooth@1.0-impl-qti.so");
            return false;
        }

        // Exact mangled symbols verified in android.hardware.bluetooth@1.0-impl-qti.so
        init = reinterpret_cast<FnDataHandlerInit>(dlsym(
            handle,
            "_ZN7android8hardware9bluetooth4V1_014implementation11DataHandler4InitE12ProtocolTypeNSt3__18functionIFvbEEENS7_IFv13HciPacketTypePKNS0_8hidl_vecIhEEEEE"));
        get = reinterpret_cast<FnDataHandlerGet>(dlsym(
            handle,
            "_ZN7android8hardware9bluetooth4V1_014implementation11DataHandler3GetEv"));
        send = reinterpret_cast<FnDataHandlerSend>(dlsym(
            handle,
            "_ZN7android8hardware9bluetooth4V1_014implementation11DataHandler8SendDataE12ProtocolType13HciPacketTypePKhm"));
        cleanup = reinterpret_cast<FnDataHandlerCleanUp>(dlsym(
            handle,
            "_ZN7android8hardware9bluetooth4V1_014implementation11DataHandler7CleanUpE12ProtocolType"));

        if (!init || !get || !send || !cleanup) {
            ALOGE("Missing DataHandler symbols: init=%p get=%p send=%p cleanup=%p",
                  (void*)init, (void*)get, (void*)send, (void*)cleanup);
            return false;
        }
        return true;
    }
};

static QtiImplApi gQti;

class BluetoothHciV11 : public V1_1::IBluetoothHci {
public:
    BluetoothHciV11() : death_recipient_(new DeathRecipient(this)) {}

    Return<void> initialize(const sp<V1_0::IBluetoothHciCallbacks>& cb) override {
        ALOGI("initialize (1.0)");
        return initializeCommon(cb, nullptr);
    }

    Return<void> initialize_1_1(const sp<V1_1::IBluetoothHciCallbacks>& cb) override {
        ALOGI("initialize_1_1 (1.1, TX+RX ISO 0x05 enabled)");
        return initializeCommon(cb, cb);
    }

    Return<void> sendHciCommand(const V1_0::HciPacket& command) override {
        sendDataToController(HCI_PACKET_TYPE_COMMAND, command);
        return Void();
    }

    Return<void> sendAclData(const V1_0::HciPacket& data) override {
        sendDataToController(HCI_PACKET_TYPE_ACL_DATA, data);
        return Void();
    }

    Return<void> sendScoData(const V1_0::HciPacket& data) override {
        sendDataToController(HCI_PACKET_TYPE_SCO_DATA, data);
        return Void();
    }

    Return<void> sendIsoData(const V1_0::HciPacket& data) override {
        sendDataToController(HCI_PACKET_TYPE_ISO_DATA, data);
        return Void();
    }

    Return<void> close() override {
        ALOGI("close()");
        sp<V1_0::IBluetoothHciCallbacks> old_cb;
        {
            std::lock_guard<std::mutex> lk(cb_mutex_);
            old_cb = cb_1_0_;
            cb_1_0_ = nullptr;
            cb_1_1_ = nullptr;
        }
        if (old_cb != nullptr) {
            auto ret = old_cb->unlinkToDeath(death_recipient_);
            if (!ret.isOk()) {
                ALOGW("unlinkToDeath failed: %s", ret.description());
            }
        }
        if (gQti.cleanup) {
            gQti.cleanup(TYPE_BT);
        }
        return Void();
    }

private:
    class DeathRecipient : public hidl_death_recipient {
    public:
        explicit DeathRecipient(BluetoothHciV11* hci) : hci_(hci) {}
        void serviceDied(uint64_t /*cookie*/, const wp<IBase>& /*who*/) override {
            ALOGE("Bluetooth client died; closing HCI");
            hci_->close();
        }
    private:
        BluetoothHciV11* hci_;
    };

    Return<void> initializeCommon(const sp<V1_0::IBluetoothHciCallbacks>& cb10,
                                  const sp<V1_1::IBluetoothHciCallbacks>& cb11) {
        if (cb10 == nullptr) {
            ALOGE("initializeCommon: null callback");
            return Void();
        }
        if (!gQti.load()) {
            auto ret = cb10->initializationComplete(V1_0::Status::INITIALIZATION_ERROR);
            if (!ret.isOk()) ALOGE("initializationComplete(ERR) failed");
            return Void();
        }

        {
            std::lock_guard<std::mutex> lk(cb_mutex_);
            cb_1_0_ = cb10;
            cb_1_1_ = cb11;
        }

        auto link_ret = cb10->linkToDeath(death_recipient_, 0);
        if (!link_ret.isOk() || !static_cast<bool>(link_ret)) {
            ALOGW("linkToDeath failed");
        }

        bool rc = gQti.init(
            TYPE_BT,
            [this](bool status) {
                sp<V1_0::IBluetoothHciCallbacks> cb;
                {
                    std::lock_guard<std::mutex> lk(cb_mutex_);
                    cb = cb_1_0_;
                }
                if (cb != nullptr) {
                    auto ret = cb->initializationComplete(
                        status ? V1_0::Status::SUCCESS : V1_0::Status::INITIALIZATION_ERROR);
                    if (!ret.isOk()) {
                        ALOGE("initializationComplete binder error: %s", ret.description());
                    }
                }
            },
            [this](HciPacketType type, const hidl_vec<uint8_t>* packet) {
                if (packet == nullptr) return;
                sp<V1_0::IBluetoothHciCallbacks> cb10_local;
                sp<V1_1::IBluetoothHciCallbacks> cb11_local;
                {
                    std::lock_guard<std::mutex> lk(cb_mutex_);
                    cb10_local = cb_1_0_;
                    cb11_local = cb_1_1_;
                }
                if (cb10_local == nullptr) return;

                switch (type) {
                    case HCI_PACKET_TYPE_EVENT: {
                        auto r = cb10_local->hciEventReceived(*packet);
                        if (!r.isOk()) ALOGE("hciEventReceived error");
                        break;
                    }
                    case HCI_PACKET_TYPE_ACL_DATA: {
                        auto r = cb10_local->aclDataReceived(*packet);
                        if (!r.isOk()) ALOGE("aclDataReceived error");
                        break;
                    }
                    case HCI_PACKET_TYPE_SCO_DATA: {
                        auto r = cb10_local->scoDataReceived(*packet);
                        if (!r.isOk()) ALOGE("scoDataReceived error");
                        break;
                    }
                    case HCI_PACKET_TYPE_ISO_DATA: {
                        if (cb11_local != nullptr) {
                            auto r = cb11_local->isoDataReceived(*packet);
                            if (!r.isOk()) ALOGE("isoDataReceived error");
                        } else {
                            ALOGW("RX ISO packet (%zu bytes) dropped: 1.0 client", packet->size());
                        }
                        break;
                    }
                    default:
                        ALOGW("Unexpected RX HCI packet type 0x%02x (%zu bytes)",
                              static_cast<unsigned>(type), packet->size());
                        break;
                }
            });

        if (!rc) {
            ALOGE("DataHandler::Init(TYPE_BT) returned false");
            auto ret = cb10->initializationComplete(V1_0::Status::INITIALIZATION_ERROR);
            if (!ret.isOk()) ALOGE("initializationComplete(ERR) failed");
        }
        return Void();
    }

    void sendDataToController(HciPacketType type, const V1_0::HciPacket& data) {
        if (!gQti.get || !gQti.send) {
            ALOGE("sendDataToController: QTI impl not loaded");
            return;
        }
        QtiDataHandler* dh = gQti.get();
        if (!dh) {
            ALOGE("sendDataToController: DataHandler::Get() is null (type=%u, len=%zu)",
                  static_cast<unsigned>(type), data.size());
            return;
        }
        gQti.send(dh, TYPE_BT, type, data.data(), data.size());
    }

    std::mutex cb_mutex_;
    sp<V1_0::IBluetoothHciCallbacks> cb_1_0_;
    sp<V1_1::IBluetoothHciCallbacks> cb_1_1_;
    sp<DeathRecipient> death_recipient_;
};

} // namespace

::android::sp<::android::hardware::bluetooth::V1_1::IBluetoothHci> createBluetoothHciV11() {
    return new BluetoothHciV11();
}
