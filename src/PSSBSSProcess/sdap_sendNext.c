/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
#include "sdap.h"

struct sdap_record {
    const unsigned char *rec;
    unsigned short len;
};

struct sdap_record *sdap_nextRecord(void) __asm__("FUN_081df21c");
int sdap_search(int handle, int n, const unsigned char *req, unsigned short len) __asm__("FUN_08210858");
int sdap_cancel(int handle) __asm__("FUN_08210518");

void sdap_sendNext(unsigned idx) __asm__("FUN_081df4b4");

void sdap_sendNext(unsigned idx)
{
    struct sdap_record *r = sdap_nextRecord();

    if (r->rec == 0) {
        sdap_conns[idx].info = 1;
        sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
        sdap_conns[idx].fc4 = (char *)&sdap_conns[idx].f4d8;
        sdap_conns[idx].fc8 = (char *)&sdap_conns[idx].f518;
        sdap_cancel(sdap_conns[idx].handle);
    } else if (sdap_search(sdap_conns[idx].handle, 6, r->rec, r->len) != 0) {
        sdap_conns[idx].info = 2;
        sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
        sdap_cancel(sdap_conns[idx].handle);
    }
}
