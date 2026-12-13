#pragma once
#include <android/log.h>
#include <sstream>

namespace android::base {

class LogMessage {
public:
    LogMessage(const char* file, unsigned int line, int severity)
        : file_(file), line_(line), severity_(severity) {}
    ~LogMessage() {
        __android_log_print(severity_, "AxionFx", "%s:%u: %s", file_, line_, stream_.str().c_str());
    }
    std::ostream& stream() { return stream_; }
private:
    const char* file_;
    unsigned int line_;
    int severity_;
    std::ostringstream stream_;
};

}  // namespace android::base

#define LOG_SEVERITY_VERBOSE ANDROID_LOG_VERBOSE
#define LOG_SEVERITY_DEBUG   ANDROID_LOG_DEBUG
#define LOG_SEVERITY_INFO    ANDROID_LOG_INFO
#define LOG_SEVERITY_WARNING ANDROID_LOG_WARN
#define LOG_SEVERITY_ERROR   ANDROID_LOG_ERROR
#define LOG_SEVERITY_FATAL   ANDROID_LOG_FATAL

#define LOG(severity) ::android::base::LogMessage(__FILE__, __LINE__, LOG_SEVERITY_##severity).stream()
#define PLOG(severity) LOG(severity)
