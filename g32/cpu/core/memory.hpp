#pragma once
#include "../includes.h"
#include "../config.h"

#include "../dep.hpp"

enum mode_map{
    off = 0,
    kernal = 1,
    driver = 2,
    os = 3,
    app = 4,
    user = 5,

    stall = 6,
    wf = 7,
};

//constexpr auto cls = CACHE_LINE_SIZE;
#if SF_MODE == 1
enum sf_map{
    mode = 0,
    interuptable = 1,
    intrp_ptr = 2,
    event = 3,
    var_0 = 4,
    var_1 = 5,
    var_2 = 6,
    var_3 = 7,
    intrp_mode_save = 8,
    intrp_clk_save = 9,

    clk = 17,
    off0 = 18,
    off1 = 19,
    off2 = 20,
    off3 = 21,
    ptr_offs = 22,
    sc_off = 23,
    sc_handler = 24,
    cs_top = 25,
    cs_bottom = 26,
    counter = 27,
    counter_target = 28,
    intrp_handler = 29,
    intrp_ret_addr = 30,
    sc_ret_addr = 31,

    // 16 hot sf_flags_per_cahce_line
    var_4 = 32,
    var_5 = 33,
    var_6 = 34,
    var_7 = 35,
    user_events = 36,
    do_jmp = 37,

    var_8 = 64,
    var_9 = 65,
    var_10 = 66,
    var_11 = 67,
    var_12 = 68,
    var_13 = 69,
    var_14 = 70,
    var_15 = 71,
    ram_offset_x = 72,
    ram_offset_y = 73,
    sc_mode_save = 74,

    // 192+ is for system stats and special hardware sf's
    ext_count = 249,
    standard_version = 250,
    isa_version = 251,
    ram_size_x = 252,
    ram_size_y = 253,
    core_count = 254,
    reg_size = 255,
    cid = 256      // sheet says 256, but a slot index is 0..255 (see note)

};
#elif SF_MODE == 0
enum sf_map{
    mode = 0,
    interuptable = 1,
    intrp_ptr = 2,
    event = 3,
    var_0 = 4,
    var_1 = 5,
    var_2 = 6,
    var_3 = 7,
    intrp_mode_save = 8,
    intrp_clk_save = 9,

    clk = 17,
    off0 = 18,
    off1 = 19,
    off2 = 20,
    off3 = 21,
    ptr_offs = 22,
    sc_off = 23,
    sc_handler = 24,
    cs_top = 25,
    cs_bottom = 26,
    counter = 27,
    counter_target = 28,
    intrp_handler = 29,
    intrp_ret_addr = 30,
    sc_ret_addr = 31,

    var_4 = 32,
    var_5 = 33,
    var_6 = 34,
    var_7 = 35,
    user_events = 36,
    do_jmp = 37,

    var_8 = 48,
    var_9 = 49,
    var_10 = 50,
    var_11 = 51,
    var_12 = 52,
    var_13 = 53,
    var_14 = 54,
    var_15 = 55,

    ram_offset_x = 64,
    ram_offset_y = 65,
    sc_mode_save = 66,

    ext_count = 120,
    standard_version = 121,
    isa_version = 122,
    ram_size_x = 123,
    ram_size_y = 124,
    core_count = 125,
    reg_size = 126,
    cid = 127 
};
#else
enum sf_map {
    mode = 0,
    interuptable = 1,
    intrp_ptr = 2,
    event = 3,
    var_0 = 4,
    var_1 = 5,
    var_2 = 6,
    var_3 = 7,
    intrp_mode_save = 8,
    intrp_clk_save = 9,

    clk = 16,
    off0 = 17,
    off1 = 18,
    off2 = 19,
    off3 = 20,
    ptr_offs = 21,
    sc_off = 22,
    sc_handler = 23,
    cs_top = 24,
    cs_bottom = 25,
    counter = 26,
    counter_target = 27,
    intrp_handler = 28,
    intrp_ret_addr = 29,
    sc_ret_addr = 30,

    var_4 = 32,
    var_5 = 33,
    var_6 = 34,
    var_7 = 35,
    user_events = 36,
    do_jmp = 37,
    ram_offset_x = 38,
    ram_offset_y = 39,
    sc_mode_save = 40,

