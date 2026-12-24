#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

#include <utils/RefBase.h>
#include <utils/Errors.h>

namespace android {
namespace hardware {

class hidl_string;
class hidl_handle;

template <typename T, size_t SIZE, size_t ...Sizes>
class hidl_array {
public:
    T mBuffer[1];
};

template <typename T>
class hidl_vec {
public:
    hidl_vec() : mBuffer(nullptr), mSize(0), mOwnsBuffer(false) {}
    const T* data() const { return mBuffer; }
    T* data() { return mBuffer; }
    size_t size() const { return mSize; }

private:
    T* mBuffer;
    uint32_t mSize;
    bool mOwnsBuffer;
};

class Status {
public:
    enum Exception {
        EX_NONE = 0,
    };
    Status() : mException(EX_NONE), mErrorCode(0) {}
    bool isOk() const { return mException == EX_NONE; }
    int32_t exceptionCode() const { return mException; }
    int32_t transactionError() const { return mErrorCode; }
    const char* exceptionMessage() const { return mMessage.c_str(); }

private:
    int32_t mException;
    int32_t mErrorCode;
    std::string mMessage;
};

namespace details {
class return_status {
public:
    return_status() : mStatus(), mCheckedStatus(false) {}
    return_status(return_status&& other) noexcept
        : mStatus(std::move(other.mStatus)), mCheckedStatus(other.mCheckedStatus) {
        other.mCheckedStatus = true;
    }
    return_status& operator=(return_status&& other);
    ~return_status();

    bool isOk() const {
        mCheckedStatus = true;
        return mStatus.isOk();
    }
    bool isDeadObject() const {
        mCheckedStatus = true;
        return !mStatus.isOk() && mStatus.transactionError() == -32;
    }
    const char* description() const {
        mCheckedStatus = true;
        return mStatus.exceptionMessage();
    }

    void assertOk() const;
    void onValueRetrieval() const;
    void onIgnored() const;

private:
    Status mStatus;
    mutable bool mCheckedStatus;
};
} // namespace details

template <typename T>
class Return : public details::return_status {
public:
    Return() : details::return_status(), mVal{} {}
    Return(T v) : details::return_status(), mVal(v) {}
    operator T() const {
        onValueRetrieval();
        return mVal;
    }
private:
    T mVal;
};

template <>
class Return<void> : public details::return_status {
public:
    Return() : details::return_status() {}
};

inline Return<void> Void() { return Return<void>(); }

} // namespace hardware

namespace hidl {
namespace base {
namespace V1_0 {
struct DebugInfo;
class IBase;
} // namespace V1_0
} // namespace base
} // namespace hidl

namespace hardware {

struct hidl_death_recipient : virtual public ::android::RefBase {
    virtual void serviceDied(uint64_t cookie,
                             const ::android::wp<::android::hidl::base::V1_0::IBase>& who) = 0;
};

class ProcessState : public virtual ::android::RefBase {
public:
    static ::android::sp<ProcessState> initWithMmapSize(size_t mmapSize);
};

void configureRpcThreadpool(size_t maxThreads, bool callerWillJoin);
void joinRpcThreadpool();
::android::status_t registerPassthroughServiceImplementation(
    const std::string& interfaceName,
    const std::string& expectInterfaceName,
    const std::string& serviceName = "default");

} // namespace hardware

namespace hidl {
namespace base {
namespace V1_0 {

class IBase : virtual public ::android::RefBase {
public:
    using interfaceChain_cb = std::function<void(const ::android::hardware::hidl_vec<::android::hardware::hidl_string>&)>;
    using interfaceDescriptor_cb = std::function<void(const ::android::hardware::hidl_string&)>;
    using getHashChain_cb = std::function<void(const ::android::hardware::hidl_vec<::android::hardware::hidl_array<uint8_t, 32>>&)>;
    using getDebugInfo_cb = std::function<void(const DebugInfo&)>;

    static const char* descriptor;

    virtual bool isRemote() const { return false; }
    virtual ::android::hardware::Return<void> interfaceChain(interfaceChain_cb _hidl_cb);
    virtual ::android::hardware::Return<void> debug(const ::android::hardware::hidl_handle& fd,
                                                    const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options);
    virtual ::android::hardware::Return<void> interfaceDescriptor(interfaceDescriptor_cb _hidl_cb);
    virtual ::android::hardware::Return<void> getHashChain(getHashChain_cb _hidl_cb);
    virtual ::android::hardware::Return<void> setHALInstrumentation();
    virtual ::android::hardware::Return<bool> linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie);
    virtual ::android::hardware::Return<void> ping();
    virtual ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb);
    virtual ::android::hardware::Return<void> notifySyspropsChanged();
    virtual ::android::hardware::Return<bool> unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient);
    virtual ~IBase() = default;
};

} // namespace V1_0
} // namespace base
} // namespace hidl

