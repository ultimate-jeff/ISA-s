#pragma once

#include<iostream>
#include<cstdint>
#include<vector>
#include<array>
#include <string>
#include<cmath> // used for std::abs
#include<atomic> // used for sf and ports
#include <bit> // used for std::popcount

using std::cout;
using std::endl;
using std::string;
using std::uint8_t;
using std::uint16_t;
using std::uint32_t;
using std::uint64_t;
using std::int8_t;
using std::int16_t;
using std::int32_t;
using std::int64_t;
using std::vector;
using std::array;
using std::atomic;

enum status_map : int8_t {

    
    stopping = 7,
    ready = 6,
    uninitialized = 5,
    active = 4,
    wating = 3,
    busy = 2,
    complete = 1,
    Null = 0,
    error = -1,
    lock_error = -2,
    time_out = -3,
    not_available = -4,
    out_of_range = -5,
    unknown = -6,
    unsupported = -7,
    not_found = -8,
    already_exsists = -9,
    version_error = -10,
    io_error = -11,
    underflow = -12,
    overflow = -13,
    invalid_data = -14,
    permission_error = -15,
    falt = -16


};
#define DEBUG_NONE 0
#define DEBUG_BASIC 1
#define DEBUG_INTERMEDIATE 3
#define DEBUG_ADVANCED 4


union Reg{
        uint32_t raw;
        int32_t sraw;
        float fraw;

        // ============decode phase maps===========
        struct {
            uint32_t p :24;
            uint32_t data : 8;
        }opcode;
        // splitting maps
        struct { // 8_8_8 splittimg map
            uint32_t p1 : 8;
            uint32_t p2 : 8;
            uint32_t p3 : 8;
            uint32_t opcode : 8;
        } bits_8_8_8;
        struct { // 8_16 splitting map
            uint32_t p1 : 8;
            uint32_t p2 : 16;
            uint32_t opcode : 8;
        } bits_8_16;
        struct { // 16_8 splitting map
            uint32_t p1 : 16;
            uint32_t p2 : 8;
            uint32_t opcode : 8;
        } bits_16_8;
        // =========register maps ============
        struct {
            uint32_t data : 16;
            uint32_t flags : 8;
            uint32_t meta_data : 8;
        }reg;
        struct {
            uint16_t bottom : 16;
            uint16_t top : 16;
        }seg_16;

    Reg(): raw(0){}
    Reg(uint32_t value): raw(value){}
    operator uint32_t() const{
        return raw;
    }
    Reg& operator=(uint32_t value){
        raw = value;
        return *this;
    }
};


struct Memory;