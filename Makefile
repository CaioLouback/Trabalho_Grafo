CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -Wpedantic

EXECUTAVEL := build/maximo_folhas
FONTES := src/cli/main.cpp

.PHONY: all clean

all: $(EXECUTAVEL)

$(EXECUTAVEL): $(FONTES) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 $(LDFLAGS) $(FONTES) $(LDLIBS) -o $@

clean:
	rm -f -- $(EXECUTAVEL)
