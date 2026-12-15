# Standalone devkitPro build for 3DS WiFi Manager.
DEVKITPRO ?= /opt/devkitpro
DEVKITARM ?= $(DEVKITPRO)/devkitARM
TOOLS := $(DEVKITPRO)/tools/bin
PREFIX := $(DEVKITARM)/bin/arm-none-eabi-
CXX := $(PREFIX)g++

TARGET := 3ds_wifi_manager
BUILD := build
SOURCES := source/main.cpp source/profiles.cpp source/ui.cpp
OBJECTS := $(patsubst source/%.cpp,$(BUILD)/%.o,$(SOURCES))

ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CXXFLAGS := -std=gnu++17 -O2 -Wall -Wextra -Wno-unused-parameter -fno-rtti -fno-exceptions \
            -ffunction-sections -fdata-sections -mword-relocations $(ARCH) -D__3DS__ \
            -Iinclude -I$(DEVKITPRO)/libctru/include -I$(DEVKITPRO)/portlibs/3ds/include
LDFLAGS := -specs=3dsx.specs $(ARCH) -Wl,--gc-sections \
           -L$(DEVKITPRO)/libctru/lib -L$(DEVKITPRO)/portlibs/3ds/lib
LIBS := -lcitro2d -lcitro3d -lctru -lm
BANNERTOOL ?= bannertool

.PHONY: all clean
all: $(BUILD)/$(TARGET).3dsx $(BUILD)/$(TARGET).bnr

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: source/%.cpp include/app.hpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJECTS)
	$(CXX) $(LDFLAGS) -Wl,-Map,$(BUILD)/$(TARGET).map -o $@ $^ $(LIBS)

$(BUILD)/$(TARGET).smdh: assets/icon.png | $(BUILD)
	$(TOOLS)/smdhtool --create "3DS WiFi Manager" "Y2K Wi-Fi profile manager" "Homebrew" $< $@

assets/silence.wav: tools/make_silence.py
	python3 tools/make_silence.py $@

$(BUILD)/$(TARGET).bnr: assets/banner.png assets/silence.wav | $(BUILD)
	$(BANNERTOOL) makebanner -i assets/banner.png -a assets/silence.wav -o $@

$(BUILD)/$(TARGET).3dsx: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).smdh
	$(TOOLS)/3dsxtool $< $@ --smdh=$(BUILD)/$(TARGET).smdh

clean:
	rm -rf $(BUILD)
