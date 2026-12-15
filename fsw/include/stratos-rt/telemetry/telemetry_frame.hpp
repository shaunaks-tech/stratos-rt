#pragma once
#include <cstdint>
#include <type_traits>

namespace stratos_rt::telemetry {

struct TelemetryFrame {
  uint64_t sequence = 0;
  int64_t timestamp_ns = 0;
  int64_t wakeup_jitter_ns = 0;
  int64_t exec_time_ns = 0;
  float pitch_rad = 0.0f;
  float pitch_rate = 0.0f;
  float actuator_cmd = 0.0f;
  uint32_t status_flags = 0; // bitmask for deadline miss;
};

} // namespace stratos_rt::telemetry
