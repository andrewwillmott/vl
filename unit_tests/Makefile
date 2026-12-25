#
# Makefile for the VL unit tests
#
#   make            build and run both release and debug configurations
#   make release    optimised build, VL asserts compiled out
#   make debug      VL_DEBUG build, VL asserts routed to the test framework
#   make clean
#
# Pass test filters via ARGS, e.g. make debug ARGS="Quat -v"
#

ifeq ($(origin CXX), default) # gmake defaults this to g++ instead of c++
	CXX = c++
endif

CXXFLAGS ?= --std=c++11
WARNINGS  = -Wall
INCLUDES  = -I. -I../include    # '.' first so our VLConfig.hpp wins
REL_OPTS  = -O3
DBG_OPTS  = -O0 -g -DVL_DEBUG

BUILD_DIR = build

LIB_SOURCES  = LibVLf.cpp LibVLd.cpp LibVLfd.cpp LibVLi.cpp LibVLu8.cpp
TEST_SOURCES = $(wildcard *.cpp)
SOURCES      = $(LIB_SOURCES) $(TEST_SOURCES)

DEPS = $(wildcard *.hpp *.inl ../include/*.hpp ../include/VL/*.hpp ../src/VL/*.cpp)

REL_OBJS = $(addprefix $(BUILD_DIR)/release/, $(SOURCES:.cpp=.o))
DBG_OBJS = $(addprefix $(BUILD_DIR)/debug/,   $(SOURCES:.cpp=.o))

vpath %.cpp . ../src

.PHONY: all check release debug clean

all: check

check: release debug

release: $(BUILD_DIR)/vl_unit_tests
	./$(BUILD_DIR)/vl_unit_tests $(ARGS)

debug: $(BUILD_DIR)/vl_unit_tests_debug
	./$(BUILD_DIR)/vl_unit_tests_debug $(ARGS)

$(BUILD_DIR)/vl_unit_tests: $(REL_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/vl_unit_tests_debug: $(DBG_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/release/%.o: %.cpp $(DEPS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(REL_OPTS) $(WARNINGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/debug/%.o: %.cpp $(DEPS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DBG_OPTS) $(WARNINGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
