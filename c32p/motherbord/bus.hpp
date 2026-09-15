
#include "includes/includes.h"

enum status_map : int8_t {
    not_avalable = -4,
    timed_out = -3,
    lock_error = -2,
    error = -1,
    none = 0,
    complete = 1,
    active = 2,
    pending = 3,
    un_initalized = 4,
    qued = 5
};
enum mode_map : uint8_t{
    None = 0,
    read = 1,
    write = 2,
    transfer = 3
};

union Lock{
    struct alignas(4){
        bool lock;
        int8_t owner;
        int8_t receiver;
        int8_t status;
    } lock;
    uint32_t raw;
};

struct Lock_status{
    Lock lock;
    int8_t status;
};

template<typename T>
struct Request{
    alignas(4) 
        boost::atomic<Lock> lock;
    T data;

    int8_t get_lock_owner(){
        return lock.load(boost::memory_order_acquire);
    }
};

