#!/usr/bin/env bash
set -euo pipefail

echo "=== Containers ==="
docker ps -a --filter name=sis-

echo "=== Network ==="
docker network ls --filter name=sis-network

echo "=== Volume ==="
docker volume ls --filter name=sis-data
