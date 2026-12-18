#pragma once

#include <cstdint>
#include <type_traits>

namespace stratos_rt::telemetry {

namespace status_flags {
inline constexpr std::uint32_t kNone              = 0u;
inline constexpr std::uint32_t kDeadlineMiss      = 1u << 0;
inline constexpr std::uint32_t kWakeupJitterWarn  = 1u << 1;
inline constexpr std::uint32_t kSensorFault       = 1u << 2;
inline constexpr std::uint32_t kActuatorSaturated = 1u << 3;
inline constexpr std::uint32_t kSafeMode          = 1u << 4;
}  // namespace status_flags

struct TelemetryFrame {
  std::uint64_t sequence = 0;
  std::int64_t timestamp_ns = 0;
  std::int64_t wakeup_jitter_ns = 0;
  std::int64_t exec_time_ns = 0;
  float pitch_rad = 0.0f;
  float pitch_rate = 0.0f;
  float actuator_cmd = 0.0f;
  std::uint32_t status_flags = status_flags::kNone;

  [[nodiscard]] constexpr bool has_flag(std::uint32_t flag) const noexcept {
    return (status_flags & flag) == flag;
  }
};

static_assert(std::is_trivially_copyable_v<TelemetryFrame>,
              "TelemetryFrame must be trivially copyable for lock-free handoff");
static_assert(std::is_standard_layout_v<TelemetryFrame>,
              "TelemetryFrame must have standard layout for deterministic binary layout");
static_assert(sizeof(TelemetryFrame) == 48,
              "TelemetryFrame must remain tightly packed (48 bytes, zero padding)");
static_assert(alignof(TelemetryFrame) == 8,
              "TelemetryFrame alignment must be 8 bytes");

}  // namespace stratos_rt::telemetry
