#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
id=2147483646
other=2147483645

sis() { docker exec sis-app /app/build/sis "$@"; }

if sis list | grep -q -F "$(printf '%s\t' "$id")"; then
    echo "Test ID is already in use; refusing to overwrite."
    exit 1
fi
cleanup() { sis delete --id "$id" >/dev/null 2>&1 || true; }
trap cleanup EXIT

sis add --id "$id" --name Test --surname Student --dept CSE --email test@school.edu
sis list | grep -F "test@school.edu"
if sis add --id "$id" --name Duplicate --surname Student --dept CSE --email duplicate@school.edu; then
    echo "Duplicate ID unexpectedly accepted"
    exit 1
fi
sis list | grep -F "test@school.edu"
if sis add --id "$other" --name Test --surname Student --dept CSE --email invalid; then
    sis delete --id "$other" || true
    echo "Invalid email unexpectedly accepted"
    exit 1
fi
sis update --id "$id" --email updated@school.edu
sis list | grep -F "updated@school.edu"
sis delete --id "$id"
if sis list | grep -F "$(printf '%s\t' "$id")"; then
    echo "Deleted record still exists"
    exit 1
fi
trap - EXIT
echo "Integration checks passed."
