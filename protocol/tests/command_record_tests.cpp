#include "command_record.h"
#include <cstdlib>
#include <iostream>
using namespace esphome::norman_rf_monitor;
void check(bool value, const char *message) {
  if (!value) { std::cerr << message << '\n'; std::exit(1); }
}
int main() {
  CommandRecord record;
  check(record.sequence() == 0 && record.completed_sequence() == 0 && record.request_id().empty() &&
        record.result() == "none_since_boot", "boot claims no command");

  record.accepted("a1");
  check(record.sequence() == 1 && record.request_id() == "a1", "accepted command is named");
  check(record.completed_sequence() == 0 && record.result() == "command_active", "acceptance is not completion");
  record.completed("complete_not_acknowledged");
  check(record.completed_sequence() == 1 && record.request_id() == "a1" &&
        record.result() == "complete_not_acknowledged", "completion keeps the command's name");

  // Another client's command, or a button, without an ID takes the next number.
  record.accepted("");
  check(record.sequence() == 2 && record.request_id().empty(), "an unnamed command never keeps the last ID");
  record.completed("complete_not_acknowledged");
  check(record.completed_sequence() == 2 && record.request_id().empty(), "nor when it completes");

  record.accepted("b2");
  record.completed("radio_tx_failed");
  check(record.sequence() == 3 && record.completed_sequence() == 3 && record.request_id() == "b2" &&
        record.result() == "radio_tx_failed", "a failed burst stays with its own ID");

  check(valid_request_id("0") && valid_request_id("9f86d081884c7d65") &&
        valid_request_id(std::string(kMaxRequestIdLength, 'z')), "short names accepted");
  check(!valid_request_id("") && !valid_request_id(std::string(kMaxRequestIdLength + 1, 'z')), "length is bounded");
  for (const char *id : {"A1", "a-1", "a 1", "a\"1", "\xc3\xa9"})
    check(!valid_request_id(id), "only lower-case letters and digits");
}
