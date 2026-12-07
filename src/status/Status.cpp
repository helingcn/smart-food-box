#include "Status.h"
#include "config.h"

BoxStatus evaluateStatus(const Reading &r) {
  if (r.temperatureC > TEMP_CRITICAL_C) {
    return BoxStatus::Critical;
  }
  if (r.temperatureC > TEMP_WARNING_C ||
      r.temperatureC < TEMP_MIN_C ||
      r.humidityPct < HUMIDITY_MIN_PCT ||
      r.humidityPct > HUMIDITY_MAX_PCT) {
    return BoxStatus::Warning;
  }
  return BoxStatus::Normal;
}

const char *statusToString(BoxStatus s) {
  switch (s) {
    case BoxStatus::Normal:   return "NORMAL";
    case BoxStatus::Warning:  return "WARNING";
    case BoxStatus::Critical: return "CRITICAL";
  }
  return "UNKNOWN";
}
