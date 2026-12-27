#include "nv_dev_fwd.h"

extern const long long nv_time_invalid __asm__("d_082a6a18");

struct fo_time {
    unsigned long lo;
    int hi;
};

struct fo_req {
    virtual void v0();
    virtual int done();
    fo_time start;
    fo_time cur;
    long long end;
    long long x28;
    int flags;
};

struct fo_buf;

fo_req *fo_buf_req(fo_buf *b) __asm__("FUN_08106c60");

static inline bool NV_FAILED(int r) { return r < 0; }
