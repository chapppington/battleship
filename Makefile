BUILD := build

.PHONY: all build run client test clean

all: build

$(BUILD)/conan_toolchain.cmake: conanfile.txt
	conan install . --output-folder=$(BUILD) --build=missing -s build_type=Release

$(BUILD)/CMakeCache.txt: CMakeLists.txt $(BUILD)/conan_toolchain.cmake
	cmake -S . -B $(BUILD) -DCMAKE_TOOLCHAIN_FILE=$(BUILD)/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release

build: $(BUILD)/CMakeCache.txt
	cmake --build $(BUILD)

run: build
	./$(BUILD)/bin/server

client: build
	./$(BUILD)/bin/client

test: build
	ctest --test-dir $(BUILD) --output-on-failure

clean:
	rm -rf $(BUILD)
