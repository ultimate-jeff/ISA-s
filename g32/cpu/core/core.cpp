#pragma once

#include "../includes.h"
#include "memory.hpp"
#include "alu.hpp"
#include "../dep.hpp"
//#include "../../interface.cpp"




struct Core : Memory{

    template<alu::alu_map op>
    inline
    void exec_alu16(Reg& inst,uint16_t off1,uint16_t off2,uint16_t off3){
        get_reg(inst.bits_8_8_8.p3,off3) = alu::_16<op>(get_reg(inst.bits_8_8_8.p1,off1),get_reg(inst.bits_8_8_8.p2,off2));
    }
    inline
    void do_intrp(uint8_t target_cid,Reg& intrp_ptr,Reg& ret_reg){
        auto& core = get_core(target_cid);
        if(core.get_sf(sf_map::interuptable).reg.data != 0){
            core.set_sf(sf_map::interuptable,false);
            core.set_sf(sf_map::intrp_mode_save,core.get_sf(sf_map::mode));
            core.set_sf(sf_map::intrp_clk_save,core.get_sf(sf_map::clk));

            core.set_sf(sf_map::intrp_ptr,intrp_ptr);
            core.set_sf(sf_map::clk,core.get_sf(sf_map::intrp_ptr));
            core.set_sf(sf_map::mode,mode_map::os);
            ret_reg.reg.data = status_map::complete;
        }else{
            ret_reg.reg.data = (uint16_t)status_map::lock_error;
        }
    }

