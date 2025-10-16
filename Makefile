all: debug/generic_stack

debug/generic_stack: debug/main.o debug/stack.o
	clang++ -Wall -Werror --std=c++11 -pedantic -g debug/stack.o debug/main.o -o debug/generic_stack

debug/main.o: src/main.cpp include/stack.hpp
	clang++ -Wall -Werror --std=c++11 -pedantic -I include/ -c -g -o debug/main.o src/main.cpp

debug/stack.o: src/stack.cpp include/stack.hpp
	clang++ -Wall -Werror --std=c++11 -pedantic -I include/ -c -g -o debug/stack.o src/stack.cpp

clean:
	rm -f debug/* release/*
