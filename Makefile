CC = g++
CFLAGS = -Wall -g -O2

SRCS = $(wildcard src/*.cpp)
TARGETS = $(SRCS:src/%.cpp=bin/%)

all: $(TARGETS)

bin/%: src/%.cpp
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
