# Day 1 — TCP Communication

## Objective

Establish TCP communication between a tracker
and a client using C++17 and POSIX sockets.

## Architecture

```mermaid
flowchart LR
    C[Client] -->|TCP request| T[Tracker]
    T -->|TCP response| C
```

## Development Environment

- GitHub Codespaces
- Linux
- C++17
- GNU Make
- POSIX sockets

## Build

```bash
make
```

## Run

Tracker

```bash
./bin/tracker
```

Client

```bash
./bin/client
```

## Supported Commands

| Request | Response |
|---------|----------|
| HELLO | WELCOME |
| PING | PONG |
| STATUS | TRACKER ACTIVE |
| Other | UNKNOWN COMMAND |

## Automated Testing

```bash
./tests/day01.sh
```

## Observations

- Record the observed listening address.
- Record the automatically assigned client port.
- Describe the two-client blocking experiment.

## Current Limitations

- Sequential client processing.
- One request per connection.
- Fixed tracker address.
- No message framing.
- No retry handling for partial transfers.
- No authentication.