    var_8 = 48,
    var_9 = 49,
    var_10 = 50,
    var_11 = 51,
    var_12 = 52,
    var_13 = 53,
    var_14 = 54,
    var_15 = 55,
    ext_count = 56,
    standard_version = 57,
    isa_version = 58,
    ram_size_x = 59,
    ram_size_y = 60,
    core_count = 61,
    reg_size = 62,
    cid = 63
};
#endif

enum op_map {
    //                                   params                       perm    offs
    hlt             = 0,   //                                          user    000
    lrv             = 1,   // reg value                                user    100
    lrt             = 2,   // reg value                                user    100
    push_sf         = 3,   // reg sf                                   kernal  100
    pull_sf         = 4,   // reg sf                                   os      100
    push_bank       = 5,   // reg bank                                 app     100
    pull_bank       = 6,   // reg bank                                 app     100
    push_bank_ptr   = 7,   // reg bank_ptr                             app     110
    pull_bank_ptr   = 8,   // reg bank_ptr                             app     110
    push_sf_ptr     = 9,   // reg sf_ptr                               kernal  110
    pull_sf_ptr     = 10,  // reg sf_ptr                               driver  110
    push_core       = 11,  // cid reg reg_c                            driver  011
    pull_core       = 12,  // cid reg reg_c                            driver  011
    push_cstate     = 13,  // cid reg cstate                           kernal  010
    pull_cstate     = 14,  // cid reg cstate                           kernal  010
    push_ports      = 15,  // reg port                                 driver  100
    pull_ports      = 16,  // reg port                                 driver  100
    push_ports_ptr  = 17,  // reg port_ptr                             driver  110
    pull_port_ptr   = 18,  // reg port_ptr                             driver  110
    move            = 19,  // reg_a reg_c        (on g20 it's move)    user    110
    fill_          = 20,  // reg_a reg_b reg_value (fills a..b)       user     111
    ld_ptr          = 21,  // reg_ptr reg_c                            app     110
    offs_ptr        = 22,  // reg_ptr reg_c (applies the ptr_offset)   user    110
    dump_reg        = 23,  // reg                                      user    100
    dump_sf         = 24,  // reg                                      driver  100
    add             = 25,  // reg_a reg_b reg_c                        user    111
    sub             = 26,  // reg_a reg_b reg_c                        user    111
    adi             = 27,  // reg_a value                              user    100
    sdi             = 28,  // reg_a value                              user    100
    AND             = 29,  // reg_a reg_b reg_c                        user    111
    NAND            = 30,  // reg_a reg_b reg_c                        user    111
    OR              = 31,  // reg_a reg_b reg_c                        user    111
    XOR             = 32,  // reg_a reg_b reg_c                        user    111
    shl             = 33,  // reg_a reg_amount reg_c                   user    111
    shr             = 34,  // reg_a reg_amount reg_c                   user    111
    shr_32          = 35,  // reg_a reg_amount reg_c                   user    111
    shl_32          = 36,  // reg_a reg_amount reg_c                   user    111
    roll            = 37,  // reg_a reg_amount reg_c                   user    111
    rolr            = 38,  // reg_a reg_amount reg_c                   user    111
    mult            = 39,  // reg_a reg_b reg_c                        user    111
    int_div         = 40,  // reg_a reg_b reg_c                        user    111
    popcount        = 41,  // reg_a reg_c                              user    110
    cmp             = 42,  // reg_a flags mask                         user    100
    jmpr            = 43,  // addr (relative, int8)                    user    100
    jmp             = 44,  // addr (checks sf::do_jmp)                 user    100
    jmpu            = 45,  // addr (unconditional, ignores do_jmp)     user    000
    call            = 46,  // addr                                     user    000
    ret             = 47,  //                                          user    000
    ccall           = 48,  // addr                                     user    000
    syscall         = 49,  // syscall (uses syscall offset, perm -> kernal)user    000
    syscall_2       = 50,  // (jmps to sf::cs_handler)                 user    000
    check_intrp     = 51,  // (jmps to sf::intrp_handler if intrp_ptr != 0)os      000
    iret            = 52,  // (returns from sf::intrp_ret_addr)        os      000
    sysret          = 53,  // (returns from sf::sf_ret_addr)           os      000
    // 54 free (empty on the sheet)
    min_            = 55,  // reg_a reg_b reg_c                        user    111
    max_            = 56,  // reg_a reg_b reg_c                        user    111
    abs_            = 57,  // reg_a reg_b reg_c                        user    111
    stall_          = 58,  // reg_amount                               user    100
    nop             = 59,  //                                          user    000
    loop_plus       = 60,  // addr (jmps until counter == counter_target)driver  000
    loop_minus      = 61,  // addr                                     driver  000
    while_          = 62,  // addr                                     driver  000
    rand_           = 63,  // reg_seed reg_c                           user    110
    wf_             = 64,  // (waits for an interrupt or event)        os      000
    push_ext        = 65,  // reg_ext reg_value                        driver  110
    pull_ext        = 66,  // reg_ext reg_value                        driver  110
    push_ram        = 67,  // ram_ptr value_ptr                        os      110
    pull_ram        = 68,  // ram_ptr value_ptr                        os      110
    push_event      = 69,  // reg (pushes to sf::user_events)          app     100
    req_bank        = 70,  // bank_ptr status                          app     110
    flsh_bank       = 71,  // bank_ptr status                          app     110
    jmpru           = 72,  // addr status                              user    110
    intrp           = 73,  // cid intrp_value status                   os      011
    imult           = 74,
    int_idiv        = 75,
    
