#!/usr/bin/env bash
# Captures one screenshot per page into docs/screenshots/ (Linux).
#
# The application runs on a virtual display, so this also works without a
# desktop session. Needs: xvfb-run (Xvfb) and import (ImageMagick).
#
# usage: tools/screenshots.sh <path/to/showcase> [output-directory] [showcase options...]
#   e.g. tools/screenshots.sh build/release/bin/showcase docs/screenshots --backend software
set -euo pipefail

if [[ $# -lt 1 ]]; then
    sed -n '2,8p' "$0"
    exit 2
fi

for tool in xvfb-run import; do
    command -v "$tool" > /dev/null || { echo "missing tool: $tool" >&2; exit 1; }
done

# Start over inside a virtual X server with a screen the size of the window.
if [[ -z "${SHOWCASE_SCREENSHOTS_DISPLAY:-}" ]]; then
    export SHOWCASE_SCREENSHOTS_DISPLAY=1
    exec xvfb-run -a -s "-screen 0 1180x800x24" "$0" "$@"
fi

[[ -x "$1" ]] || { echo "not an executable: $1" >&2; exit 1; }
showcase=$(realpath "$1")
output=${2:-docs/screenshots}
shift
if [[ $# -gt 0 ]]; then
    shift
fi

mkdir -p "$output"

names=(home language shapes text graphics layouts widgets views input animations models windows native opengl playground i18n)

for index in "${!names[@]}"; do
    file="$output/$(printf '%02d' "$index")-${names[$index]}.png"
    "$showcase" --page "$index" "$@" > /dev/null 2>&1 &
    pid=$!
    # Give the window time to appear and the first animations time to settle.
    sleep 3
    if ! kill -0 "$pid" 2> /dev/null; then
        echo "the application exited early on page $index" >&2
        exit 1
    fi
    # Without a window manager the window sits at the origin of the screen.
    import -window root "$file"
    kill "$pid"
    wait "$pid" 2> /dev/null || true
    echo "captured $file"
done
