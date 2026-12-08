// An overlay covers the whole screen and takes the knob until it closes:
// quick settings (long press), setting the alarm (press on the clock), the alarm ringing.
// Overlays have no navigation dots: they are not widgets.
#pragma once
#include <memory>
#include "lvgl.h"

class Overlay {
 public:
  virtual ~Overlay() = default;
  virtual void create(lv_obj_t* screen) = 0;  // build the UI (screen is full size, charcoal)
  virtual void update() {}                     // every second while open
  // Knob. Return false to close the overlay.
  virtual bool on_turn(int delta) = 0;
  virtual bool on_press() = 0;
  virtual bool on_long_press() { return false; }
  virtual int idle_close_s() const { return 20; }  // closes by itself after this long without input (0 = never)
};

namespace shell {
void open(std::unique_ptr<Overlay> overlay);  // replaces any open overlay
void close();
bool overlay_open();
}  // namespace shell

// The built-in overlays
std::unique_ptr<Overlay> make_quick_settings();
std::unique_ptr<Overlay> make_alarm_set();
std::unique_ptr<Overlay> make_alarm_ringing();
