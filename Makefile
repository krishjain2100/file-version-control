CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
CPPFLAGS = -Iinclude -MMD -MP

SRCS = $(wildcard src/*.cpp)
OBJS = $(SRCS:src/%.cpp=build/%.o)
TARGET = build/file_version_control

.PHONY: all run test clean

all: $(TARGET)

run: all
	@./$(TARGET)

test: all
	@tests/run.sh $(TARGET)

$(TARGET): $(OBJS)
	@$(CXX) $^ -o $@

build/%.o: src/%.cpp Makefile
	@mkdir -p $(@D)
	@echo "Compiling $<"
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

# The headers that each object depends on
-include $(OBJS:.o=.d)

clean:
	@rm -rf build
