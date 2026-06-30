# Userver Pastebin Service

High-performance pastebin service built with [userver framework](https://github.com/userver-framework/userver) and PostgreSQL.

## Features

- POST /store - Save a paste (up to 1 GB)
- GET /retrieve/{uuid} - Get paste by UUID
- GET /latest - Last 10 pastes
- GET /ping - Health check

## Quick Start

### Docker Compose

```bash
docker-compose up
curl http://localhost:8080/ping
```

### Local Build

Requirements: CMake 3.12+, C++20 compiler, PostgreSQL 12+

```bash
# Install dependencies (Ubuntu)
sudo apt-get install cmake ninja-build postgresql libpq-dev

# Create database
createdb pastebin
psql pastebin < postgresql/schemas/db_1.sql

# Build and run
make cmake-debug
make build-debug
./build-debug/userver_pastebin_service --config ./configs/static_config.yaml
```

## API Usage

```bash
# Save paste
curl -X POST 'http://localhost:8080/store?author=user' \
  -d 'Hello, world!' \
  -H 'Content-Type: text/plain'

# Get paste
curl 'http://localhost:8080/retrieve/UUID'

# Get latest pastes
curl 'http://localhost:8080/latest'
```

## Configuration

Edit `configs/config_vars.yaml` or use environment variable:

```bash
export DB_CONNECTION="postgresql://user:password@localhost:5432/pastebin"
```

## Development

```bash
make test-debug      # Run tests
make format          # Format code
make start-debug     # Start service
```

## License

Apache 2.0
