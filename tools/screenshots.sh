#!/bin/sh
# Sancar -- a puzzle game about atoms and molecules.
# Copyright (C) 2026 Sabri Ünal
# SPDX-License-Identifier: GPL-2.0-or-later
#
# Takes the screenshots of the metainfo and the README again, into
# data/screenshots, as AGENTS.md tells: the level Methanol chosen to
# practice, not played through, with the light and dark styles and high
# contrast, on a desktop (1000 × 700) and on a phone (360 × 640), in
# English.
#
# Usage: tools/screenshots.sh all
#
# The application of _build is run in the KDE SDK, shown by a KWin of its
# own, without a screen, which draws its title bar and its buttons as on
# the desktop of KDE, and grabbed with Spectacle: both are needed outside
# the SDK.
#
# Look at the screenshots before committing them.

set -e

KDE_SDK=org.kde.Sdk//6.12

# NAME SIZE STYLE HIGH-CONTRAST
SHOTS="desktop-light 1000x700 light false
desktop-dark 1000x700 dark false
desktop-high-contrast 1000x700 light true
mobile-light 360x640 light false
mobile-dark 360x640 dark false
mobile-high-contrast 360x640 light true"

# the level shown, Methanol, counted from 0
LEVEL=2

top=$(cd "$(dirname "$0")/.." && pwd)
cd "$top"

in_sdk ()
{
  flatpak run --devel --filesystem="$top" --command=sh "$KDE_SDK" -c "cd '$top' && $*"
}

# in the KWin of the screenshots: one screenshot of the window, with the
# title bar of KWin and its shadow
take_shot ()
{
  name=$1 size=$2 style=$3 high_contrast=$4
  out="$top/data/screenshots/$name.png"
  steps="size:$size;wait:600;set:themes.mode=$style;set:highContrast=$high_contrast;wait:500;practice:$LEVEL;wait:900;key:Right;wait:200;key:Left;wait:8000;quit"

  # The application runs in the SDK, without the document portal: that
  # of this session of D-Bus would take the place of the one of the
  # desktop, and its folder would be gone when it ends.
  # It is not installed there, so it is given its icon, which it gives to
  # KWin for the title bar.
  flatpak run --no-documents-portal --devel --filesystem="$top" --socket=wayland \
    --command=sh $KDE_SDK -c "cd '$top' && data=\$(mktemp -d) && config=\$(mktemp -d) && \
      mkdir -p \$data/icons/hicolor/scalable/apps && \
      cp data/icons/io.github.sabriunal.Sancar.svg \$data/icons/hicolor/scalable/apps/ && \
      XDG_DATA_HOME=\$data XDG_CONFIG_HOME=\$config GSETTINGS_BACKEND=keyfile \
      GSETTINGS_SCHEMA_DIR=_build/schemas QT_QPA_PLATFORM=wayland LANGUAGE=en LANG=en_US.UTF-8 \
      STEPS='$steps' LD_PRELOAD='$top/_build/steps.so' timeout 40 _build/src/qt/sancar" \
    >/dev/null 2>&1 &
  sleep 7
  rm -f "$out"
  spectacle --background --nonotify --activewindow --output "$out" >/dev/null 2>&1
  wait
  if [ -f "$out" ]; then echo "data/screenshots/$name.png"; else echo "no screenshot for $name" >&2; fi
}

take_shots ()
{
  for program in kwin_wayland spectacle; do
    command -v $program >/dev/null || { echo "screenshots.sh: $program is needed" >&2; exit 1; }
  done
  in_sdk "{ [ -d _build ] || meson setup _build; } \
    && meson compile -C _build \
    && c++ -std=c++17 -shared -fPIC -o _build/steps.so tools/screenshots/steps.cpp \$(pkg-config --cflags --libs Qt6Quick Qt6Qml Qt6Gui Qt6Core) \
    && mkdir -p _build/schemas && glib-compile-schemas --targetdir=_build/schemas data"

  # a KWin of its own, with a bus of D-Bus and settings of its own, so
  # that the desktop is left as it is and its style is the default one
  config=$(mktemp -d)
  XDG_CONFIG_HOME="$config" dbus-run-session -- kwin_wayland --virtual --width 1400 --height 1000 \
    --socket sancar-screenshots --exit-with-session "$top/tools/screenshots.sh in-kwin" 2>/dev/null
  rm -rf "$config"
}

case "$1" in
  all)
    take_shots
    ;;
  in-kwin)
    export WAYLAND_DISPLAY=sancar-screenshots
    echo "$SHOTS" | while read -r name size style high_contrast; do
      take_shot "$name" "$size" "$style" "$high_contrast"
    done
    ;;
  *)
    sed -n '/^# Usage/,/^# Look/s/^# \{0,1\}//p' "$0" >&2
    exit 2
    ;;
esac
