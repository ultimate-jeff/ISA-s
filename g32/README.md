# G32
Made by Matthew R

## What is G32?

G32 is a 32-bit CPU architecture based on G20, C32, and C32P.

G32 is designed for emulation on x86_64 and ESP32 platforms.

## The instruction set

The instruction set won't be included in this README. However, there is a document called `g32 - Sheet1.pdf` containing a version of the instruction set and some of its documentation.

## Requirements for G32 emulation

- 6 KB+ of memory (not taking into account the size of the compiled program).
- Should be compiled with G++ (it should work with others, but compatibility issues may occur).
- Must support the required C++ libraries.

## Required libraries

- `iostream`
- `cstdint`
- `array`
- `string`
- `cmath`
- `atomic`
- `bit`

## How to use

### Config

To configure the emulator you will use `cpu/config.h` or ```cpp
#define CONFIG_NAME value
// set config before including any of the g32 files
#include "cpu.cpp"
```

### Dependencies

Before running anything, you need to configure `cpu/dep.hpp`. This is where the emulator's external dependencies are defined, such as RAM read/write capabilities and more.

### Bootloading
// will be adding bootloading support later ...
