CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -pthread

.PHONY: all clean

all: bin/tracker bin/client

bin:
	mkdir -p bin

bin/tracker: tracker/tracker.cpp common/network.h | bin
	$(CXX) $(CXXFLAGS) tracker/tracker.cpp -o bin/tracker

bin/client: client/client.cpp common/network.h | bin
	$(CXX) $(CXXFLAGS) client/client.cpp -o bin/client
clean:
	rm -f bin/tracker bin/client

# Day 2
bin/tracker bin/client: common/socket_utils.h
.PHONY: test-day02
test-day02: bin/tracker bin/client
	python3 tests/day02.py
