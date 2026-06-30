PROJECT_NAME = userver_pastebin_service
NPROCS ?= $(shell nproc)
CLANG_FORMAT ?= clang-format
DOCKER_IMAGE ?= ghcr.io/userver-framework/ubuntu-24.04-userver:latest
CMAKE_OPTS ?=
DOCKER_ARGS = $(shell /bin/test -t 0 && /bin/echo -it || echo)
PRESETS ?= debug release

.PHONY: all
all: test-debug

# Build
.PHONY: cmake-debug cmake-release
cmake-debug:
	cmake --preset debug $(CMAKE_OPTS)

cmake-release:
	cmake --preset release $(CMAKE_OPTS)

.PHONY: build-debug build-release
build-debug: build-debug/CMakeCache.txt
	cmake --build build-debug -j $(NPROCS) --target $(PROJECT_NAME)

build-release: build-release/CMakeCache.txt
	cmake --build build-release -j $(NPROCS) --target $(PROJECT_NAME)

build-debug/CMakeCache.txt:
	$(MAKE) cmake-debug

build-release/CMakeCache.txt:
	$(MAKE) cmake-release

# Test
.PHONY: test-debug test-release
test-debug: build-debug/CMakeCache.txt
	cmake --build build-debug -j $(NPROCS)
	cd build-debug && ctest -V

test-release: build-release/CMakeCache.txt
	cmake --build build-release -j $(NPROCS)
	cd build-release && ctest -V

# Run
.PHONY: start-debug start-release
start-debug:
	cmake --build build-debug -v --target start-$(PROJECT_NAME)

start-release:
	cmake --build build-release -v --target start-$(PROJECT_NAME)

# Clean
.PHONY: clean dist-clean
clean:
	rm -rf build-debug build-release

dist-clean: clean
	rm -rf tests/__pycache__ tests/.pytest_cache
	rm -rf .ccache

# Format
.PHONY: format
format:
	find src -name '*pp' -type f | xargs $(CLANG_FORMAT) -i
	find tests -name '*.py' -type f | xargs autopep8 -i

# Docker
.PHONY: docker-build docker-compose-up docker-compose-down
docker-build:
	docker build -t pastebin:latest .

docker-compose-up:
	docker-compose up -d

docker-compose-down:
	docker-compose down

docker-compose-test: docker-compose-up
	sleep 5
	curl http://localhost:8080/ping