    void user_ops(Reg& inst,uint16_t& off1,uint16_t& off2,uint16_t& off3 ){

        switch(inst.opcode.data){
            case op_map::hlt:set_sf(sf_map::mode,0);
            break;
            case op_map::lrv:
                get_reg(inst.bits_8_16.p1,off1).reg.data = inst.bits_8_16.p2;
                break;
            case op_map::lrt:
                get_reg(inst.bits_8_16.p1,off1).seg_16.top = inst.bits_8_16.p2;
                break;
            case op_map::move:
                get_reg(inst.bits_8_8_8.p2,off2) = get_reg(inst.bits_8_8_8.p1,off1);
                break;
            case op_map::offs_ptr:
                get_reg(inst.bits_8_8_8.p1,off1) = get_reg(get_reg(inst.bits_8_8_8.p2,off2).bits_8_8_8.p3,get_sf(sf_map::ptr_offs).reg.data); 
                break;
            case op_map::dump_reg:
                dep::dump(apply_offs(inst.bits_8_8_8.p1,off1),get_reg(inst.bits_8_8_8.p1,off1),"regs");
                break;
            case op_map::dump_sf:
                dep::dump(inst.bits_8_8_8.p1,get_sf(inst.bits_8_8_8.p1),"sf");
                break;
            case op_map::add: 
                exec_alu16<alu::alu_map::add>(inst,off1,off2,off3);               
                break;
            case op_map::sub:
                exec_alu16<alu::alu_map::sub>(inst,off1,off2,off3);               
                break;
            case op_map::adi:
                get_reg(inst.bits_8_16.p1,off1) = alu::_16<alu::alu_map::add>(get_reg(inst.bits_8_16.p1,off1),to_imm(inst.bits_8_16.p2));
                break;
            case op_map::sdi:
                get_reg(inst.bits_8_16.p1,off1) = alu::_16<alu::alu_map::sub>(get_reg(inst.bits_8_16.p1,off1),to_imm(inst.bits_8_16.p2));
                break;
            case op_map::AND:
                exec_alu16<alu::alu_map::and_>(inst,off1,off2,off3);               
                break;
            case op_map::NAND:
                exec_alu16<alu::alu_map::nand_>(inst,off1,off2,off3);               
                break;
            case op_map::OR:
                exec_alu16<alu::alu_map::or_>(inst,off1,off2,off3);               
                break;
            case op_map::XOR:
                exec_alu16<alu::alu_map::xor_>(inst,off1,off2,off3);               
                break;
            case op_map::shl:
                exec_alu16<alu::alu_map::shl>(inst,off1,off2,off3);               
                break;
            case op_map::shr:
                exec_alu16<alu::alu_map::shr>(inst,off1,off2,off3);               
                break;
            case op_map::shl_32:
            get_reg(inst.bits_8_8_8.p3,off3).raw = get_reg(inst.bits_8_8_8.p1,off1).raw << (get_reg(inst.bits_8_8_8.p2,off2).raw & 31);
                break;
            case op_map::shr_32:
                get_reg(inst.bits_8_8_8.p3,off3).raw = get_reg(inst.bits_8_8_8.p1,off1).raw >> (get_reg(inst.bits_8_8_8.p2,off2).raw & 31);
                break;
            case op_map::roll:{
                uint32_t value = get_reg(inst.bits_8_8_8.p1,off1).reg.data;
                uint32_t amount = get_reg(inst.bits_8_8_8.p3,off3).reg.data & 31;
                get_reg(inst.bits_8_8_8.p3, off3).raw = (value << amount) | (value >> ((32 - amount) & 31));
                break;
            }
            case op_map::rolr:{
                uint32_t value = get_reg(inst.bits_8_8_8.p1,off1).reg.data;
                uint32_t amount = get_reg(inst.bits_8_8_8.p3,off3).reg.data & 31;
                get_reg(inst.bits_8_8_8.p3, off3).raw = (value >> amount) | (value << ((32 - amount) & 31));
                break;
            }
            case op_map::mult:
                exec_alu16<alu::alu_map::mult>(inst,off1,off2,off3);               
                break;
            case op_map::int_div:
                exec_alu16<alu::alu_map::div>(inst,off1,off2,off3);               
                break;
            case op_map::popcount:
                get_reg(inst.bits_8_8_8.p2,off2).reg.data = std::popcount<uint16_t>(get_reg(inst.bits_8_8_8.p1,off1).reg.data);
                break;
            case op_map::cmp:{
                uint8_t masked_flags = get_reg(inst.bits_8_8_8.p1,off1).reg.flags & inst.bits_8_8_8.p3;
                set_sf(sf_map::do_jmp,(masked_flags == inst.bits_8_8_8.p2));
                break;
            }
            case op_map::jmpr:
                set_sf(sf_map::clk,(get_sf(sf_map::clk) + inst.bits_16_8.p1));
                break;
            case op_map::jmp:
                if(get_sf(sf_map::do_jmp).reg.data != 0) set_sf(sf_map::clk,inst.bits_16_8.p1);
                break;
            case op_map::jmpu:
                set_sf(sf_map::clk,inst.bits_16_8.p1);
                break;
            case op_map::call:
                append(get_sf(sf_map::clk),sf_map::cs_top);
                set_sf(sf_map::clk,inst.bits_16_8.p1);
                break;
            case op_map::ret:{
                Reg new_clk;
                pop(new_clk,sf_map::cs_top);
                set_sf(sf_map::clk,new_clk);
                break;
            }
            case op_map::ccall:
                if(get_sf(sf_map::do_jmp).reg.data != 0){
                    append(get_sf(sf_map::clk),sf_map::cs_top);
                    set_sf(sf_map::clk,inst.bits_16_8.p1);
                }
                break;
            case op_map::syscall:{
                set_sf(sf_map::sc_ret_addr,get_sf(sf_map::clk));
                set_sf(sf_map::sc_mode_save,get_sf(sf_map::mode)); 
                uint16_t value = get_reg(apply_offs(inst.bits_8_8_8.p1,get_sf(sf_map::sc_off).reg.data)).reg.data;
                if(value >= REG_SIZE){
                    value = get_sf(sf_map::sc_handler);
                }
                set_sf(sf_map::clk,value);
                set_sf(sf_map::mode,mode_map::kernal);
                break;
            }
            case op_map::syscall_2:{
                set_sf(sf_map::sc_ret_addr,get_sf(sf_map::clk));
                set_sf(sf_map::sc_mode_save,get_sf(sf_map::mode)); 
                set_sf(sf_map::clk,get_sf(sf_map::sc_handler).reg.data);
                set_sf(sf_map::mode,mode_map::kernal);
                break;
            }
            case op_map::min_:{
                auto& a = get_reg(inst.bits_8_8_8.p1,off1);
                auto& b = get_reg(inst.bits_8_8_8.p2,off2);
                Reg out;
                out.reg.data = (a.reg.data < b.reg.data) ? a.reg.data : b.reg.data;
                out.reg.flags = alu::gen_flags<false>(out.reg.data, 0, out.reg.data);
                get_reg(inst.bits_8_8_8.p3, off3) = out;
                break;
            }
            case op_map::max_:{
                auto& a = get_reg(inst.bits_8_8_8.p1,off1);
                auto& b = get_reg(inst.bits_8_8_8.p2,off2);
                Reg out;
                out.reg.data = (a.reg.data > b.reg.data) ? a.reg.data : b.reg.data;
                out.reg.flags = alu::gen_flags<false>(out.reg.data, 0, out.reg.data);
                get_reg(inst.bits_8_8_8.p3, off3) = out;
                break;
            }
            case op_map::abs_:{
                Reg out;
                int16_t value = int16_t(get_reg(inst.bits_8_8_8.p1, off1).reg.data);
                out.reg.data = abs(value);
                out.reg.flags = alu::gen_flags<false>(out.reg.data, 0, out.reg.data);
                if(value == -32768) out.reg.flags |= (1u << alu::flag_map::overflow_);
                get_reg(inst.bits_8_8_8.p2, off2) = out;
                break;
            }
            case op_map::stall_:
                for(int i = 0 ; i < get_reg(inst.bits_8_8_8.p1,off1).reg.data ; i++){
                    dep::stall_for(cid,STALL_TIME);
                }
                break;
            case op_map::nop:
                break;
            case op_map::rand_:
                get_reg(inst.bits_8_8_8.p2,off2).reg.data = dep::rand_(cid,inst.bits_8_8_8.p1);
                break;
            case op_map::jmpru:
                set_sf(sf_map::clk,get_sf(sf_map::clk).reg.data + inst.bits_8_8_8.p1);
                break;
            case op_map::imult:{
                exec_alu16<alu::alu_map::imult_>(inst,off1,off2,off3);   
                break;
            }
            case op_map::int_idiv:{
                exec_alu16<alu::alu_map::idiv>(inst,off1,off2,off3);   
                break;
            }
                
        }
    }
    void kernal_ops(Reg& inst,uint16_t& off1,uint16_t& off2,uint16_t& off3){
        switch(inst.opcode.data){
            case op_map::push_sf:
                set_sf(inst.bits_8_8_8.p2,get_reg(inst.bits_8_8_8.p1,off1));
                break;
            case op_map::push_sf_ptr:
                set_sf(get_reg(inst.bits_8_8_8.p2,off2).reg.data,get_reg(inst.bits_8_8_8.p1,off1));
                break;
            case op_map::push_cstate:
                get_core(inst.bits_8_8_8.p1).set_sf(inst.bits_8_8_8.p3,get_reg(inst.bits_8_8_8.p2,off2));
                break;
            case op_map::pull_cstate:
                get_reg(inst.bits_8_8_8.p2,off2) = get_core(inst.bits_8_8_8.p1).get_sf(inst.bits_8_8_8.p3);
                break;
        }
    }
    void app_ops(Reg& inst,uint16_t& off1,uint16_t& off2,uint16_t& off3){
        switch(inst.opcode.data){
            case op_map::push_bank:
                get_bank(inst.bits_8_8_8.p2) = get_reg(inst.bits_8_8_8.p1,off1);
                break;
            case op_map::pull_bank:
                get_reg(inst.bits_8_8_8.p1,off1) = get_bank(inst.bits_8_8_8.p2);
                break;
            case op_map::push_bank_ptr:
                get_bank(get_reg(inst.bits_8_8_8.p2,off2).reg.data) = get_reg(inst.bits_8_8_8.p1,off1);
                break;
            case op_map::pull_bank_ptr:
                get_reg(inst.bits_8_8_8.p1,off1) = get_bank(get_reg(inst.bits_8_8_8.p2,off2).reg.data);
                break;
            case op_map::ld_ptr:
                get_reg(inst.bits_8_8_8.p2,off2) = get_reg(get_reg(inst.bits_8_8_8.p1,off1).reg.data);
                break;
            case op_map::push_event:
                set_sf(sf_map::user_events,get_reg(inst.bits_8_8_8.p1,off1));
                break;
            case op_map::req_bank:
                get_reg(inst.bits_8_8_8.p2,off2).reg.data = dep::pull_bank(*this,get_reg(inst.bits_8_8_8.p1,off1).reg.data);
                break;
            case op_map::flsh_bank:
                get_reg(inst.bits_8_8_8.p2,off2).reg.data = dep::push_bank(*this,get_reg(inst.bits_8_8_8.p1,off1).reg.data);
                break;

        }   
    }
    void os_ops(Reg& inst,uint16_t& off1,uint16_t& off2,uint16_t& off3){
        switch(inst.opcode.data){
            case op_map::pull_sf:
                get_reg(inst.bits_8_8_8.p1,off1) = get_sf(inst.bits_8_8_8.p2);
                break;
            case op_map::fill_:{
                    Reg value = get_reg(inst.bits_8_8_8.p3,off3);
                    for(int i = get_reg(inst.bits_8_8_8.p1,off1) ; i < get_reg(inst.bits_8_8_8.p2,off2).reg.data;i++){
                        get_reg(i) = value;
                    }
                    break;
                }
            case op_map::check_intrp:{
                Reg intrp_ptr_ = get_sf(sf_map::intrp_ptr);
                if(intrp_ptr_.reg.data != 0){
                    do_intrp(cid,intrp_ptr_,get_reg(inst.bits_8_8_8.p1,off1));
                }
                break;
            }
            case op_map::iret:
                set_sf(sf_map::clk,get_sf(sf_map::intrp_clk_save).reg.data);
                set_sf(sf_map::mode,get_sf(sf_map::intrp_mode_save));
                set_sf(sf_map::interuptable, true);
                break;
            case op_map::sysret:
                set_sf(sf_map::clk,get_sf(sf_map::sc_ret_addr));
                set_sf(sf_map::mode,get_sf(sf_map::sc_mode_save));
                break;
            case op_map::wf_:
                set_sf(sf_map::mode,mode_map::wf);
                break;
            case op_map::push_ram:
                dep::write_ram(*this,get_reg(inst.bits_8_8_8.p2,off2),get_reg(inst.bits_8_8_8.p1,off1).raw);
                break;
            case op_map::pull_ram:
                get_reg(inst.bits_8_8_8.p2,off2) = dep::read_ram(*this,get_reg(inst.bits_8_8_8.p1,off1));
                break;
            case op_map::intrp:{
                do_intrp(inst.bits_8_8_8.p1,get_reg(inst.bits_8_8_8.p2,off2),get_reg(inst.bits_8_8_8.p3,off3));
                break;
            }
            

        }
    }
    void driver_ops(Reg& inst,uint16_t& off1,uint16_t& off2,uint16_t& off3){
        switch(inst.opcode.data){
            case op_map::pull_sf_ptr:
                get_reg(inst.bits_8_8_8.p1,off1) = get_sf(get_reg(inst.bits_8_8_8.p2,off2).reg.data);
                break;
            case op_map::push_core:
                get_core(inst.bits_8_8_8.p1).get_reg(inst.bits_8_8_8.p3,off3) = get_reg(inst.bits_8_8_8.p2,off2);
                break;
            case op_map::pull_core:
                get_reg(inst.bits_8_8_8.p3,off3) = get_core(inst.bits_8_8_8.p1).get_reg(inst.bits_8_8_8.p2,off2);
                break;
            case op_map::push_ports:
                set_port(inst.bits_8_8_8.p2,get_reg(inst.bits_8_8_8.p1,off1));
                break;
            case op_map::pull_ports:
                get_reg(inst.bits_8_8_8.p1,off1) = get_port(inst.bits_8_8_8.p2);
                break;
            case op_map::push_ports_ptr:
                set_port(get_reg(inst.bits_8_8_8.p2,off2).reg.data,get_reg(inst.bits_8_8_8.p1,off1));
                break;
            case op_map::pull_port_ptr:
                get_reg(inst.bits_8_8_8.p1,off1) = get_port(get_reg(inst.bits_8_8_8.p2,off2).reg.data);
                break;
            case op_map::loop_plus:{
                uint16_t counter = get_sf(sf_map::counter).reg.data;
                if(counter != get_sf(sf_map::counter_target).reg.data){
                    set_sf(sf_map::clk,inst.bits_16_8.p1);
                }
                set_sf(sf_map::counter,counter + 1);
                break;
            }
            case op_map::loop_minus:{
                uint16_t counter = get_sf(sf_map::counter).reg.data;
                if(counter != get_sf(sf_map::counter_target).reg.data){
                    set_sf(sf_map::clk,inst.bits_16_8.p1);
                }
                set_sf(sf_map::counter,counter - 1);
                break;
            }
            case op_map::while_:{
                uint16_t counter = get_sf(sf_map::counter).reg.data;
                if(counter != get_sf(sf_map::counter_target).reg.data){
                    set_sf(sf_map::clk,inst.bits_16_8.p1);
                }
                break;
            }
            case op_map::push_ext:
                dep::set_ext(cid,get_reg(inst.bits_8_8_8.p2,off2),inst.bits_8_8_8.p1);
                break;
            case op_map::pull_ext:
                get_reg(inst.bits_8_8_8.p2,off2) = dep::get_ext(cid,inst.bits_8_8_8.p1);
                break;

        }
    }

