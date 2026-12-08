// The simulator's side of platform.h: SDL for the knob, libcurl for HTTPS, the repo's secrets file.
#include "platform.h"
#include <SDL2/SDL.h>
#include <curl/curl.h>
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <cstdio>
#include <deque>
#include <fstream>
#include <map>
#include <mutex>

namespace platform {
namespace {

std::deque<Knob> queue;
Uint32 press_started = 0;
bool long_sent = false;  // the long press fires while held; the release then sends nothing
Uint32 last_turn = 0;
constexpr Uint32 long_press_ms = 600;
constexpr Uint32 turn_gap_ms = 120;  // a trackpad sends many wheel events: one step per gap

void turn(int dir) {
  Uint32 now = SDL_GetTicks();
  if (now - last_turn < turn_gap_ms) return;
  last_turn = now;
  queue.push_back(dir > 0 ? Knob::Next : Knob::Prev);
}

void press_down() {
  if (!press_started) press_started = SDL_GetTicks();
}

void press_up() {
  if (!press_started) return;
  if (!long_sent) queue.push_back(Knob::Press);
  press_started = 0;
  long_sent = false;
}

// Sees every SDL event, also the ones LVGL's SDL driver reads. Runs on the UI thread.
int watch(void*, SDL_Event* e) {
  switch (e->type) {
    case SDL_MOUSEWHEEL: {
      int y = e->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -e->wheel.y : e->wheel.y;
      if (y) turn(y < 0 ? 1 : -1);  // wheel down = next, like turning the knob down
      break;
    }
    case SDL_KEYDOWN:
      if (e->key.repeat) break;
      if (e->key.keysym.sym == SDLK_DOWN || e->key.keysym.sym == SDLK_RIGHT) turn(1);
      if (e->key.keysym.sym == SDLK_UP || e->key.keysym.sym == SDLK_LEFT) turn(-1);
      if (e->key.keysym.sym == SDLK_RETURN || e->key.keysym.sym == SDLK_SPACE) press_down();
      break;
    case SDL_KEYUP:
      if (e->key.keysym.sym == SDLK_RETURN || e->key.keysym.sym == SDLK_SPACE) press_up();
      break;
    case SDL_MOUSEBUTTONDOWN:
      if (e->button.button == SDL_BUTTON_MIDDLE) press_down();
      break;
    case SDL_MOUSEBUTTONUP:
      if (e->button.button == SDL_BUTTON_MIDDLE) press_up();
      break;
  }
  return 1;
}

size_t collect(char* data, size_t size, size_t n, void* out) {
  static_cast<std::string*>(out)->append(data, size * n);
  return size * n;
}

std::map<std::string, std::string> load_secrets() {
  std::map<std::string, std::string> m;
  std::ifstream f(std::string(ANDANA_REPO_ROOT) + "/secrets");
  std::string line;
  while (std::getline(f, line)) {
    if (line.empty() || line[0] == '#') continue;
    auto eq = line.find('=');
    if (eq == std::string::npos) continue;
    std::string k = line.substr(0, eq), v = line.substr(eq + 1);
    auto trim = [](std::string& s) {
      s.erase(0, s.find_first_not_of(" \t\"'"));
      s.erase(s.find_last_not_of(" \t\r\"'") + 1);
    };
    trim(k);
    trim(v);
    m[k] = v;
  }
  return m;
}

}  // namespace

void sim_init() {
  curl_global_init(CURL_GLOBAL_DEFAULT);
  SDL_AddEventWatch(watch, nullptr);
}

Knob knob_poll() {
  if (press_started && !long_sent && SDL_GetTicks() - press_started >= long_press_ms) {
    long_sent = true;
    return Knob::LongPress;
  }
  if (queue.empty()) return Knob::None;
  Knob k = queue.front();
  queue.pop_front();
  return k;
}

bool http_get(const std::string& url, std::string& body, long* status) {
  CURL* c = curl_easy_init();
  if (!c) return false;
  body.clear();
  curl_easy_setopt(c, CURLOPT_URL, url.c_str());
  curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, collect);
  curl_easy_setopt(c, CURLOPT_WRITEDATA, &body);
  curl_easy_setopt(c, CURLOPT_FOLLOWLOCATION, 1L);
  curl_easy_setopt(c, CURLOPT_TIMEOUT, 15L);
  curl_easy_setopt(c, CURLOPT_USERAGENT, "andana-sim");
  CURLcode r = curl_easy_perform(c);
  if (status) curl_easy_getinfo(c, CURLINFO_RESPONSE_CODE, status);
  curl_easy_cleanup(c);
  return r == CURLE_OK;
}

// The simulator has no backlight or speaker: it says what the device would do.
void set_brightness(int percent) { printf("[sim] brightness %d %%\n", percent); }
void alarm_sound(bool on) { printf("[sim] alarm sound %s\n", on ? "on" : "off"); }

std::string local_ip() {
  std::string ip;
  ifaddrs* list = nullptr;
  if (getifaddrs(&list) != 0) return ip;
  for (ifaddrs* a = list; a; a = a->ifa_next) {
    if (!a->ifa_addr || a->ifa_addr->sa_family != AF_INET) continue;
    if (a->ifa_flags & IFF_LOOPBACK) continue;
    char buf[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &reinterpret_cast<sockaddr_in*>(a->ifa_addr)->sin_addr, buf, sizeof buf);
    ip = buf;
    break;
  }
  freeifaddrs(list);
  return ip;
}

std::string secret(const char* name) {
  static std::mutex m;
  static std::map<std::string, std::string> values;
  static bool loaded = false;
  std::lock_guard<std::mutex> lock(m);
  if (!loaded) {
    values = load_secrets();
    loaded = true;
  }
  auto it = values.find(name);
  return it == values.end() ? std::string() : it->second;
}

}  // namespace platform
