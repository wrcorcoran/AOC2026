CXXFLAGS=-I. -std=c++23 -MMD -MP
SRCS=main.cpp $(wildcard src/day_*/*.cpp)
OBJS=$(SRCS:%.cpp=build/%.o)
DAYS=$(notdir $(wildcard src/day_*))
MAKEFLAGS += -j$(shell nproc)
.PHONY: all clean $(DAYS) a b

all: main
	./main

main: $(OBJS)
	g++ $^ -o $@

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	g++ $(CXXFLAGS) -c $< -o $@

-include $(OBJS:.o=.d)

$(DAYS): main
	./main $@ $(filter a b,$(MAKECMDGOALS))

a b:
	@:

clean:
	rm -rf build main
