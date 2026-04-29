# Alternate build path — requires `make`. Primary path is `bash build.sh`.

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Wno-unused-parameter -O2 -Isrc
LDLIBS   := -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

SRC := $(shell find src -name '*.cpp')
OBJ := $(SRC:.cpp=.o)
OUT := SnowBros.exe

all: $(OUT)

$(OUT): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $@ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	find src -name '*.o' -delete
	rm -f $(OUT)

.PHONY: all clean
