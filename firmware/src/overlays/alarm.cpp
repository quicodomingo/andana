// The alarm: setting it (press the knob on the clock) and ringing.
//
// Setting: the time is big; the field being changed is underlined in orange.
//   Turn changes the field, press moves to the next: hour, minute, repeat, snooze, on.
//   Pressing after the last field saves. Long press leaves without saving.
// Ringing: the time in orange (the one thing to act on), today's weather on the right.
//   Press stops it, turn snoozes it. It rings even in night mode.
#include <algorithm>
#include <cstdio>
#include <ctime>
#include "alarm.h"
#include "i18n.h"
#include "overlay.h"
#include "picto.h"
#include "platform.h"
#include "rows.h"
#include "settings.h"
#include "shell.h"
#include "weather.h"

using i18n::tr;
using theme::Text;

namespace {

std::string hhmm(int h, int m) {
  char b[8];
  snprintf(b, sizeof b, "%02d:%02d", h, m);
  return b;
}

const char* repeat_name(Repeat r) {
  switch (r) {
    case Repeat::weekdays: return tr("Dl–Dv", "Lu–Vi", "Mon–Fri");
    case Repeat::every_day: return tr("Cada dia", "Cada día", "Every day");
    default: return tr("Una vegada", "Una vez", "Once");
  }
}

// ---- Setting the alarm ----

class AlarmSet : public Overlay {
 public:
  enum Field { hour, minute, repeat, snooze, on, field_count };

  void create(lv_obj_t* s) override {
    using namespace theme;
    edit_ = settings();  // work on a copy, saved at the end
    label_ = Text(s, font_s(), text_muted, left, 96);
    time_ = Text(s, font_l(), text, left, 256);
    help_ = Text(s, font_s(), text_muted, left, 320);
    rows_.create(s, col8, right, 160, 3);
    rows_.select(-1);
    mark_ = underline(s);
    update();
  }

  void update() override {
    label_.set(tr("Alarma", "Alarma", "Alarm"));
    time_.set(hhmm(edit_.alarm_hour, edit_.alarm_minute));
    help_.set(tr("Gira per canviar · Prem per continuar", "Gira para cambiar · Pulsa para seguir",
                 "Turn to change · Press to continue"));
    rows_.set(0, tr("Repetir", "Repetir", "Repeat"), repeat_name(edit_.alarm_repeat));
    rows_.set(1, tr("Posposar", "Posponer", "Snooze"), std::to_string(edit_.snooze_min) + " min");
    rows_.set(2, tr("Activa", "Activa", "On"), edit_.alarm_on ? tr("Sí", "Sí", "Yes") : tr("No", "No", "No"));
    place_mark();
  }

  bool on_turn(int d) override {
    switch (field_) {
      case hour: edit_.alarm_hour = ((edit_.alarm_hour + d) % 24 + 24) % 24; break;
      case minute: edit_.alarm_minute = ((edit_.alarm_minute + d) % 60 + 60) % 60; break;
      case repeat: edit_.alarm_repeat = static_cast<Repeat>(((static_cast<int>(edit_.alarm_repeat) + d) % 3 + 3) % 3); break;
      case snooze: edit_.snooze_min = std::min(30, std::max(5, edit_.snooze_min + d * 5)); break;
      case on: edit_.alarm_on = !edit_.alarm_on; break;
    }
    update();
    return true;
  }

  bool on_press() override {
    if (++field_ < field_count) {
      update();
      return true;
    }
    Settings& cfg = settings();  // save
    cfg.alarm_on = edit_.alarm_on;
    cfg.alarm_hour = edit_.alarm_hour;
    cfg.alarm_minute = edit_.alarm_minute;
    cfg.alarm_repeat = edit_.alarm_repeat;
    cfg.snooze_min = edit_.snooze_min;
    alarm_clock::reset();
    return false;  // close
  }

  bool on_long_press() override { return false; }  // leave without saving

 private:
  // The orange mark: under the hour or minute digits, or the value of the list row being changed.
  void place_mark() {
    if (field_ <= minute) {
      rows_.edit(false);
      rows_.select(-1);
      int x0, x1;
      time_.ink_span(field_ == hour ? 0 : 3, field_ == hour ? 1 : 4, x0, x1);
      place_underline(mark_, x0, x1, 256);
      theme::visible(mark_, true);
    } else {
      theme::visible(mark_, false);
      rows_.select(field_ - repeat);
      rows_.edit(true);
    }
  }

