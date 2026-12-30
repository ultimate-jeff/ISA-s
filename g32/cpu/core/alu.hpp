#pragma once

#include "../includes.h"
#include"../config.h"
#include "../dep.hpp"

namespace alu{


struct _32Result {
    Reg value;
    uint8_t flags;                     // same layout as the 16-bit flag byte
};

enum alu_map{
    add = 1,
    sub = 2,
    and_ = 3,
    nand_ = 4,
    or_ = 5,
    xor_ = 6,
    mult = 7,
    div = 8,
    shl = 9,
    shr = 10,
    imult_ = 11,
    idiv = 12,
};


enum flag_map{
    True=0,
    False=1,
    carry=2,
    overflow_=3,
    sign=4,
    zero=5,
    parity=6,
};


template<typename T>
inline
constexpr 
bool get_parity(T value){
    #if ENV == ENV_X86_64_GCC
        return (__builtin_parity(value));
    #else
        return ((std::popcount(value) & 1) != 0);
    #endif
}

template<bool is_sub=false>
uint8_t gen_flags(int16_t a,int16_t b,uint32_t r){
    int32_t sr;
    uint8_t flags = ( 1u << flag_map::True);
    flags |= ((static_cast<int16_t>(r)==0) << flag_map::zero);
    flags |= ((static_cast<int16_t>(r) < 0) << flag_map::sign);
    flags |= (get_parity(r) << flag_map::parity);
    flags |= (((r >> 16) & 1) << flag_map::carry);
    if constexpr(is_sub){
        sr = a - b;
    }else{
        sr = a + b;
    }
    flags |= (((sr < -32768) || (sr > 32767)) << flag_map::overflow_);
    return flags;
}

template<alu_map op>
Reg _16(Reg a_reg,Reg b_reg){
    /* 16 bit alu for g32 
    usage eg:
        alu::_16<alu::alu_map::add>(...);
    
    */
    uint16_t a = a_reg.reg.data;
    uint16_t b = b_reg.reg.data;
    int16_t sa = int16_t(a);
    int16_t sb = int16_t(b);
    uint32_t result;
    Reg output;
    uint8_t flags = 0;

    if constexpr(op == alu_map::add){
        result = uint32_t(a) + b;
    }else if constexpr(op == alu_map::sub){
        result = uint32_t(a) - b;
    }else if constexpr(op == alu_map::and_){
        result = a & b;
    }else if constexpr(op == alu_map::nand_){
        result = ~(a & b) & 0xffff;
    }else if constexpr(op == alu_map::or_){
        result = a | b;
    }else if constexpr(op == alu_map::xor_){
        result = a ^ b;
    }else if constexpr(op == alu_map::mult){
        result = uint32_t(a) * b;
    }else if constexpr(op == alu_map::div){
        result = (b == 0) ? 0 : a / b;
    }else if constexpr(op == alu_map::shl){
        result = uint32_t(a) << (b & 15);
    }else if constexpr(op == alu_map::shr){
        result = a >> (b & 15);
    }else if constexpr(op == alu_map::imult_){
        result = uint32_t(int32_t(sa) * sb);
    }else if constexpr(op == alu_map::idiv){
        result = ( b == 0 ) ? 0 : uint32_t(int32_t(sa) / sb);
    }else{
        logger::error("unknown alu op in alu.hpp");
    }
    // <-
    flags = gen_flags<(op == alu_map::sub)>(a, b, result);

    if constexpr(op != alu_map::add && op != alu_map::sub){
        flags &= uint8_t(~((1u << flag_map::carry) | (1u << flag_map::overflow_)));

        constexpr uint8_t CO = (1u << flag_map::carry) | (1u << flag_map::overflow_);

        if constexpr(op == alu_map::mult){
            if(result > 0xFFFF) flags |= CO;
        }else if constexpr(op == alu_map::imult_){
            const int32_t sp = int32_t(sa) * sb;
            if(sp < -32768 || sp > 32767) flags |= CO;
        }else if constexpr(op == alu_map::idiv){
            if(sa == -32768 && sb == -1) flags |= CO;
        }else if constexpr(op == alu_map::shl || op == alu_map::shr){
            if((b & 15) != 0) flags |= (1u << flag_map::carry);
            
        }
        //and,nand,or,xor,div -> carry,overflow == 0
    }
    // <-
    output.reg.flags = flags;
    output.reg.data = result;
    return output;
}


} // namespace alu