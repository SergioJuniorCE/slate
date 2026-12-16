#!/bin/sh
# Run under xvfb-run with the demo path as the first argument.
set -eu
export GDK_BACKEND=x11 GSK_RENDERER=cairo GTK_A11Y=none G_DEBUG=fatal-criticals
export GTK_THEME=Adwaita GDK_SCALE=1
demo=$1
output=$(mktemp)
trap 'rm -f "$output"' EXIT

check() {
    expected=$1
    shift
    timeout 10 "$demo" >"$output" &
    pid=$!
    window=$(timeout 5 xdotool search --sync --onlyvisible --name '^Slate Palette$' | head -1)
    xdotool windowfocus --sync "$window"
    if [ "$1" = click-second ]; then
        xdotool mousemove --window "$window" 100 120 click 1
    else
        xdotool "$@"
    fi
    wait "$pid"
    if [ "$(cat "$output")" != "$expected" ]; then
        echo "Expected $expected, got $(cat "$output")" >&2
        exit 1
    fi
    echo "Passed $expected"
}

check Calculator key Up Return
check Calendar key c a Down Return
check Calculator key c Down a l c Return
check Terminal key Down Down Down Return
check Terminal key t e r KP_Enter
check Dismissed key z Down Return Escape
check Dismissed key Escape
check Calendar click-second
