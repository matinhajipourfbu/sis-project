# Live demonstration plan

1. Explain the separate C++ app and PostgreSQL containers.
2. Run `./scripts/start.sh` twice and inspect status.
3. Add a sample student; list all students; change their email; delete the record.
4. Show that a duplicate ID and invalid email are rejected.
5. Run the unit and integration tests and show actual results.
6. Stop and restart the system and explain the named volume.
7. Show the real GitHub Actions result and published Docker Hub image.

## Questions to prepare
- Why Docker containers? Isolation and reproducible dependencies.
- Why a bridge network? Communication between containers using container names.
- Why a named volume? Persistence after container removal.
- Why transactions? Commit changes atomically, roll back on errors.
- Why parameterized queries? Separate SQL from data and reduce SQL injection risk.
- Why Bash? It orchestrates the containers without Docker Compose.