    bool clock(){
        uint16_t clk_ = get_sf(sf_map::clk).reg.data;
        Reg inst = get_reg(clk);
        uint16_t off1 = get_sf(sf_map::off1).reg.data;
        uint16_t off2 = get_sf(sf_map::off2).reg.data;
        uint16_t off3 = get_sf(sf_map::off3).reg.data;

        switch(get_sf(sf_map::mode).reg.data){
            case mode_map::kernal:
                kernal_ops(inst,off1,off2,off3);
            case mode_map::driver:
                driver_ops(inst,off1,off2,off3);
            case mode_map::os:
                os_ops(inst,off1,off2,off3);
            case mode_map::app:
                app_ops(inst,off1,off2,off3);
            case mode_map::user:
                user_ops(inst,off1,off2,off3);
                break;
            case mode_map::off:
                goto ret_false;
        };
        set_sf(sf_map::clk,clk_+1);
        return true;
        ret_false:
        return false;
    }

    void start_core(){
        set_sf(sf_map::mode,mode_map::kernal);
        while (true){
            if(!clock()){
                dep::stall_for(cid,STALL_TIME);
            }
        } 
    }

};

void init_cores(array<Core, CORE_COUNT>& cores,array<Memory*, CORE_COUNT>& memories,array<atomic<Reg>, PORT_SIZE>& ports){
    for (int i = 0; i < CORE_COUNT; i++) {
        memories[i] = &cores[i];
    }
    for (int i = 0; i < CORE_COUNT; i++) {
        cores[i].init(i, &ports, &memories);
    }
}


/*








*/