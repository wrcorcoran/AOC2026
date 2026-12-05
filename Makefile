SRCS=src/day_*/*.cpp
DAYS=$(notdir $(wildcard src/day_*))
.PHONY: all main clean $(DAYS) a b

all: main
	./main

main:
	g++ -I. -std=c++23 main.cpp $(SRCS) -o main

$(DAYS): main
	./main $@ $(filter a b,$(MAKECMDGOALS))

a b:
	@:

clean:
	rm main
