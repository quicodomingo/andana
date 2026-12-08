#include "shell.h"
#include <atomic>
#include <chrono>
#include <thread>
#include "alarm.h"
#include "overlay.h"
#include "platform.h"
#include "theme.h"

LV_FONT_DECLARE(andana_wordmark)

namespace shell {
namespace {

struct Slot {
  std::unique_ptr<Widget> widget;
  lv_obj_t* screen = nullptr;
  lv_obj_t* dot = nullptr;
};

std::vector<Slot> slots;
int current = 0;
lv_obj_t* root = nullptr;
std::atomic<bool> running{false};

std::unique_ptr<Overlay> overlay;
lv_obj_t* overlay_screen = nullptr;
uint32_t last_input = 0;
bool booting = false;

void set_dot(lv_obj_t* dot, bool on) {
  lv_obj_set_style_bg_color(dot, lv_color_hex(on ? theme::signal : theme::idle), 0);
}

int dot_count() { return std::min<int>(static_cast<int>(slots.size()), theme::nav_max); }

// One dot per widget, a vertical column in the right margin, centred on the screen.
void build_dots() {
  int n = dot_count();  // more than 15: still open in the design system
  int span = (n - 1) * theme::nav_step;
  int cx = theme::width - theme::nav_inset;
  int cy0 = theme::height / 2 - span / 2;
  for (int i = 0; i < n; ++i) {
    lv_obj_t* d = lv_obj_create(root);
    lv_obj_remove_style_all(d);
    lv_obj_set_size(d, theme::nav_dot, theme::nav_dot);
    lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
    lv_obj_set_pos(d, cx - theme::nav_dot / 2, cy0 + i * theme::nav_step - theme::nav_dot / 2);
    set_dot(d, false);
    slots[i].dot = d;
  }
}

// Network thread: each widget fetches on its own interval. The UI never waits for the network.
void network_loop() {
  using clock = std::chrono::steady_clock;
  std::vector<clock::time_point> due(slots.size(), clock::now());
  while (running) {
    for (size_t i = 0; i < slots.size(); ++i) {
      int every = slots[i].widget->fetch_interval_s();
      if (every <= 0 || clock::now() < due[i]) continue;
      slots[i].widget->fetch();
      due[i] = clock::now() + std::chrono::seconds(every);
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
  }
}

void on_knob(lv_timer_t*) {
  for (auto e = platform::knob_poll(); e != platform::Knob::None; e = platform::knob_poll()) {
    if (booting) continue;
    last_input = lv_tick_get();
    if (overlay) {
      bool keep = true;
      switch (e) {
        case platform::Knob::Next: keep = overlay->on_turn(1); break;
        case platform::Knob::Prev: keep = overlay->on_turn(-1); break;
        case platform::Knob::Press: keep = overlay->on_press(); break;
        case platform::Knob::LongPress: keep = overlay->on_long_press(); break;
        default: break;
      }
      if (!keep) close();
      continue;
    }
    Widget* w = slots[current].widget.get();
    switch (e) {
      case platform::Knob::Next:
        if (!w->on_turn(1)) show(current + 1);
        break;
      case platform::Knob::Prev:
        if (!w->on_turn(-1)) show(current - 1);
        break;
      case platform::Knob::Press: w->on_press(); break;
      case platform::Knob::LongPress: open(make_quick_settings()); break;
      default: break;
    }
  }
}

void on_second(lv_timer_t*) {
  if (booting) return;
  if (overlay) {
    int idle = overlay->idle_close_s();
    if (idle > 0 && lv_tick_elaps(last_input) > static_cast<uint32_t>(idle) * 1000) {
      close();
    } else {
      overlay->update();
      return;
    }
  }
  slots[current].widget->update();
  alarm_clock::tick();
}

// ---- Boot: about 3.5 s (design system, Boot component) ----
// The wordmark appears in one frame; the dots switch on top to bottom, 120 ms each;
// the orange runs down the dots and back up, 120 ms per step; the wordmark goes and the first widget appears.

struct Boot {
  lv_obj_t* word = nullptr;
  std::vector<int> path;  // dot index per orange step
  int step = 0;
};
Boot boot;

void boot_step(lv_timer_t* t) {
  int n = dot_count();
  int s = boot.step++;
  if (s < n) {  // dots switch on, one by one
    theme::visible(slots[s].dot, true);
    lv_timer_set_period(t, s == n - 1 ? 320 : 120);  // 200 ms pause before the orange runs
    return;
  }
  s -= n;
  if (s < static_cast<int>(boot.path.size())) {  // the orange runs down and back up
    for (int i = 0; i < n; ++i) set_dot(slots[i].dot, i == boot.path[s]);
    lv_timer_set_period(t, s == static_cast<int>(boot.path.size()) - 1 ? 300 : 120);
    return;
  }
  lv_obj_delete(boot.word);  // done: the first widget appears
  lv_timer_delete(t);
  booting = false;
  show(0);
}

void start_boot() {
  booting = true;
  boot.word = lv_label_create(root);
  lv_obj_set_style_text_font(boot.word, &andana_wordmark, 0);
  lv_obj_set_style_text_color(boot.word, lv_color_hex(theme::mark), 0);
  lv_obj_set_style_text_letter_space(boot.word, -3, 0);  // -0.025em at 104 px
  lv_label_set_text(boot.word, "andana");
  lv_obj_align(boot.word, LV_ALIGN_CENTER, 0, 0);
  for (auto& s : slots)
    if (s.dot) theme::visible(s.dot, false);
  int n = dot_count();
  for (int k = 0; k < n; ++k) boot.path.push_back(k);
  for (int k = n - 2; k >= 0; --k) boot.path.push_back(k);
  lv_timer_create(boot_step, 500, nullptr);
}

}  // namespace

void start(std::vector<std::unique_ptr<Widget>> widgets, bool with_boot) {
  root = lv_screen_active();
  theme::style_screen(root);
  for (auto& w : widgets) {
    Slot s;
    s.screen = lv_obj_create(root);
    theme::style_screen(s.screen);
    theme::visible(s.screen, false);
    w->create(s.screen);
    s.widget = std::move(w);
    slots.push_back(std::move(s));
  }
  build_dots();
  running = true;
  std::thread(network_loop).detach();
  lv_timer_create(on_knob, 10, nullptr);
  lv_timer_create(on_second, 1000, nullptr);
  if (with_boot) start_boot();
  else show(0);
}

void show(int index) {
  int n = static_cast<int>(slots.size());
  if (n == 0) return;
  index = ((index % n) + n) % n;
  theme::visible(slots[current].screen, false);
  if (slots[current].dot) set_dot(slots[current].dot, false);
  current = index;
  slots[current].widget->update();
  theme::visible(slots[current].screen, true);
  if (slots[current].dot) set_dot(slots[current].dot, true);
}

void refresh_all() {
  for (auto& s : slots) s.widget->update();
  if (overlay) overlay->update();
}

void open(std::unique_ptr<Overlay> o) {
  close();
  overlay_screen = lv_obj_create(root);  // on top of the widgets and the dots
  theme::style_screen(overlay_screen);
  overlay = std::move(o);
  overlay->create(overlay_screen);
  last_input = lv_tick_get();
}

void close() {
  if (!overlay) return;
  overlay.reset();
  lv_obj_delete(overlay_screen);
  overlay_screen = nullptr;
  slots[current].widget->update();
}

bool overlay_open() { return overlay != nullptr; }

}  // namespace shell
