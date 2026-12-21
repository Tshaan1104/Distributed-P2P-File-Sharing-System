# Day 2 | Concurrent tracker

Run make test-day02 from the repository root in Codespaces with g++, make and Python 3. Stop any existing tracker first. For manual tests run ./bin/tracker and open two more terminals in the repository root for ./bin/client. Commands are case sensitive. Type one per line.

## Trace a request

1. Read tracker/tracker.cpp main. The listening socket accepts connections. Each accept returns a distinct connected socket passed by value to a new thread. Calling join here would block the accept loop until that session ended.
2. Read client/client.cpp. Connect once before the loop. Without arguments, read commands until QUIT or EOF. With one argument, print one reply then exit.
3. Read common/socket_utils.h. Linux uses the #else branch. sendLine advances by the number of bytes the OS accepted. readLine retains leftovers in pending. Trace PI followed by NG, newline, STATUS, newline. The first return gives PING and leaves STATUS plus newline for the next call.
4. Read handleClient. Each worker owns its socket and pending bytes. A zero-byte receive means the peer closed its sending side. A failure or an incomplete final line ends the session. The worker decrements the count and closes its socket.
5. Read updateCount. A lock_guard releases the mutex when the function returns. Delta 0 reads a snapshot. No mutex is held during network I/O. COUNT includes the asking worker. These are connections, not registered users.

## Protocol

| Request | Reply |
|---|---|
| HELLO | WELCOME |
| PING | PONG |
| STATUS | TRACKER ACTIVE |
| COUNT | Number of active workers |
| QUIT | BYE followed by disconnect |
| Anything else | UNKNOWN COMMAND |

Messages end in LF. An optional CR before LF is removed. More than 4096 bytes before LF closes the connection. This exercise uses localhost, detached threads and no idle timeouts. It has no authentication, file transfers or graceful shutdown.

## Exercise

Keep A connected while B runs PING. Run COUNT in both, then QUIT in B and repeat COUNT in A. Explain why the second count can briefly lag. Inspect tests/day02.py to see how it waits for cleanup. Try adding a HELP command in reply and an assertion for it in the tests.
