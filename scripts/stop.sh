#!/usr/bin/env bash
set -euo pipefail

for container in sis-app sis-db; do
    if docker container inspect "$container" >/dev/null 2>&1; then
        docker rm -f "$container"
    fi
done

if docker network inspect sis-network >/dev/null 2>&1; then
    docker network rm sis-network
fi

echo "Containers stopped. Database data preserved."
