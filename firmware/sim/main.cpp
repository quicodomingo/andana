// andana simulator: the device UI in a 1024 x 600 window on your computer.
//   Turn the knob:   mouse wheel, or the arrow keys
//   Press the knob:  Enter, Space or the wheel button (hold 0.6 s for a long press)
//   Language:        L (ca, es, en)
//   Ring the alarm:  A (to try the alarm screen)
//   Screenshots:     ./andana-sim --shot <folder>   writes every widget in every language as BMP, then quits
#include <SDL2/SDL.h>
#include <cstdio>
#include <cstring>
#include <string>
#include "alarm.h"
#include "i18n.h"
#include "overlay.h"
#include "lvgl.h"
#include "shell.h"
#include "widgets/widgets.h"

namespace platform {
void sim_init();
}

static bool lang_key = false, alarm_key = false;

static int keys(void*, SDL_Event* e) {
  if (e->type == SDL_KEYDOWN && !e->key.repeat && e->key.keysym.sym == SDLK_l) lang_key = true;
  if (e->type == SDL_KEYDOWN && !e->key.repeat && e->key.keysym.sym == SDLK_a) alarm_key = true;
  return 1;
}

static uint32_t ticks() { return SDL_GetTicks(); }

// Runs LVGL for a while (lets data arrive and the screen redraw).
static void run_for(uint32_t ms) {
  uint32_t end = SDL_GetTicks() + ms;
  while (SDL_GetTicks() < end) {
    lv_timer_handler();
    SDL_Delay(5);
  }
}

static bool write_bmp(const char* path, lv_draw_buf_t* buf) {
  int w = buf->header.w, h = buf->header.h, stride = buf->header.stride;
  FILE* f = fopen(path, "wb");
  if (!f) return false;
  uint32_t data_size = w * h * 4;
  uint8_t hdr[54] = {'B', 'M'};
  auto put32 = [&](int at, uint32_t v) { memcpy(hdr + at, &v, 4); };
  put32(2, 54 + data_size);
  put32(10, 54);
  put32(14, 40);
  put32(18, w);
  put32(22, static_cast<uint32_t>(-h));  // top-down rows
  hdr[26] = 1;
  hdr[28] = 32;
  put32(34, data_size);
  fwrite(hdr, 1, 54, f);
  for (int y = 0; y < h; ++y) fwrite(buf->data + y * stride, 1, w * 4, f);  // BGRA, as BMP wants
  fclose(f);
  return true;
}

static int screenshots(const char* dir, int count) {
  const char* names[] = {"ca", "es", "en"};
  run_for(6000);  // first fetches
  for (int l = 0; l < 3; ++l) {
    i18n::set_lang(static_cast<i18n::Lang>(l));
    for (int i = 0; i < count; ++i) {
      shell::show(i);
      run_for(200);
      lv_draw_buf_t* buf = lv_snapshot_take(lv_screen_active(), LV_COLOR_FORMAT_XRGB8888);
      if (!buf) return 1;
      char path[512];
      snprintf(path, sizeof path, "%s/%02d-%s.bmp", dir, i + 1, names[l]);
      write_bmp(path, buf);
      lv_draw_buf_destroy(buf);
      printf("%s\n", path);
    }
    // The overlays
    const char* overlay_names[] = {"quick-settings", "alarm-set", "alarm-ringing"};
    for (int k = 0; k < 3; ++k) {
      shell::open(k == 0 ? make_quick_settings() : k == 1 ? make_alarm_set() : make_alarm_ringing());
      run_for(200);
      lv_draw_buf_t* buf = lv_snapshot_take(lv_screen_active(), LV_COLOR_FORMAT_XRGB8888);
      char path[512];
      snprintf(path, sizeof path, "%s/%s-%s.bmp", dir, overlay_names[k], names[l]);
      write_bmp(path, buf);
      lv_draw_buf_destroy(buf);
      shell::close();
      printf("%s\n", path);
    }
  }
  return 0;
}

int main(int argc, char** argv) {
  lv_init();
  lv_tick_set_cb(ticks);
  lv_display_t* disp = lv_sdl_window_create(1024, 600);
  lv_sdl_window_set_title(disp, "andana");
  lv_sdl_mouse_create();
  platform::sim_init();
  SDL_AddEventWatch(keys, nullptr);

  auto widgets = builtin_widgets();
  int count = static_cast<int>(widgets.size());
  bool shots = argc == 3 && strcmp(argv[1], "--shot") == 0;
  shell::start(std::move(widgets), !shots);
  if (shots) return screenshots(argv[2], count);

  while (true) {
    if (alarm_key) {
      alarm_key = false;
      alarm_clock::ring_now();
    }
    if (lang_key) {
      lang_key = false;
      i18n::next_lang();
      shell::refresh_all();
    }
    uint32_t idle = lv_timer_handler();
    SDL_Delay(idle < 5 ? idle : 5);
  }
}
