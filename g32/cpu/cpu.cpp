


#define BANK_MODE 3
#define PORT_MODE 3
#define CORE_COUNT 1
#define SF_MODE 3
#define REG_SIZE 1024



#include "includes.h"
#include "config.h"
#include "dep.hpp"
#include "core/core.cpp"



int main() {
    array<Core, CORE_COUNT> cores;
    array<Memory*, CORE_COUNT> memories;
    array<atomic<Reg>, PORT_SIZE> ports;
    init_cores(cores,memories,ports);
    

    #if SINGLE_THREADED
        for(auto& core : cores){
            if(core.get_sf(sf_map::mode) != 0){
                core.clock();
            }
        }
    #else
        for(auto& core : cores){
            std::thread core_thread(core.start_core);
        }
    #endif
    
}