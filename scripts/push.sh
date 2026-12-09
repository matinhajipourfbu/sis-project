#!/usr/bin/env bash
set -euo pipefail

read -rp "Docker Hub username: " username

docker tag sis-app:local "$username/sis-project-app:v1.0"
docker tag sis-app:local "$username/sis-project-app:latest"

docker push "$username/sis-project-app:v1.0"
docker push "$username/sis-project-app:latest"

echo "Docker image published."
