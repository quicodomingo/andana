// User settings. For now, fixed defaults; from Phase 3 they come from the settings site (stored in NVS).
#pragma once
#include <string>
#include <vector>

enum class Repeat { weekdays, every_day, once };

struct Settings {
  // Place, for the clock label and the weather
  std::string city = "Barcelona";
  double latitude = 41.39;
  double longitude = 2.17;
  std::string timezone = "Europe/Madrid";

  // Metro: station codes from TMB (transit/linies/metro/<n>/estacions). Paral·lel: L3 = 323, L2 = 210.
  std::string metro_name = "Paral·lel";
  std::vector<int> metro_stations = {323, 210};

  // Screen
  int brightness = 70;      // percent
  int night_from = 22;      // night mode: dim from this hour...
  int night_to = 7;         // ...to this hour

  // Alarm, shown under the date on the clock. Press the knob on the clock to set it.
  bool alarm_on = true;
  int alarm_hour = 7;
  int alarm_minute = 0;
  Repeat alarm_repeat = Repeat::weekdays;
  int snooze_min = 10;
};

Settings& settings();
