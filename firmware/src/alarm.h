// When the alarm rings. The screens are in overlays/alarm.cpp.
#pragma once

namespace alarm_clock {
void tick();      // every second, UI thread: opens the ringing screen at the alarm time
void snooze();    // ring again in settings().snooze_min minutes
void reset();     // after the alarm is changed
void ring_now();  // for testing (simulator: key A)
}  // namespace alarm_clock
