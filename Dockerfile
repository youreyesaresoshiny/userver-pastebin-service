# Multi-stage build for minimal production image

# Stage 1: Builder
FROM ghcr.io/userver-framework/ubuntu-24.04-userver:latest AS builder

WORKDIR /app

# Copy source and configs
COPY CMakeLists.txt CMakePresets.json ./
COPY cmake ./cmake
COPY src ./src
COPY postgresql ./postgresql
COPY configs ./configs
COPY tests ./tests
COPY requirements.txt ./

# Build
RUN make cmake-release && make build-release

# Stage 2: Runtime
FROM ubuntu:24.04

# Install runtime dependencies only
RUN apt-get update && apt-get install -y \
    libpq5 \
    ca-certificates \
    curl \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy binary and configs from builder
COPY --from=builder /app/build-release/userver_pastebin_service /app/
COPY --from=builder /app/configs ./configs
COPY www-data ./www-data

# Create non-root user
RUN useradd -m -u 1000 pastebin

USER pastebin

EXPOSE 8080

HEALTHCHECK --interval=10s --timeout=5s --start-period=5s --retries=3 \
    CMD curl -f http://localhost:8080/ping || exit 1

CMD ["./userver_pastebin_service", "--config", "./configs/static_config.yaml"]
