# iouring-runtime examples

Runnable examples and demo applications for `iouring-runtime`.

This repository intentionally consumes `iouring-runtime` through its installed
CMake package. It should not include files from the runtime source tree or link
against runtime internals directly.

## Build

Install the runtime package first:

```bash
cmake -S /path/to/iouring-runtime -B build-runtime \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_HTTP=ON \
  -DBUILD_STREAM=ON \
  -DBUILD_GAME=ON \
  -DBUILD_MEDIA=ON
cmake --build build-runtime -j$(nproc)
cmake --install build-runtime --prefix /tmp/iouring-install
```

Then build the examples:

```bash
cmake -S . -B build \
  -DCMAKE_PREFIX_PATH=/tmp/iouring-install
cmake --build build -j$(nproc)
```

Disable optional groups if their dependencies are not installed:

```bash
cmake -S . -B build \
  -DCMAKE_PREFIX_PATH=/tmp/iouring-install \
  -DBUILD_GAME_EXAMPLES=OFF \
  -DBUILD_ACTIVITY_EXAMPLES=OFF
```

## Example Groups

- `core/`: custom TCP sessions on `iouring::runtime`
- `http/`: HTTP servers on `iouring::http`
- `stream/`: TCP reverse proxy on `iouring::stream`
- `game/`: packet-session examples on `iouring::game`
- `activity/`: media/activity demo using `iouring::media`

## Smoke Checks

```bash
CORE_ECHO_PORT=19090 ./build/bin/core_echo
HELLO_HTTP_PORT=8080 ./build/bin/hello_http
curl http://127.0.0.1:8080/health
./build/bin/dungeon_protocol_probe --help
```

Example-owned tests are optional:

```bash
cmake -S . -B build-tests \
  -DCMAKE_PREFIX_PATH=/tmp/iouring-install \
  -DBUILD_EXAMPLE_TESTS=ON
cmake --build build-tests --target test_outbound_mailbox
ctest --test-dir build-tests --output-on-failure
```
