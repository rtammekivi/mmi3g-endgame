/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"

int obex_defaultMode(void) __asm__("FUN_081e5c68");
int obex_clientRegister(void *p) __asm__("FUN_081e6400");
int obex_clientUnregister(void *p) __asm__("FUN_081e64d0");
extern int obex_state __asm__("d_083d4e54");
extern struct dl obex_clients __asm__("d_083d5414");

int obex_setup(struct obex *o, unsigned char mode) __asm__("FUN_081e5fb8");

int obex_setup(struct obex *o, unsigned char mode)
{
    int ret = 18;

    if (obex_state != 1)
        return 1;
    if (obex_valid(o) == 0) {
        if ((obex_defaultMode() & mode) == mode && mode != 0) {
            if ((mode & 4) == 0 || (ret = obex_clientRegister(o->f158)) == 0) {
                dl_insertTail(&obex_clients, (struct dl *)o);
                return 0;
            }
            obex_clientUnregister(o->f158);
        }
    }
    return ret;
}
