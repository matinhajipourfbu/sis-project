# User manual

Use the following commands after starting the containers.

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
```

Use `./sis --help` for command options. ID must be a positive integer and must be unique. Names, surnames and departments must be nonblank; email must contain a valid basic address format. Update requires at least one field other than ID. A nonzero exit status indicates an error.

The database operations use parameterized SQL and transactions. Successful operations are committed; an exception before commit rolls back the transaction. Operations and errors are written to standard error.

Use `./scripts/status.sh` to inspect the containers. Stop with `./scripts/stop.sh`; this preserves data. Use `./scripts/reset.sh` only if deleting database contents is intended.