  Settings edit_;
  int field_ = hour;
  Text label_, time_, help_;
  Rows rows_;
  lv_obj_t* mark_ = nullptr;
};

// ---- The alarm ringing ----

class AlarmRinging : public Overlay {
 public:
  void create(lv_obj_t* s) override {
    using namespace theme;
    label_ = Text(s, font_s(), text_muted, left, 96);
    time_ = Text(s, font_l(), theme::signal, left, 256);
    icon_ = picto::create(s, 96);
    lv_obj_set_pos(icon_, col8 - 10, 192 - cap_height(font_m()) / 2 - 48);
    temp_ = Text(s, font_m(), text, col8 + 96 - 10 + 24, 192);
    range_ = Text(s, font_s(), text_muted, col8, 256);
    divider(s, left, 600 - 40 - 64, right - left);
    help_ = Text(s, font_s(), text_muted, left, 544);
    platform::alarm_sound(true);
    update();
  }

  ~AlarmRinging() override { platform::alarm_sound(false); }

  void update() override {
    std::time_t now = std::time(nullptr);
    std::tm t{};
    localtime_r(&now, &t);
    label_.set(tr("Alarma · Bon dia", "Alarma · Buenos días", "Alarm · Good morning"));
    time_.set(hhmm(t.tm_hour, t.tm_min));
    help_.set(std::string(tr("Prem per aturar · Gira per posposar ", "Pulsa para parar · Gira para posponer ",
                             "Press to stop · Turn to snooze ")) +
              std::to_string(settings().snooze_min) + " min");
    weather::Now w = weather::latest();
    theme::visible(icon_, w.ok);
    temp_.show(w.ok);
    range_.show(w.ok);
    if (!w.ok) return;
    picto::set(icon_, picto::from_wmo(w.code, w.day), 96);
    temp_.set(weather::deg(w.temp));
    range_.set(std::string(tr("Màx ", "Máx ", "High ")) + weather::deg(w.max) + " · " + tr("Mín ", "Mín ", "Low ") +
               weather::deg(w.min));
  }

  bool on_turn(int) override {
    alarm_clock::snooze();
    return false;
  }
  bool on_press() override { return false; }  // stop
  bool on_long_press() override { return false; }
  int idle_close_s() const override { return 10 * 60; }  // stops by itself after 10 minutes

 private:
  Text label_, time_, temp_, range_, help_;
  lv_obj_t* icon_ = nullptr;
};

// ---- When to ring ----

int last_rung_minute = -1;  // minute of the day it last rang, so it rings once
std::time_t snooze_until = 0;

}  // namespace

namespace alarm_clock {

void tick() {
  if (shell::overlay_open()) return;
  Settings& cfg = settings();
  std::time_t now = std::time(nullptr);
  std::tm t{};
  localtime_r(&now, &t);
  int minute_of_day = t.tm_hour * 60 + t.tm_min;

  if (snooze_until && now >= snooze_until) {
    snooze_until = 0;
    shell::open(make_alarm_ringing());
    return;
  }
  if (!cfg.alarm_on || minute_of_day != cfg.alarm_hour * 60 + cfg.alarm_minute) return;
  if (minute_of_day == last_rung_minute) return;
  bool weekday = t.tm_wday >= 1 && t.tm_wday <= 5;
  if (cfg.alarm_repeat == Repeat::weekdays && !weekday) return;
  last_rung_minute = minute_of_day;
  if (cfg.alarm_repeat == Repeat::once) cfg.alarm_on = false;
  shell::open(make_alarm_ringing());
}

void snooze() { snooze_until = std::time(nullptr) + settings().snooze_min * 60; }

void reset() {
  last_rung_minute = -1;
  snooze_until = 0;
}

void ring_now() { shell::open(make_alarm_ringing()); }

}  // namespace alarm_clock

std::unique_ptr<Overlay> make_alarm_set() { return std::make_unique<AlarmSet>(); }
std::unique_ptr<Overlay> make_alarm_ringing() { return std::make_unique<AlarmRinging>(); }
