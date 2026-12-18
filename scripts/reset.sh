#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

bash stop.sh

if docker volume inspect sis-data >/dev/null 2>&1; then
    docker volume rm sis-data
fi

echo "System reset completed."
