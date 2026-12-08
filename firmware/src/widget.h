// A native widget: one full screen, 1024 x 600.
// The shell creates every widget at start, shows one at a time and swaps them in one frame.
#pragma once
#include "lvgl.h"

class Widget {
 public:
  virtual ~Widget() = default;
  virtual const char* id() const = 0;

  // Build the UI inside `screen` (full size, charcoal). Called once, on the UI thread.
  virtual void create(lv_obj_t* screen) = 0;

  // Refresh what is shown from the latest data. Called on the UI thread every second
  // while visible, and right after the widget is shown or the language changes.
  virtual void update() = 0;

  // Fetch data from the network. Called on the network thread, never on the UI thread,
  // every fetch_interval_s() seconds (0 = never). Keep results behind a mutex.
  virtual void fetch() {}
  virtual int fetch_interval_s() const { return 0; }

  // Knob while this widget is shown. Return true if the widget used the event.
  virtual bool on_press() { return false; }
  virtual bool on_turn(int /*delta*/) { return false; }
};
