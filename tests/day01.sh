#!/usr/bin/env bash

set -eu

make

./bin/tracker &
tracker_pid=$!

trap 'kill "$tracker_pid" 2>/dev/null || true; wait "$tracker_pid" 2>/dev/null || true' EXIT

sleep 1

kill -0 "$tracker_pid" 2>/dev/null || {
    echo "FAIL: tracker did not start"
    exit 1
}

check_response() {
    local request="$1"
    local expected="$2"

    output=$(printf '%s\n' "$request" | timeout 5 ./bin/client)

    if grep -Fqx "Tracker response: $expected" <<< "$output"
    then
        echo "PASS: $request"
    else
        echo "FAIL: $request"
        echo "$output"
        exit 1
    fi
}

check_response "HELLO" "WELCOME"
check_response "PING" "PONG"
check_response "STATUS" "TRACKER ACTIVE"
check_response "ABC" "UNKNOWN COMMAND"

echo "All Day 1 tests passed"