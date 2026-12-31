#!/bin/sh
# Sancar -- a puzzle game about atoms and molecules.
# Copyright (C) 2026 Sabri Ünal
# SPDX-License-Identifier: GPL-2.0-or-later
#
# Builds and tests Sancar in the KDE SDK, as AGENTS.md tells, with one
# short command, from the top folder of the sources.
#
# Usage: tools/dev.sh COMMAND
#
#   build           build the application and run its tests, in _build
#   web             build the game for the browser, in _web, and play it in
#                   Firefox without a screen; with a folder after it, put
#                   pictures of it there
#   sanitize        the same tests with the address and undefined
#                   behaviour sanitizers, in _build-sanitize
#   po              make the template and the Turkish translation again
#                   from the sources, and tell what is left to translate
#   flatpak         build the Flatpak with its tests, without installing
#                   it; with --install after it, install it too
#   shell           a shell in the KDE SDK, in the top folder of the
#                   sources
#
# Meson options of the first setup of a build folder can be given in
# MESON_ARGS; the folders are kept between runs.

set -e

KDE_SDK=org.kde.Sdk//6.12

top=$(cd "$(dirname "$0")/.." && pwd)
cd "$top"

# runs a shell command in the SDK, with the sources at the same path
in_sdk ()
{
  flatpak run --devel --filesystem="$top" --command=sh "$KDE_SDK" -c "cd '$top' && $*"
}

setup ()
{
  # setup DIR OPTIONS...: the folder is set up once, then reused
  dir=$1
  shift
  echo "[ -d $dir ] || meson setup $dir $* $MESON_ARGS"
}

flatpak_build ()
{
  if pgrep -x flatpak-builder >/dev/null; then
    echo "dev.sh: a Flatpak is being built already; try again after it" >&2
    exit 1
  fi
  install=
  [ "$1" = --install ] && install="--user --install"
  flatpak run org.flatpak.Builder $install --force-clean build-dir io.github.sabriunal.Sancar.yaml
}

case "$1" in
  build)
    in_sdk "$(setup _build) && meson compile -C _build && meson test -C _build --print-errorlogs"
    # the SDK has no appstreamcli since 6.12, flatpak-builder has one
    flatpak run --filesystem="$top":ro --command=appstreamcli org.flatpak.Builder \
      validate --no-net --explain "$top/_build/data/io.github.sabriunal.Sancar.metainfo.xml"
    ;;
  web)
    tools/build-web.py
    tests/web/play.py ${2:+--shots "$2"}
    ;;
  sanitize)
    in_sdk "$(setup _build-sanitize -Db_sanitize=address,undefined -Db_lundef=false) && meson compile -C _build-sanitize && meson test -C _build-sanitize --print-errorlogs"
    ;;
  po)
    # the messages left are those not translated or fuzzy, which are
    # not used until they are checked
    in_sdk "$(setup _build) && meson compile -C _build sancar-pot sancar-update-po >/dev/null 2>&1 && msgfmt --check --statistics -o /dev/null po/tr.po && { msgattrib --untranslated --no-obsolete --no-wrap po/tr.po; msgattrib --only-fuzzy --no-obsolete --no-wrap po/tr.po; } | grep -E '^(msgctxt|msgid)' | grep -v '^msgid \"\"$' || true"
    ;;
  flatpak)
    flatpak_build "$2"
    ;;
  shell)
    flatpak run --devel --filesystem="$top" --command=sh "$KDE_SDK"
    ;;
  *)
    sed -n '/^# Usage/,/^$/s/^# \{0,1\}//p' "$0" >&2
    exit 2
    ;;
esac
