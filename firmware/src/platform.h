// The few things the UI needs from the machine it runs on.
// Implemented by sim/platform_sim.cpp (Mac) and, from Phase 2, by the ESP-IDF build (device).
#pragma once
#include <cstdint>
#include <string>

namespace platform {

// The knob. On the simulator: mouse wheel or arrow keys turn it, Enter or the wheel button press it.
enum class Knob { None, Next, Prev, Press, LongPress };
Knob knob_poll();  // UI thread only. Returns one event at a time, None when idle.

// HTTPS GET. Safe to call from the network thread. Returns false on network error.
bool http_get(const std::string& url, std::string& body, long* status = nullptr);

// A secret such as TMB_APP_KEY. Empty when not set. Never log the value.
std::string secret(const char* name);

// Screen backlight, 0 to 100 %.
void set_brightness(int percent);

// Alarm sound through the speaker (and the knob LEDs pulsing). On until turned off.
void alarm_sound(bool on);

// This device's address on the local network, e.g. "192.168.1.42". Empty when offline.
std::string local_ip();

}  // namespace platform
