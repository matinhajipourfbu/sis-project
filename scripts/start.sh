#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

if [[ ! -f .env ]]; then
    echo "Create .env from .env.example first."
    exit 1
fi

trap 'echo "Startup failed."; docker rm -f sis-app >/dev/null 2>&1 || true' ERR

docker network inspect sis-network >/dev/null 2>&1 ||
    docker network create sis-network

docker volume create sis-data

if docker container inspect sis-db >/dev/null 2>&1; then
    docker start sis-db
else
    docker run -d \
        --name sis-db \
        --network sis-network \
        --env-file .env \
        -v sis-data:/var/lib/postgresql \
        postgres:latest
fi

for ((i=0; i<60; i++)); do
    if docker exec sis-db pg_isready -h 127.0.0.1; then
        break
    fi
    sleep 2
done

docker exec sis-db pg_isready -h 127.0.0.1

docker build -t sis-app:local .

docker rm -f sis-app 2>/dev/null || true

docker run -d \
    --name sis-app \
    --network sis-network \
    --env-file .env \
    sis-app:local sleep infinity

echo "Student Information System is ready."
