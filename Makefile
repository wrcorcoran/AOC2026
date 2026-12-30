CXXFLAGS=-I. -std=c++26 -MMD -MP
SRCS=main.cpp $(wildcard src/day_*/*.cpp)
OBJS=$(SRCS:%.cpp=build/%.o)
DAYS=$(notdir $(wildcard src/day_*))
MAKEFLAGS += -j$(shell nproc)
.PHONY: all clean profile $(DAYS) a b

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

# Profile with gprof: make profile DAY=day_10 PART=b
# Separate optimized build in build/prof; static so malloc/free show up too.
PROF_FLAGS=-O2 -g -pg
PROF_OBJS=$(SRCS:%.cpp=build/prof/%.o)

build/prof/%.o: %.cpp
	@mkdir -p $(dir $@)
	g++ $(CXXFLAGS) $(PROF_FLAGS) -c $< -o $@

build/prof/main: $(PROF_OBJS)
	g++ -pg -static $^ -o $@

-include $(PROF_OBJS:.o=.d)

profile: build/prof/main
	@rm -f build/prof/gmon.*
	GMON_OUT_PREFIX=build/prof/gmon ./build/prof/main $(DAY) $(PART)
	@gprof -b --no-demangle ./build/prof/main build/prof/gmon.* | c++filt -p > build/prof/report.txt
	@head -20 build/prof/report.txt | cut -c1-140
	@echo "Full report with call graph: build/prof/report.txt"

clean:
	rm -rf build main
