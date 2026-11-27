/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int SSSMonitor_Write(const char *tag, int len, int a, int b, int c, int d, const void *data) __asm__("FUN_08048284");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int hci_monitorWrite(int len, void *data, int owned) __asm__("FUN_081e24c0");

int hci_monitorWrite(int len, void *data, int owned)
{
    char tag[8];
    int r;

    memcpy(tag, "HCI ", 5);
    r = SSSMonitor_Write(tag, len, 0, 0, 0, 0, data);
    if (owned == 1)
        internStarRec_PAL_free(data);
    return r;
}
