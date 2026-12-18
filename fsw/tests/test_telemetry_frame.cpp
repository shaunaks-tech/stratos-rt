#include "stratos-rt/telemetry/telemetry_frame.hpp"

#include <array>
#include <cstddef>
#include <cstring>
#include <iostream>

namespace {

using stratos_rt::telemetry::TelemetryFrame;
namespace status_flags = stratos_rt::telemetry::status_flags;

// Verify zero-padding deterministic field offsets at compile time.
static_assert(offsetof(TelemetryFrame, sequence) == 0);
static_assert(offsetof(TelemetryFrame, timestamp_ns) == 8);
static_assert(offsetof(TelemetryFrame, wakeup_jitter_ns) == 16);
static_assert(offsetof(TelemetryFrame, exec_time_ns) == 24);
static_assert(offsetof(TelemetryFrame, pitch_rad) == 32);
static_assert(offsetof(TelemetryFrame, pitch_rate) == 36);
static_assert(offsetof(TelemetryFrame, actuator_cmd) == 40);
static_assert(offsetof(TelemetryFrame, status_flags) == 44);

bool check(bool condition, const char* expr, int line) {
  if (!condition) {
    std::cerr << "FAIL (" << __FILE__ << ":" << line << "): " << expr << '\n';
    return false;
  }
  return true;
}

#define CHECK(expr)               \
  do {                            \
    if (!check((expr), #expr, __LINE__)) { \
      return 1;                   \
    }                             \
  } while (false)

}  // namespace

int main() {
  // 1. Default initialization
  const TelemetryFrame default_frame{};
  CHECK(default_frame.sequence == 0u);
  CHECK(default_frame.timestamp_ns == 0);
  CHECK(default_frame.wakeup_jitter_ns == 0);
  CHECK(default_frame.exec_time_ns == 0);
  CHECK(default_frame.pitch_rad == 0.0f);
  CHECK(default_frame.pitch_rate == 0.0f);
  CHECK(default_frame.actuator_cmd == 0.0f);
  CHECK(default_frame.status_flags == status_flags::kNone);
  CHECK(!default_frame.has_flag(status_flags::kDeadlineMiss));

  // 2. Status flag bitmask helpers
  TelemetryFrame frame{};
  frame.sequence = 42u;
  frame.timestamp_ns = 1'000'000'000;
  frame.wakeup_jitter_ns = 12'500;
  frame.exec_time_ns = 450'000;
  frame.pitch_rad = 0.125f;
  frame.pitch_rate = -0.05f;
  frame.actuator_cmd = 0.75f;
  frame.status_flags = status_flags::kDeadlineMiss | status_flags::kActuatorSaturated;

  CHECK(frame.has_flag(status_flags::kDeadlineMiss));
  CHECK(frame.has_flag(status_flags::kActuatorSaturated));
  CHECK(frame.has_flag(status_flags::kDeadlineMiss | status_flags::kActuatorSaturated));
  CHECK(!frame.has_flag(status_flags::kSensorFault));
  CHECK(!frame.has_flag(status_flags::kSafeMode));
  CHECK(!frame.has_flag(status_flags::kDeadlineMiss | status_flags::kSafeMode));

  // 3. Trivially-copyable byte round-trip (as used across ring buffers / shm)
  std::array<std::byte, sizeof(TelemetryFrame)> raw{};
  std::memcpy(raw.data(), &frame, sizeof(TelemetryFrame));

  TelemetryFrame decoded{};
  std::memcpy(&decoded, raw.data(), sizeof(TelemetryFrame));

  CHECK(decoded.sequence == frame.sequence);
  CHECK(decoded.timestamp_ns == frame.timestamp_ns);
  CHECK(decoded.wakeup_jitter_ns == frame.wakeup_jitter_ns);
  CHECK(decoded.exec_time_ns == frame.exec_time_ns);
  CHECK(decoded.pitch_rad == frame.pitch_rad);
  CHECK(decoded.pitch_rate == frame.pitch_rate);
  CHECK(decoded.actuator_cmd == frame.actuator_cmd);
  CHECK(decoded.status_flags == frame.status_flags);

  return 0;
}
