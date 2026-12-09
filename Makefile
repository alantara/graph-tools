CC = g++
CFLAGS = -Wall -g -fsanitize=address -D_GLIBCXX_NO_ASSERTIONS

EXCLUDE = src/gen-template.cpp src/template.cpp
SRCS = $(filter-out $(EXCLUDE), $(wildcard src/*.cpp))
TARGETS = $(SRCS:src/%.cpp=bin/%)

all: $(TARGETS)

bin/%: src/%.cpp
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
