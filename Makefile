CXX = g++
CXXFLAGS = -g -std=c++17 -Wall -pedantic
LDFLAGS = -lncurses

SOURCES = $(wildcard ./src/*.cpp)
HEADERS = $(wildcard ./src/*.hpp)
OBJS = $(SOURCES:.cpp=.o)

all: compile doc

compile: kapusan1

valgrind: kapusan1
	valgrind ./kapusan1

run: kapusan1
	./kapusan1

kapusan1: $(OBJS)
	$(CXX) $^ -o kapusan1 $(LDFLAGS)

%.o: %cpp
	$(CXX) $(CXXFLAGS) -c $^ -o $@
doc: kapusan1
	doxygen Doxyfile

clean:
	-rm -f ./src/*.o
	-rm -rf ./doc/*
	-rm -f kapusan1

Makefile.d: $(SOURCES) $(HEADERS)
	g++ -MM $(SOURCES) > Makefile.d