namespace hardware {
namespace bluetooth {
namespace V1_0 {

enum class Status : uint32_t {
    SUCCESS = 0,
    TRANSPORT_ERROR = 1,
    INITIALIZATION_ERROR = 2,
    UNKNOWN = 3,
};

using HciPacket = ::android::hardware::hidl_vec<uint8_t>;

struct IBluetoothHciCallbacks : public ::android::hidl::base::V1_0::IBase {
    static const char* descriptor;

    ::android::hardware::Return<void> interfaceChain(interfaceChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> debug(const ::android::hardware::hidl_handle& fd,
                                            const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options) override;
    ::android::hardware::Return<void> interfaceDescriptor(interfaceDescriptor_cb _hidl_cb) override;
    ::android::hardware::Return<void> getHashChain(getHashChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> setHALInstrumentation() override;
    ::android::hardware::Return<bool> linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie) override;
    ::android::hardware::Return<void> ping() override;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb) override;
    ::android::hardware::Return<void> notifySyspropsChanged() override;
    ::android::hardware::Return<bool> unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient) override;
    ~IBluetoothHciCallbacks() override = default;

    virtual ::android::hardware::Return<void> initializationComplete(Status status) = 0;
    virtual ::android::hardware::Return<void> hciEventReceived(const HciPacket& event) = 0;
    virtual ::android::hardware::Return<void> aclDataReceived(const HciPacket& data) = 0;
    virtual ::android::hardware::Return<void> scoDataReceived(const HciPacket& data) = 0;
};

struct IBluetoothHci : public ::android::hidl::base::V1_0::IBase {
    static const char* descriptor;

    ::android::hardware::Return<void> interfaceChain(interfaceChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> debug(const ::android::hardware::hidl_handle& fd,
                                            const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options) override;
    ::android::hardware::Return<void> interfaceDescriptor(interfaceDescriptor_cb _hidl_cb) override;
    ::android::hardware::Return<void> getHashChain(getHashChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> setHALInstrumentation() override;
    ::android::hardware::Return<bool> linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie) override;
    ::android::hardware::Return<void> ping() override;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb) override;
    ::android::hardware::Return<void> notifySyspropsChanged() override;
    ::android::hardware::Return<bool> unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient) override;
    ~IBluetoothHci() override = default;

    virtual ::android::hardware::Return<void> initialize(const ::android::sp<IBluetoothHciCallbacks>& callback) = 0;
    virtual ::android::hardware::Return<void> sendHciCommand(const HciPacket& command) = 0;
    virtual ::android::hardware::Return<void> sendAclData(const HciPacket& data) = 0;
    virtual ::android::hardware::Return<void> sendScoData(const HciPacket& data) = 0;
    virtual ::android::hardware::Return<void> close() = 0;
};

} // namespace V1_0

namespace V1_1 {

struct IBluetoothHciCallbacks : public ::android::hardware::bluetooth::V1_0::IBluetoothHciCallbacks {
    static const char* descriptor;

    ::android::hardware::Return<void> interfaceChain(interfaceChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> debug(const ::android::hardware::hidl_handle& fd,
                                            const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options) override;
    ::android::hardware::Return<void> interfaceDescriptor(interfaceDescriptor_cb _hidl_cb) override;
    ::android::hardware::Return<void> getHashChain(getHashChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> setHALInstrumentation() override;
    ::android::hardware::Return<bool> linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie) override;
    ::android::hardware::Return<void> ping() override;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb) override;
    ::android::hardware::Return<void> notifySyspropsChanged() override;
    ::android::hardware::Return<bool> unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient) override;
    ~IBluetoothHciCallbacks() override = default;

    virtual ::android::hardware::Return<void> isoDataReceived(const ::android::hardware::bluetooth::V1_0::HciPacket& data) = 0;
};

struct IBluetoothHci : public ::android::hardware::bluetooth::V1_0::IBluetoothHci {
    static const char* descriptor;

    ::android::hardware::Return<void> interfaceChain(interfaceChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> debug(const ::android::hardware::hidl_handle& fd,
                                            const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options) override;
    ::android::hardware::Return<void> interfaceDescriptor(interfaceDescriptor_cb _hidl_cb) override;
    ::android::hardware::Return<void> getHashChain(getHashChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> setHALInstrumentation() override;
    ::android::hardware::Return<bool> linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie) override;
    ::android::hardware::Return<void> ping() override;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb) override;
    ::android::hardware::Return<void> notifySyspropsChanged() override;
    ::android::hardware::Return<bool> unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient) override;
    ~IBluetoothHci() override = default;

    virtual ::android::hardware::Return<void> initialize_1_1(const ::android::sp<IBluetoothHciCallbacks>& callback) = 0;
    virtual ::android::hardware::Return<void> sendIsoData(const ::android::hardware::bluetooth::V1_0::HciPacket& data) = 0;

    ::android::status_t registerAsService(const std::string& serviceName = "default");
};

} // namespace V1_1
} // namespace bluetooth
} // namespace hardware
} // namespace android
