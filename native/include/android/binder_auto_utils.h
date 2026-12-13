#pragma once
#include <android/binder_status.h>
#include <string>

namespace ndk {

class ScopedAStatus {
public:
    ScopedAStatus() : status_(AStatus_newOk()) {}
    explicit ScopedAStatus(AStatus* status) : status_(status) {}
    ~ScopedAStatus() { if (status_) AStatus_delete(status_); }

    ScopedAStatus(ScopedAStatus&& other) noexcept : status_(other.status_) {
        other.status_ = nullptr;
    }

    static ScopedAStatus ok() { return ScopedAStatus(AStatus_newOk()); }
    static ScopedAStatus fromExceptionCode(binder_exception_t code) {
        return ScopedAStatus(AStatus_fromExceptionCode(code));
    }
    static ScopedAStatus fromServiceSpecificError(int32_t err) {
        return ScopedAStatus(AStatus_fromServiceSpecificError(err));
    }

    bool isOk() const { return status_ && AStatus_isOk(status_); }
    AStatus* get() const { return status_; }

private:
    AStatus* status_ = nullptr;
};

}  // namespace ndk
