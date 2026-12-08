// Metro: live departures from one station (several lines) from the TMB API.
// Big: minutes to the next train (orange: the one thing to act on). Right: its line and destination.
// Below: the next three trains. Minutes count down every second between fetches.
#include <cJSON.h>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include "i18n.h"
#include "platform.h"
#include "settings.h"
#include "theme.h"
#include "widgets.h"

using i18n::tr;
using theme::Text;

namespace {

struct Train {
  std::string line;   // "L3"
  uint32_t colour;    // official line colour, from the API
  std::string dest;   // "Trinitat Nova"
  int platform;       // codi_via
  int64_t arrives;    // ms, on the server's clock
};

enum class State { loading, no_key, offline, ok };

int64_t steady_ms() {
  using namespace std::chrono;
  return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

class Metro : public Widget {
 public:
  const char* id() const override { return "metro"; }
  int fetch_interval_s() const override { return 30; }

  void create(lv_obj_t* s) override {
    using namespace theme;
    label_ = Text(s, font_s(), text_muted, left, 96);
    big_ = Text(s, font_l(), theme::signal, left, 256);
    unit_ = Text(s, font_m(), text, left, 256);
    message_ = Text(s, font_m(), text_muted, left, 256);

    badge_ = theme::Badge(s, col8, 192);
    dest_ = Text(s, font_m(), text, col8, 192);
    platform_ = Text(s, font_s(), text_muted, col8, 256);

    for (int i = 0; i < 3; ++i) {
      int b = 352 + i * 64;
      rows_[i].line = divider(s, left, b - 48, right - left);
      rows_[i].badge = theme::Badge(s, left, b);
      rows_[i].dest = Text(s, font_m(), text, left, b);
      rows_[i].mins = Text(s, font_m(), text, right, b, Text::Align::Right);
    }
  }

  void update() override {
    label_.set(std::string("Metro · ") + settings().metro_name);

    State state;
    std::vector<Train> trains;
    int64_t server_now;
    {
      std::lock_guard<std::mutex> lock(mutex_);
      state = state_;
      trains = trains_;
      // The server's clock, moved on by the time since the response (avoids drift of our own clock).
      server_now = server_ts_ + (steady_ms() - received_at_);
    }
    trains.erase(std::remove_if(trains.begin(), trains.end(),
                                [&](const Train& t) { return t.arrives < server_now - 30000; }),
                 trains.end());

    bool ok = state == State::ok && !trains.empty();
    show_board(ok);
    if (!ok) {
      message_.set(state == State::no_key    ? tr("Falta la clau de TMB", "Falta la clave de TMB", "TMB key missing")
                   : state == State::offline ? tr("Sense connexió", "Sin conexión", "No connection")
                   : state == State::ok      ? tr("No hi ha trens", "No hay trenes", "No trains")
                                             : tr("Carregant", "Cargando", "Loading"));
      return;
    }

    auto mins = [&](const Train& t) { return std::max<int64_t>(0, (t.arrives - server_now) / 60000); };
    char b[16];

    const Train& next = trains[0];
    snprintf(b, sizeof b, "%02d", static_cast<int>(mins(next)));
    big_.set(b);
    unit_.move(big_.ink_right() + 16, 256);
    unit_.set("min");
    badge_.set(next.line, next.colour);
    dest_.move(theme::col8 + badge_.width() + 16, 192);
    dest_.max_width(theme::right - (theme::col8 + badge_.width() + 16));
    dest_.set(next.dest);
    std::string where = std::string(tr("Andana ", "Andén ", "Platform ")) + std::to_string(next.platform);
    if (mins(next) == 0) where += tr(" · surt ara", " · sale ahora", " · leaving now");
    platform_.set(where);

    for (int i = 0; i < 3; ++i) {
      Row& r = rows_[i];
      bool has = i + 1 < static_cast<int>(trains.size());
      r.badge.show(has);
      r.dest.show(has);
      r.mins.show(has);
      theme::visible(r.line, has);
      if (!has) continue;
      const Train& t = trains[i + 1];
      snprintf(b, sizeof b, "%02d min", static_cast<int>(mins(t)));
      r.badge.set(t.line, t.colour);
      int x = theme::left + r.badge.width() + 16;
      r.mins.set(b);
      r.dest.move(x, 352 + i * 64);
      r.dest.max_width(lv_obj_get_x(r.mins.obj()) - 32 - x);
      r.dest.set(t.dest);
    }
  }

  void fetch() override {
    std::string id = platform::secret("TMB_APP_ID"), key = platform::secret("TMB_APP_KEY");
    if (id.empty() || key.empty()) {
      set_state(State::no_key);
      return;
    }
    std::string list;
    for (int code : settings().metro_stations) list += (list.empty() ? "" : ",") + std::to_string(code);
    std::string url = "https://api.tmb.cat/v1/itransit/metro/estacions?estacions=" + list +
                      "&app_id=" + id + "&app_key=" + key;
    std::string body;
    long status = 0;
    if (!platform::http_get(url, body, &status) || status != 200) {
      set_state(State::offline);
      return;
    }
    cJSON* root = cJSON_Parse(body.c_str());
    if (!root) {
      set_state(State::offline);
      return;
    }
    // linies[] > estacions[] (one per platform and direction) > linies_trajectes[] > propers_trens[]
    std::vector<Train> trains;
    int64_t ts = static_cast<int64_t>(cJSON_GetNumberValue(cJSON_GetObjectItem(root, "timestamp")));
    const cJSON* line;
    cJSON_ArrayForEach(line, cJSON_GetObjectItem(root, "linies")) {
      const cJSON* stop;
      cJSON_ArrayForEach(stop, cJSON_GetObjectItem(line, "estacions")) {
        int via = static_cast<int>(cJSON_GetNumberValue(cJSON_GetObjectItem(stop, "codi_via")));
        const cJSON* route;
        cJSON_ArrayForEach(route, cJSON_GetObjectItem(stop, "linies_trajectes")) {
          const char* name = cJSON_GetStringValue(cJSON_GetObjectItem(route, "nom_linia"));
          const char* colour = cJSON_GetStringValue(cJSON_GetObjectItem(route, "color_linia"));
          const char* dest = cJSON_GetStringValue(cJSON_GetObjectItem(route, "desti_trajecte"));
          const cJSON* train;
          cJSON_ArrayForEach(train, cJSON_GetObjectItem(route, "propers_trens")) {
            Train t;
            t.line = name ? name : "";
            t.colour = colour ? static_cast<uint32_t>(strtoul(colour, nullptr, 16)) : theme::line;
            t.dest = dest ? dest : "";
            t.platform = via;
            t.arrives = static_cast<int64_t>(cJSON_GetNumberValue(cJSON_GetObjectItem(train, "temps_arribada")));
            trains.push_back(t);
          }
        }
      }
    }
    cJSON_Delete(root);
    std::sort(trains.begin(), trains.end(), [](const Train& a, const Train& b) { return a.arrives < b.arrives; });

    std::lock_guard<std::mutex> lock(mutex_);
    trains_ = std::move(trains);
    server_ts_ = ts;
    received_at_ = steady_ms();
    state_ = State::ok;
  }

 private:
  void set_state(State s) {
    std::lock_guard<std::mutex> lock(mutex_);
    // Keep showing the last good departures through a short network failure.
    if (s == State::offline && state_ == State::ok) return;
    state_ = s;
  }

  void show_board(bool on) {
    big_.show(on);
    unit_.show(on);
    badge_.show(on);
    dest_.show(on);
    platform_.show(on);
    message_.show(!on);
    if (!on)
      for (auto& r : rows_) {
        r.badge.show(false);
        r.dest.show(false);
        r.mins.show(false);
        theme::visible(r.line, false);
      }
  }

  struct Row {
    lv_obj_t* line = nullptr;
    theme::Badge badge;
    Text dest, mins;
  };
  Text label_, big_, unit_, message_, dest_, platform_;
  theme::Badge badge_;
  Row rows_[3];

  std::mutex mutex_;
  State state_ = State::loading;
  std::vector<Train> trains_;
  int64_t server_ts_ = 0;
  int64_t received_at_ = 0;
};

}  // namespace

std::unique_ptr<Widget> make_metro() { return std::make_unique<Metro>(); }
