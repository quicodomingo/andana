// Clock and weather: the first widget and the idle screen.
// Left: city, the time (big), the date, the next alarm. Right: weather now, today's range, next 3 hours.
// Press the knob here to set the alarm.
#include <cstdio>
#include <ctime>
#include "i18n.h"
#include "overlay.h"
#include "picto.h"
#include "settings.h"
#include "shell.h"
#include "theme.h"
#include "weather.h"
#include "widgets.h"

using i18n::tr;
using theme::Text;

// "Alarma 07:00 · Feiners". Shared with the alarm screens.
std::string alarm_summary() {
  const Settings& cfg = settings();
  char a[96];
  const char* rep = cfg.alarm_repeat == Repeat::weekdays    ? tr("Feiners", "Laborables", "Weekdays")
                    : cfg.alarm_repeat == Repeat::every_day ? tr("Cada dia", "Cada día", "Every day")
                                                            : tr("Una vegada", "Una vez", "Once");
  snprintf(a, sizeof a, "%s %02d:%02d · %s", tr("Alarma", "Alarma", "Alarm"), cfg.alarm_hour, cfg.alarm_minute, rep);
  return a;
}

namespace {

class Clock : public Widget {
 public:
  const char* id() const override { return "clock"; }
  int fetch_interval_s() const override { return 15 * 60; }
  void fetch() override { weather::fetch(); }

  void create(lv_obj_t* s) override {
    using namespace theme;
    // Left column
    city_ = Text(s, font_s(), text_muted, left, 96);
    time_ = Text(s, font_l(), text, left, 256);
    date_ = Text(s, font_m(), text, left, 320);
    alarm_ = Text(s, font_s(), text_muted, left, 384);

    // Right column: hangs from the cap top of the big number.
    // The sun's rays start 10 px inside the 96 px box: shift so the ink sits on the column.
    now_icon_ = picto::create(s, 96);
    lv_obj_set_pos(now_icon_, col8 - 10, 192 - cap_height(font_m()) / 2 - 48);
    now_temp_ = Text(s, font_m(), text, col8 + 96 - 10 + 24, 192);
    range_ = Text(s, font_s(), text_muted, col8, 256);
    for (int i = 0; i < 3; ++i) {
      int b = 320 + i * 64;
      rows_[i].line = divider(s, col8, b - 40, right - col8);
      rows_[i].hour = Text(s, font_s(), text, col8, b);
      rows_[i].icon = picto::create(s, 40);
      lv_obj_set_pos(rows_[i].icon, col8 + 72 + 24, b - cap_height(font_s()) / 2 - 20);
      rows_[i].temp = Text(s, font_s(), text, col8 + 72 + 24 + 40 + 24, b);
    }
  }

  void update() override {
    const Settings& cfg = settings();
    std::time_t now = std::time(nullptr);
    std::tm t{};
    localtime_r(&now, &t);

    char hm[8];
    snprintf(hm, sizeof hm, "%02d:%02d", t.tm_hour, t.tm_min);
    city_.set(cfg.city);
    time_.set(hm);
    date_.set(i18n::long_date(t.tm_wday, t.tm_mday, t.tm_mon));
    alarm_.set(alarm_summary());
    alarm_.show(cfg.alarm_on);

    weather::Now w = weather::latest();
    show_weather(w.ok);
    if (!w.ok) return;
    picto::set(now_icon_, picto::from_wmo(w.code, w.day), 96);
    now_temp_.set(weather::deg(w.temp));
    range_.set(std::string(tr("Màx ", "Máx ", "High ")) + weather::deg(w.max) + " · " + tr("Mín ", "Mín ", "Low ") +
               weather::deg(w.min));

    // The next three whole hours
    int shown = 0;
    for (const weather::Hour& h : w.hours) {
      if (h.t <= now || shown == 3) continue;
      std::time_t ht = h.t;
      std::tm hl{};
      localtime_r(&ht, &hl);
      char hh[8];
      snprintf(hh, sizeof hh, "%02d:00", hl.tm_hour);
      rows_[shown].hour.set(hh);
      picto::set(rows_[shown].icon, picto::from_wmo(h.code, h.day), 40);
      rows_[shown].temp.set(weather::deg(h.temp));
      ++shown;
    }
  }

  bool on_press() override {
    shell::open(make_alarm_set());
    return true;
  }

 private:
  void show_weather(bool on) {
    theme::visible(now_icon_, on);
    now_temp_.show(on);
    range_.show(on);
    for (auto& r : rows_) {
      theme::visible(r.line, on);
      r.hour.show(on);
      theme::visible(r.icon, on);
      r.temp.show(on);
    }
  }

  struct Row {
    Text hour, temp;
    lv_obj_t* icon = nullptr;
    lv_obj_t* line = nullptr;
  };
  Text city_, time_, date_, alarm_, now_temp_, range_;
  lv_obj_t* now_icon_ = nullptr;
  Row rows_[3];
};

}  // namespace

std::unique_ptr<Widget> make_clock() { return std::make_unique<Clock>(); }
