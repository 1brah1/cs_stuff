CC = g++
CPPFLAGS = -std=c++11 -g -Wall -Wextra
SRCS = main.cpp test.cpp
DEPS = $(SRCS:.cpp=.d)

ifneq ($(OS), Windows_NT)
RM = -rm
ifeq ($(shell uname), Linux)
# Enable AddressSanitizer and UndefinedBehaviorSanitizer on Linux
CPPFLAGS += -fsanitize=address,undefined,leak
endif
RUN_TEST = ./run_tests
else
RM = -del
RUN_TEST = run_tests.exe
endif

.PHONY: all test clean

all: pa3

pa3: main.o
	$(CC) -o $@ $^ $(CPPFLAGS)

run_tests: test.o
	$(CC) -o $@ $^ $(CPPFLAGS)

test: run_tests
	$(RUN_TEST)

-include $(DEPS)

%.o: %.cpp
	$(CC) -MMD -MP -c -o $@ $< $(CPPFLAGS)

clean:
	$(RM) -f *.o *.d pa3 pa3.exe run_tests run_tests.exe
