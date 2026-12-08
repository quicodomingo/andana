/* LVGL configuration for the desktop simulator.
   Anything not set here takes LVGL's default (see lv_conf_internal.h). */
#if 1
#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_DEPTH 32

/* Use the system malloc: the simulator has plenty of memory. */
#define LV_USE_STDLIB_MALLOC LV_STDLIB_CLIB
#define LV_USE_STDLIB_STRING LV_STDLIB_CLIB
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_CLIB

#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 1

/* SDL window, keyboard and mouse */
#define LV_USE_SDL 1
#define LV_SDL_INCLUDE_PATH <SDL2/SDL.h>
#define LV_SDL_RENDER_MODE LV_DISPLAY_RENDER_MODE_DIRECT
#define LV_SDL_BUF_COUNT 1
#define LV_SDL_FULLSCREEN 0
#define LV_SDL_DIRECT_EXIT 1

/* Fonts from lv_font_conv are compressed (smaller in flash). */
#define LV_USE_FONT_COMPRESSED 1

/* QR code to the settings site (quick settings, setup) */
#define LV_USE_QRCODE 1

/* Screenshots for the docs and the website (sim only). */
#define LV_USE_SNAPSHOT 1

#endif /* LV_CONF_H */
#endif
