CXX ?= g++
CC ?= gcc
CXXFLAGS ?= -O2 -g -std=c++17 -Wall -Wextra -Wpedantic -MMD -MP
CPPFLAGS += -Iinclude
BUILD := build
CORE_SRC := $(wildcard src/core/*.cpp) $(wildcard src/api/*.cpp)
CORE_OBJS := $(patsubst %.cpp,$(BUILD)/%.o,$(CORE_SRC))
FRONT_SRC := $(wildcard src/frontend/*.cpp) $(wildcard src/platform/*.cpp)
FRONT_OBJS := $(patsubst %.cpp,$(BUILD)/%.o,$(FRONT_SRC))
WX_FLAGS := $(shell wx-config --cxxflags 2>/dev/null)
WX_LIBS := $(shell wx-config --libs core,base 2>/dev/null)
SDL_FLAGS := $(shell sdl2-config --cflags 2>/dev/null)
SDL_LIBS := $(shell sdl2-config --libs 2>/dev/null)
ZIP_LIBS := -lz

.PHONY: all core frontend clean test check-core check-sanitized help
all: frontend
core: $(BUILD)/libCipherGameGearCore.so
frontend: $(BUILD)/CipherGameGear

$(BUILD)/libCipherGameGearCore.so: $(CORE_OBJS) src/api/exports.map
	$(CXX) -shared -Wl,-soname,libCipherGameGearCore.so -Wl,--version-script,src/api/exports.map -o $@ $(CORE_OBJS) $(ZIP_LIBS)

$(BUILD)/src/core/%.o: src/core/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -fPIC -fvisibility=hidden -c $< -o $@

$(BUILD)/src/api/%.o: src/api/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -fPIC -fvisibility=hidden -DCIPHERGG_BUILD -c $< -o $@

$(BUILD)/src/frontend/%.o: src/frontend/%.cpp
	@mkdir -p $(dir $@)
	@if ! command -v wx-config >/dev/null || ! command -v sdl2-config >/dev/null; then echo 'Install libwxgtk3.2-dev and libsdl2-dev to build frontend.'; exit 1; fi
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(WX_FLAGS) $(SDL_FLAGS) -c $< -o $@

$(BUILD)/src/platform/%.o: src/platform/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD)/CipherGameGear: $(BUILD)/libCipherGameGearCore.so $(FRONT_OBJS)
	$(CXX) $(CXXFLAGS) $(FRONT_OBJS) -o $@ -L$(BUILD) -lCipherGameGearCore $(WX_LIBS) $(SDL_LIBS) -Wl,-rpath,'$$ORIGIN'

$(BUILD)/test_core: tests/test_core.cpp $(CORE_SRC)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_core.cpp $(wildcard src/core/*.cpp) src/platform/storage.cpp src/platform/bindings.cpp -o $@ $(ZIP_LIBS)

$(BUILD)/test_hardware: tests/test_hardware.cpp $(CORE_SRC)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_hardware.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

$(BUILD)/test_abi: tests/test_abi.c $(BUILD)/libCipherGameGearCore.so
	$(CC) -std=c11 -Wall -Wextra -Iinclude tests/test_abi.c -L$(BUILD) -lCipherGameGearCore -Wl,-rpath,'$$ORIGIN' -o $@ $(ZIP_LIBS)

$(BUILD)/test_dlopen: tests/test_dlopen.c $(BUILD)/libCipherGameGearCore.so
	$(CC) -std=c11 -Wall -Wextra -Iinclude tests/test_dlopen.c -ldl -o $@ $(ZIP_LIBS)

$(BUILD)/test_cpu_cp03: tests/test_cpu_cp03.cpp $(CORE_SRC)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cpu_cp03.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

check-core: $(BUILD)/test_core $(BUILD)/test_hardware $(BUILD)/test_cpu_cp03 $(BUILD)/test_abi $(BUILD)/test_dlopen $(BUILD)/test_cp04 $(BUILD)/test_cp05 $(BUILD)/test_cp06 $(BUILD)/test_cp07 $(BUILD)/test_cp08 $(BUILD)/test_cp09 $(BUILD)/test_cp10 $(BUILD)/test_cp11 $(BUILD)/test_cp12 $(BUILD)/test_cp13 $(BUILD)/test_cp14 $(BUILD)/test_cp15 $(BUILD)/test_cp16_zip $(BUILD)/test_cp17_boot $(BUILD)/test_cp18_eeprom $(BUILD)/test_cp19_vdp_raster
	$(BUILD)/test_core
	$(BUILD)/test_hardware
	$(BUILD)/test_cpu_cp03
	$(BUILD)/test_cp04
	$(BUILD)/test_cp05
	$(BUILD)/test_cp06
	$(BUILD)/test_cp07
	$(BUILD)/test_cp08
	$(BUILD)/test_cp09
	$(BUILD)/test_cp10
	$(BUILD)/test_cp11
	$(BUILD)/test_cp12
	$(BUILD)/test_cp13
	$(BUILD)/test_cp14
	$(BUILD)/test_cp15
	$(BUILD)/test_cp16_zip
	$(BUILD)/test_cp17_boot
	$(BUILD)/test_cp18_eeprom
	$(BUILD)/test_cp19_vdp_raster
	$(BUILD)/test_abi
	$(BUILD)/test_dlopen $(BUILD)/libCipherGameGearCore.so

check-sanitized: check-zip-sanitized
	@mkdir -p $(BUILD)
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cpu_cp03.cpp $(wildcard src/core/*.cpp) -o $(BUILD)/test_cpu_cp03_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cpu_cp03_sanitized
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp04.cpp $(wildcard src/core/*.cpp) -o $(BUILD)/test_cp04_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp04_sanitized
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp05.cpp $(wildcard src/core/*.cpp) src/platform/storage.cpp src/api/api.cpp -o $(BUILD)/test_cp05_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp05_sanitized
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp06.cpp $(wildcard src/core/*.cpp) src/api/api.cpp -o $(BUILD)/test_cp06_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp06_sanitized
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp07.cpp $(wildcard src/core/*.cpp) src/api/api.cpp -o $(BUILD)/test_cp07_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp07_sanitized
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp08.cpp $(wildcard src/core/*.cpp) src/api/api.cpp -o $(BUILD)/test_cp08_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp08_sanitized
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp09.cpp $(wildcard src/core/*.cpp) -o $(BUILD)/test_cp09_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp09_sanitized

test: check-core
clean:
	rm -rf $(BUILD)
help:
	@echo 'make core             Build portable shared library (requires zlib development files)'
	@echo 'make frontend         Build wxWidgets/SDL2 frontend using .so'
	@echo 'make check-core       Run unit tests including ZIP ROM support, C ABI integration and dlopen test'
	@echo 'make check-zip-sanitized  Run focused ZIP loader ASan/UBSan test'
	@echo 'make clean'
-include $(CORE_OBJS:.o=.d) $(FRONT_OBJS:.o=.d)

$(BUILD)/test_cp04: tests/test_cp04.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp04.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

.PHONY: check-cp04
check-cp04: $(BUILD)/test_cp04
	$(BUILD)/test_cp04

$(BUILD)/test_cp05: tests/test_cp05.cpp $(wildcard src/core/*.cpp) src/platform/storage.cpp $(BUILD)/libCipherGameGearCore.so
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp05.cpp $(wildcard src/core/*.cpp) src/platform/storage.cpp -L$(BUILD) -lCipherGameGearCore -Wl,-rpath,'$$ORIGIN' -o $@ $(ZIP_LIBS)

$(BUILD)/test_cp06: tests/test_cp06.cpp $(wildcard src/core/*.cpp) src/api/api.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp06.cpp $(wildcard src/core/*.cpp) src/api/api.cpp -o $@ $(ZIP_LIBS)
.PHONY: check-cp06
check-cp06: $(BUILD)/test_cp06
	$(BUILD)/test_cp06
	$(BUILD)/test_cp07

$(BUILD)/test_cp07: tests/test_cp07.cpp $(wildcard src/core/*.cpp) $(BUILD)/libCipherGameGearCore.so
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp07.cpp $(wildcard src/core/*.cpp) -L$(BUILD) -lCipherGameGearCore -Wl,-rpath,'$$ORIGIN' -o $@ $(ZIP_LIBS)
.PHONY: check-cp07
check-cp07: $(BUILD)/test_cp07
	$(BUILD)/test_cp07

$(BUILD)/test_cp08: tests/test_cp08.cpp $(wildcard src/core/*.cpp) $(BUILD)/libCipherGameGearCore.so
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp08.cpp $(wildcard src/core/*.cpp) -L$(BUILD) -lCipherGameGearCore -Wl,-rpath,'$$ORIGIN' -o $@ $(ZIP_LIBS)

.PHONY: check-cp08
check-cp08: $(BUILD)/test_cp08
	$(BUILD)/test_cp08

$(BUILD)/test_cp09: tests/test_cp09.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp09.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

.PHONY: check-cp09
check-cp09: $(BUILD)/test_cp09
	$(BUILD)/test_cp09

$(BUILD)/test_cp10: tests/test_cp10.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp10.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

.PHONY: check-cp10
check-cp10: $(BUILD)/test_cp10
	$(BUILD)/test_cp10
	$(BUILD)/test_cp11

$(BUILD)/test_cp11: tests/test_cp11.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp11.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

$(BUILD)/test_cp12: tests/test_cp12.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp12.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

$(BUILD)/test_cp13: tests/test_cp13.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp13.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

$(BUILD)/test_cp14: tests/test_cp14.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp14.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

.PHONY: check-cp14
check-cp14: $(BUILD)/test_cp14
	$(BUILD)/test_cp14

$(BUILD)/test_cp15: tests/test_cp15.cpp $(wildcard src/core/*.cpp) src/api/api.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp15.cpp $(wildcard src/core/*.cpp) src/api/api.cpp -o $@ $(ZIP_LIBS)
.PHONY: check-cp15
check-cp15: $(BUILD)/test_cp15
	$(BUILD)/test_cp15

$(BUILD)/test_cp16_zip: tests/test_cp16_zip.cpp $(wildcard src/core/*.cpp) src/api/api.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp16_zip.cpp $(wildcard src/core/*.cpp) src/api/api.cpp -o $@ $(ZIP_LIBS)

.PHONY: check-zip-sanitized
check-zip-sanitized:
	@mkdir -p $(BUILD)
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp16_zip.cpp $(wildcard src/core/*.cpp) src/api/api.cpp -o $(BUILD)/test_cp16_zip_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp16_zip_sanitized

$(BUILD)/test_cp17_boot: tests/test_cp17_boot.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp17_boot.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

$(BUILD)/test_cp18_eeprom: tests/test_cp18_eeprom.cpp $(wildcard src/core/*.cpp) src/api/api.cpp src/platform/storage.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp18_eeprom.cpp $(wildcard src/core/*.cpp) src/api/api.cpp src/platform/storage.cpp -o $@ $(ZIP_LIBS)
.PHONY: check-cp18 check-cp18-sanitized
check-cp18: $(BUILD)/test_cp18_eeprom
	$(BUILD)/test_cp18_eeprom
check-cp18-sanitized:
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp18_eeprom.cpp $(wildcard src/core/*.cpp) src/api/api.cpp src/platform/storage.cpp -o $(BUILD)/test_cp18_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp18_sanitized

$(BUILD)/test_cp19_vdp_raster: tests/test_cp19_vdp_raster.cpp $(wildcard src/core/*.cpp)
	@mkdir -p $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_cp19_vdp_raster.cpp $(wildcard src/core/*.cpp) -o $@ $(ZIP_LIBS)

.PHONY: check-cp19 check-cp19-sanitized
check-cp19: $(BUILD)/test_cp19_vdp_raster
	$(BUILD)/test_cp19_vdp_raster

check-cp19-sanitized:
	@mkdir -p $(BUILD)
	$(CXX) -std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Iinclude tests/test_cp19_vdp_raster.cpp $(wildcard src/core/*.cpp) -o $(BUILD)/test_cp19_vdp_raster_sanitized $(ZIP_LIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 $(BUILD)/test_cp19_vdp_raster_sanitized
