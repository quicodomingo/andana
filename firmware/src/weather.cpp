#include "weather.h"
#include <cJSON.h>
#include <cmath>
#include <cstdio>
#include <mutex>
#include "platform.h"
#include "settings.h"

namespace weather {
namespace {
std::mutex mutex;
Now last;

double num(const cJSON* obj, const char* key) { return cJSON_GetNumberValue(cJSON_GetObjectItem(obj, key)); }
double at(const cJSON* obj, const char* key, int i) {
  return cJSON_GetNumberValue(cJSON_GetArrayItem(cJSON_GetObjectItem(obj, key), i));
}
}  // namespace

std::string deg(double v) {
  char b[16];
  snprintf(b, sizeof b, "%d°", static_cast<int>(std::lround(v)));
  return b;
}

void fetch() {
  const Settings& cfg = settings();
  char url[512];
  snprintf(url, sizeof url,
           "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
           "&current=temperature_2m,weather_code,is_day&hourly=temperature_2m,weather_code,is_day"
           "&daily=temperature_2m_max,temperature_2m_min&timezone=%s&forecast_days=2&timeformat=unixtime",
           cfg.latitude, cfg.longitude, cfg.timezone.c_str());
  std::string body;
  long status = 0;
  if (!platform::http_get(url, body, &status) || status != 200) return;  // keep the last good data

  cJSON* root = cJSON_Parse(body.c_str());
  if (!root) return;
  Now w;
  const cJSON* cur = cJSON_GetObjectItem(root, "current");
  const cJSON* hourly = cJSON_GetObjectItem(root, "hourly");
  const cJSON* daily = cJSON_GetObjectItem(root, "daily");
  if (cur && hourly && daily) {
    w.temp = num(cur, "temperature_2m");
    w.code = static_cast<int>(num(cur, "weather_code"));
    w.day = num(cur, "is_day") != 0;
    w.max = at(daily, "temperature_2m_max", 0);
    w.min = at(daily, "temperature_2m_min", 0);
    int n = cJSON_GetArraySize(cJSON_GetObjectItem(hourly, "time"));
    for (int i = 0; i < n; ++i)
      w.hours.push_back({static_cast<long>(at(hourly, "time", i)), at(hourly, "temperature_2m", i),
                         static_cast<int>(at(hourly, "weather_code", i)), at(hourly, "is_day", i) != 0});
    w.ok = !std::isnan(w.temp);
  }
  cJSON_Delete(root);
  if (!w.ok) return;
  std::lock_guard<std::mutex> lock(mutex);
  last = std::move(w);
}

Now latest() {
  std::lock_guard<std::mutex> lock(mutex);
  return last;
}

}  // namespace weather
