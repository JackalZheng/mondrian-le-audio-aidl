#include <android-base/logging.h>
#include <android-base/properties.h>
#include <android/log.h>
#include <cutils/properties.h>
#include <utils/SystemClock.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sstream>

namespace android {
int64_t elapsedRealtimeNano() {
  struct timespec ts {};
  clock_gettime(CLOCK_BOOTTIME, &ts);
  return static_cast<int64_t>(ts.tv_sec) * 1000000000LL + ts.tv_nsec;
}
int64_t elapsedRealtime() {
  return elapsedRealtimeNano() / 1000000LL;
}
int64_t uptimeMillis() {
  struct timespec ts {};
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return static_cast<int64_t>(ts.tv_sec) * 1000LL + ts.tv_nsec / 1000000LL;
}

namespace base {

static int toAndroidPrio(LogSeverity severity) {
  switch (severity) {
    case VERBOSE: return ANDROID_LOG_VERBOSE;
    case DEBUG: return ANDROID_LOG_DEBUG;
    case INFO: return ANDROID_LOG_INFO;
    case WARNING: return ANDROID_LOG_WARN;
    case ERROR: return ANDROID_LOG_ERROR;
    case FATAL_WITHOUT_ABORT:
    case FATAL: return ANDROID_LOG_FATAL;
  }
  return ANDROID_LOG_INFO;
}

class LogMessageData {
 public:
  LogMessageData(const char* file, unsigned int line, LogSeverity severity, const char* tag, int error)
      : file_(file), line_(line), severity_(severity), tag_(tag ? tag : "BtAudioAIDL"), error_(error) {}
  std::ostringstream& GetBuffer() { return buffer_; }
  const char* GetFile() const { return file_; }
  unsigned int GetLineNumber() const { return line_; }
  LogSeverity GetSeverity() const { return severity_; }
  const char* GetTag() const { return tag_; }
  int GetError() const { return error_; }
 private:
  std::ostringstream buffer_;
  const char* file_;
  unsigned int line_;
  LogSeverity severity_;
  const char* tag_;
  int error_;
};

LogMessage::LogMessage(const char* file, unsigned int line, LogId /*id*/, LogSeverity severity, const char* tag, int error)
    : data_(new LogMessageData(file, line, severity, tag, error)) {}

LogMessage::LogMessage(const char* file, unsigned int line, LogSeverity severity, const char* tag, int error)
    : data_(new LogMessageData(file, line, severity, tag, error)) {}

LogMessage::~LogMessage() {
  if (data_->GetError() != -1) {
    data_->GetBuffer() << ": " << strerror(data_->GetError());
  }
  std::string msg = data_->GetBuffer().str();
  __android_log_write(toAndroidPrio(data_->GetSeverity()), data_->GetTag(), msg.c_str());
  if (data_->GetSeverity() == FATAL) {
    abort();
  }
}

std::ostream& LogMessage::stream() {
  return data_->GetBuffer();
}

void LogMessage::LogLine(const char* file, unsigned int line, LogSeverity severity, const char* tag, const char* message) {
  (void)file;
  (void)line;
  __android_log_write(toAndroidPrio(severity), tag ? tag : "BtAudioAIDL", message ? message : "");
  if (severity == FATAL) abort();
}

LogSeverity GetMinimumLogSeverity() { return INFO; }
bool ShouldLog(LogSeverity severity, const char* /*tag*/) {
  return severity >= INFO;
}
LogSeverity SetMinimumLogSeverity(LogSeverity new_severity) { return new_severity; }
std::string GetDefaultTag() { return "BtAudioAIDL"; }
void SetDefaultTag(const std::string& /*tag*/) {}

std::string GetProperty(const std::string& key, const std::string& default_value) {
  char buf[PROPERTY_VALUE_MAX] = {0};
  int len = property_get(key.c_str(), buf, "");
  if (len <= 0) return default_value;
  return std::string(buf, len);
}

bool GetBoolProperty(const std::string& key, bool default_value) {
  return property_get_bool(key.c_str(), default_value ? 1 : 0) != 0;
}

} // namespace base
} // namespace android

extern "C" void downmix_to_mono_i16_from_stereo_i16(int16_t* dst, const int16_t* src, size_t count) {
  for (size_t i = 0; i < count; ++i) {
    dst[i] = static_cast<int16_t>((static_cast<int32_t>(src[2 * i]) + static_cast<int32_t>(src[2 * i + 1])) / 2);
  }
}

extern "C" int posix_strerror_r(int errnum, char* buf, size_t buflen) {
  if (buf != nullptr && buflen > 0) { snprintf(buf, buflen, "%s", strerror(errnum)); } return 0;
}
