# Student Information System (SIS)

- Course: CENG303 – System Programming
- Student: Matin Hajipour
- University: Fenerbahce University

A C++17 command-line application for managing student records in PostgreSQL using libpqxx. Docker containers share a private bridge network and a named PostgreSQL volume. Bash scripts manage the lifecycle; Docker Compose is not used.

## Quick start

```bash
cp .env.example .env
chmod +x scripts/*.sh sis tests/integration.sh
./scripts/start.sh
./sis list
```

See [INSTALL.md](INSTALL.md) for setup, [MANUAL.md](MANUAL.md) for commands, and [DEMO.md](DEMO.md) for the presentation walkthrough.

## Tests

```bash
docker exec sis-app ctest --test-dir /app/build --output-on-failure
bash tests/integration.sh
shellcheck scripts/*.sh sis tests/integration.sh
```

GitHub Actions builds the Docker image and executes the tests.

## Docker Hub

Public image link: **replace this line with the actual verified Docker Hub repository URL after publication**.

Tags: `v1.0` and `latest`.

## Data and safety

The database is not exposed to a host port. Set a local password in `.env`; do not commit that file. `stop.sh` preserves database data. `reset.sh` deletes the named data volume.

## References

- [PostgreSQL documentation](https://www.postgresql.org/docs/)
- [libpqxx library](https://github.com/jtv/libpqxx)
- [Docker documentation](https://docs.docker.com/)
- [GitHub Actions documentation](https://docs.github.com/actions)
