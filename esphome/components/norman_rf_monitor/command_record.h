#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>

namespace esphome::norman_rf_monitor {

inline constexpr size_t kMaxRequestIdLength = 32;

// A caller's own name for one command: 1-32 lower-case letters and digits.
inline bool valid_request_id(const std::string &id) {
  return !id.empty() && id.size() <= kMaxRequestIdLength &&
         std::all_of(id.begin(), id.end(), [](char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z'); });
}

// The last accepted direct command and how its original burst ended. Automatic
// and manual repeats never change it, and a reboot clears it. A sequence number
// alone can't tell HA whose command ran, because every client's command takes
// the next one, so the caller's request ID is kept with it.
class CommandRecord {
 public:
  // request_id is empty for a command sent without one.
  void accepted(const std::string &request_id) {
    ++sequence_;
    request_id_ = request_id;
    result_ = "command_active";
  }
  void completed(const char *result) {
    completed_sequence_ = sequence_;
    result_ = result;
  }
  uint32_t sequence() const { return sequence_; }
  uint32_t completed_sequence() const { return completed_sequence_; }
  const std::string &request_id() const { return request_id_; }
  const std::string &result() const { return result_; }

 private:
  uint32_t sequence_{0};
  uint32_t completed_sequence_{0};
  std::string request_id_;
  std::string result_{"none_since_boot"};
};

}  // namespace esphome::norman_rf_monitor
