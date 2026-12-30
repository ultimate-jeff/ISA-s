#pragma once
#include "includes.h"
/*
this file is where you put all the isa's hardwhere dependancies 



*/

namespace logger{
    // for logging and error and debuging
    
    void error(string msg);
    // must handle errors
    void error(string msg,float sevarity);

    void log(string msg);


} // namespace logger


namespace dep{

Reg get_ext(uint8_t cid,int addr);

void set_ext(uint8_t cid,Reg& value,int addr);



void write_port_hook(uint8_t cid,uint16_t port,Reg value);
// this is called every time Memory::set_port(uint16_t addr,Reg& value) is called

void read_port_hook(uint8_t cid,uint16_t port,Reg value);
// this is called every time Memory::get_port(uint16_t addr) is called


void write_ram(Memory& core,Reg& value,uint32_t ptr);

Reg read_ram(Memory& core,uint32_t ptr);


// these 2 must return a status 
int8_t pull_bank(Memory& core,uint32_t bank_addr);
// this can be sync or async but it should load the Memory.bank with what is at the bank addr

int8_t push_bank(Memory& core,uint32_t bank_addr);
// this one can be sync or async and should push Memory.bank out to the bank bus



void dump(uint16_t addr,Reg value,const string mu="regs");
// this is to output debug data about the given reg 

void stall_for(uint8_t cid,uint32_t time);
// this is for platform spasific stall methods

uint32_t rand_(uint8_t cid,uint32_t seed);
// genorates a random number

}

