# Installation

## Requirements
Docker Engine or Docker Desktop (Linux containers), Bash, Git, and an internet connection for building the container. CMake, C++17 and libpqxx are installed in the application image.

```bash
git clone https://github.com/matinhajipourfbu/sis-project.git
cd sis-project
cp .env.example .env
chmod +x scripts/*.sh tests/integration.sh sis
./scripts/start.sh
./scripts/status.sh
./sis list
```

The startup script creates the network and volume, starts PostgreSQL, waits for database readiness, builds the application and starts its container.

To stop without deleting data, run `./scripts/stop.sh`. To delete all stored records as well, run `./scripts/reset.sh` only when intentionally resetting the system.

## Publish the image
Create a public repository named `sis-project-app` in Docker Hub. With Docker logged in, run `./scripts/push.sh` and enter your Docker Hub username. Alternatively, set repository Actions secrets `DOCKERHUB_USERNAME` and `DOCKERHUB_TOKEN` and run the CI workflow on main. Never commit access tokens.

## Troubleshooting
- Docker unavailable: start Docker Engine or Desktop first.
- Missing .env: copy .env.example to .env.
- PostgreSQL not ready: inspect `docker logs sis-db`.
- Application build failure: inspect the Docker build output.
- Authentication failure: verify the database credentials match the existing PostgreSQL volume.
