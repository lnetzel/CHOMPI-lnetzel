# Minimal host build for the TAPE trim-control and recording tests.
# Needs any host C++14 compiler (g++ or clang++). From an MSYS2 bash shell:
#   make -C firmware/chompi-tape/code/tests test
# Note: MSYS2's base install has no compiler; install one with e.g.
#   pacman -S mingw-w64-ucrt64-gcc   # then run make with CXX from that env

CXX      ?= g++
CXXFLAGS ?= -std=gnu++14 -Wall -Wextra -Werror -I../src -I../libs/libDaisy/src

BUILD_DIR = build
BIN       = $(BUILD_DIR)/trim_controls_test
RECORDING_BIN = $(BUILD_DIR)/sample_recording_test

$(BIN): trim_controls_test.cpp ../src/TrimValidation.h
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ trim_controls_test.cpp

$(RECORDING_BIN): sample_recording_test.cpp ../src/SampleRecording.h ../libs/libDaisy/src/daisy_core.h
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ sample_recording_test.cpp

.PHONY: test test-recording
test: $(BIN) $(RECORDING_BIN)
	./$(BIN)
	./$(RECORDING_BIN)

test-recording: $(RECORDING_BIN)
	./$(RECORDING_BIN)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
