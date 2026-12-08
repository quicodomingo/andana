// Weather from Open-Meteo (no key, CC BY 4.0). Shared by the clock and the alarm screen.
#pragma once
#include <string>
#include <vector>

namespace weather {

struct Hour {
  long t;  // unix time
  double temp;
  int code;  // WMO weather code
  bool day;
};

struct Now {
  bool ok = false;
  double temp = 0;
  int code = 0;
  bool day = true;
  double max = 0, min = 0;  // today
  std::vector<Hour> hours;  // today and tomorrow
};

void fetch();   // network thread
Now latest();   // any thread: the last good data

std::string deg(double v);  // "12°"

}  // namespace weather
