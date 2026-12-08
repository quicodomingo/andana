#!/bin/sh
# Builds the three device fonts (Hanken Grotesk 500) as LVGL C files.
# Sizes and glyphs come from the design system: device-s 24, device-m 40, device-l 160.
# Run from this folder: ./make_fonts.sh   (needs Node; installs lv_font_conv 1.5.3 in ./.tools the first time)
set -e
SRC=source/hanken-grotesk-latin-500-normal.woff
OUT=../src/fonts
CONV="./.tools/node_modules/.bin/lv_font_conv"
[ -x "$CONV" ] || npm install --no-save --prefix ./.tools lv_font_conv@1.5.3
mkdir -p "$OUT"
# Text sizes: ASCII, Latin-1 (à è é í ï ò ó ú ü ç ñ · ¡ ¿ °), – ’ “ ” • − €
TEXT="0x20-0x7E,0xA0-0xFF,0x2013,0x2019,0x201C,0x201D,0x2022,0x2212,0x20AC"
$CONV --font $SRC --range $TEXT --size 24 --bpp 4 --format lvgl --lv-font-name andana_s -o $OUT/andana_s.c
$CONV --font $SRC --range $TEXT --size 40 --bpp 4 --format lvgl --lv-font-name andana_m -o $OUT/andana_m.c
# The big number: digits and a few symbols only.
$CONV --font $SRC --symbols "0123456789:°-− " --size 160 --bpp 4 --format lvgl --lv-font-name andana_l -o $OUT/andana_l.c
# The wordmark for the boot screen: "andana" only, 104 px (design system: wordmark style).
$CONV --font $SRC --symbols "adn" --size 104 --bpp 4 --format lvgl --lv-font-name andana_wordmark -o $OUT/andana_wordmark.c
echo "Fonts written to $OUT"
