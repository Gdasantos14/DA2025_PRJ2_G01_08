# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -pedantic -Wall -Wuninitialized -Werror -g -lm -Iinclude -Ianalysis
LDFLAGS = -lglpk

# Automatically collect source and header files
CPP_FILES := $(wildcard *.cpp) $(wildcard src/*.cpp) $(wildcard analysis/*.cpp)
HEADERS := $(wildcard include/*.h) $(wildcard analysis/*.h)
PROG := app

$(PROG): $(CPP_FILES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CPP_FILES) -o $(PROG) $(LDFLAGS)

clean:
	rm -f $(PROG)
