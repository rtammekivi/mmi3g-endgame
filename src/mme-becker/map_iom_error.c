/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
#include "mme.h"

#define ROW_MOUNTPATH(r) ((char *)(r) + 0xffa)

struct mapped_error {
    u64 head;
    u64 fid;
    u64 fid2;
};

#define CODE(e) (*(int *)&(e)->head)

extern const char fn_mapiomerror[] __asm__("s_0821b3bc");
extern const char msg_unhandled_iom_error_d[] __asm__("s_0821b3cc");
int device_mountpath_valid(const char *path);

unsigned _mapiomerror(void *cc, unsigned *row, unsigned *err, struct mapped_error *e) __asm__("FUN_081b9c80");

unsigned _mapiomerror(void *cc, unsigned *row, unsigned *err, struct mapped_error *e)
{
    e->head = 0;
    e->fid = 0;
    e->fid2 = 0;
    switch (*err) {
    case 0x30001:
        CODE(e) = 12;
        break;
    case 0x30002:
        CODE(e) = 13;
        break;
    case 0x30003:
        CODE(e) = 18;
        break;
    case 0x30004:
        CODE(e) = 19;
        break;
    case 0x40001:
        if (device_mountpath_valid(ROW_MOUNTPATH(row)) == 0)
            CODE(e) = 8;
        else
            CODE(e) = 4;
        break;
    case 0x10004:
        CODE(e) = 10;
        break;
    case 0x40003:
    case 0x70001:
        CODE(e) = 14;
        break;
    case 0x40002:
        CODE(e) = 2;
        break;
    case 0x50001:
        CODE(e) = 11;
        break;
    case 1:
        CODE(e) = 1;
        break;
    default:
        CODE(e) = 1;
        if (VERBOSE > 0)
            LOG(5, fn_mapiomerror, 5265, 1, msg_unhandled_iom_error_d, *err);
        break;
    }
    return *err;
}
