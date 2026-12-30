#pragma once
#include "includes.h"
/*
this is a config
*/

#ifdef AVALABLE_MEMORY
#else
    #define AVALABLE_MEMORY 6144 // 6KB to be safe
#endif

// Note g32 requiers 4KB of memory (to run g32 in with 4KB or memory sf needs to be compresed to 64 words and no bank,ports,and 1 core and regs will have enough space for 512 words )
#ifdef RAM_SIZE
#else
    #define RAM_SIZE 1048576 // 1GB ram
#endif

#define ISA_VERSION 1


#ifdef CORE_COUNT
#else
    #define CORE_COUNT 2
#endif


#ifdef BANK_MODE
#else
    #define BANK_MODE 1 // 1 == high, 0 == mid, -1 == low
#endif

#ifdef SF_MODE
#else
    #define SF_MODE 1 // 1 == high, 0 == mid, -1 == low
#endif

#ifdef PORT_MODE
#else
    #define PORT_MODE 1
#endif

// must be pow of 2
#ifdef REG_SIZE
#else
    #define REG_SIZE 4096
#endif

#define REG_MASK (REG_SIZE - 1)

#ifdef STALL_TIME
#else
    #define STALL_TIME 1 // used for stall instruction and should be in microseconds
#endif

#if BANK_MODE == 1
    #define BANK_SIZE 256
    #define BANK_MASK (BANK_SIZE - 1)
#elif BANK_MODE == 0
    #define BANK_SIZE 128
    #define BANK_MASK (BANK_SIZE - 1)
#else
    #define BANK_SIZE 1
    #define BANK_MASK (BANK_SIZE - 1)
#endif

#if SF_MODE == 1
    #define SF_SIZE 256
    #define SF_MASK (SF_SIZE - 1)
#elif SF_MODE == 0
    #define SF_SIZE 128
    #define SF_MASK (SF_SIZE - 1)
#else
    #define SF_SIZE 1
    #define SF_MASK (SF_SIZE - 1)
#endif

#if PORT_MODE == 1
    #define PORT_SIZE 256
    #define PORT_MASK (PORT_SIZE -1)
#elif PORT_MODE == 0
    #define PORT_SIZE 128
    #define PORT_MASK (PORT_SIZE -1)
#else
    #define PORT_SIZE 1
    #define PORT_MASK (PORT_SIZE -1)
#endif

#ifdef CORE_COUNT
#else
    #define CORE_COUNT 2
#endif

#define MEMORY_SIZE (((REG_SIZE + SF_SIZE + BANK_SIZE) * CORE_COUNT) + PORT_SIZE)

#if MEMORY_SIZE > AVALABLE_MEMORY
    #define ERROR status_map::error
#else
    #define EROR status_map::Null
#endif

#define ENV_ERROR = -1
#define ENV_NULL = 0
#define ENV_X86_64_GCC 1
#define ENV_WINDOWS_X86_64 2
#define EVV_LINUX_X86_64 3
#define ENV_MAC_ARM64 4
#define ENV_ESP32 5
#define ENV_RASPBERRY_PI 6

#ifdef ENV
#else   
    #define EVN ENV_WINDOWS_X86_64 // 
    /*
    0 = unknown ( stick to c standard stuff)
    1 = windows-x86_64
    2 = linux-x86_64
    3 = mac-arm64
    4 = microcontolor ( 80%+ of c++ libs supported and multy core)
    */
#endif


#define THREAD_SLEEP_TIME 8 // in micro secons

#ifdef READ_MEMORY_ORDER
#else
    #define READ_MEMORY_ORDER (std::memory_order_relaxed)
#endif
#ifdef WRITE_MEMORY_ORDER
#else
    #define WRITE_MEMORY_ORDER (std::memory_order_relaxed)
#endif

#ifdef AVALABLE_THREADS
#else
    #define AVALABLE_THREADS 1
#endif

#if AVALABLE_THREADS < CORE_COUNT
    #define SINGLE_THREADED true
#else
    #define SINGLE_THREADED false
#endif

#if !SINGLE_THREADED
    #include<thread>
    #include<chrono>
#endif