    // 76..255 free
};




struct Memory{
    uint8_t cid;
    array<Reg,REG_SIZE> regs;
    array<atomic<Reg>,SF_SIZE> sf;
    array<Reg,BANK_SIZE> bank;
    array<atomic<Reg>,PORT_SIZE>* ports = nullptr;
    array<Memory*,CORE_COUNT>* cores = nullptr;

    // sf ops
    inline
    Reg get_sf(uint8_t addr){
        return sf[addr].load(READ_MEMORY_ORDER);
    }
    inline 
    void set_sf(uint8_t addr,const uint32_t value){
        sf[addr].store(value,WRITE_MEMORY_ORDER);
    }
    inline 
    bool set_sf_(uint8_t addr,uint32_t& value){
        Reg expected = get_sf(addr);
        return sf[addr].compare_exchange_strong(expected,value,WRITE_MEMORY_ORDER,std::memory_order_relaxed);
    }

    inline 
    Reg& get_reg(uint16_t addr){
        return regs[addr];
    }
    inline
    Reg& get_reg(uint8_t addr,uint8_t offs){
        return get_reg(addr | get_sf(sf_map::off0+offs));
    }
    inline
    Reg& get_bank(uint8_t addr){
        return bank[addr];
    }
    inline
    uint16_t apply_offs(uint16_t value,uint16_t offs){
        return value + offs;
    }
    inline 
    Reg to_imm(uint16_t imm){
        Reg value;
        value.reg.data = imm;
        return value;
    }

    inline
    Reg get_port(uint8_t addr){
        auto value = (*ports)[addr].load(READ_MEMORY_ORDER);
        dep::read_port_hook(cid,addr,value);
        return value;
    }
    inline 
    void set_port(uint8_t addr,const uint32_t value){
        (*ports)[addr].store(value,WRITE_MEMORY_ORDER);
        dep::write_port_hook(cid,addr,value);
    }
    inline 
    bool set_port_(uint8_t addr,uint32_t& value){
        Reg expected = get_sf(addr);
        return (*ports)[addr].compare_exchange_strong(expected,value,WRITE_MEMORY_ORDER,std::memory_order_relaxed);
        dep::write_port_hook(cid,addr,value);
    }

    inline 
    Memory& get_core(uint8_t cid_){
        cid_ %= CORE_COUNT;
        return *cores->at(cid_);
    }

    inline
    status_map append(Reg value,uint8_t sf_addr){
        auto new_top = get_sf(sf_addr);
        if(new_top.reg.data + 1 >= REG_SIZE) return status_map::overflow;
        new_top.reg.data++;
        set_sf(sf_addr,new_top);
        get_reg(new_top) = value;
        return status_map::complete;
    }
    inline
    status_map pop(Reg& value,uint8_t sf_addr){
        auto new_top = get_sf(sf_addr);
        if((int)new_top.reg.data - 1 < 0) return status_map::underflow;
        value = get_reg(new_top);
        new_top.reg.data--;
        set_sf(sf_addr,new_top);
        return status_map::complete;
    }

    void init(uint8_t cid_,array<atomic<Reg>,PORT_SIZE>* ports_ptr,array<Memory*,CORE_COUNT>* cores_ptr){
        this->cid = cid_;
        this->cores = cores_ptr;
        this->ports = ports_ptr;

        set_sf(sf_map::mode,mode_map::kernal);
    }


    bool clock();

    void start_core();

};
