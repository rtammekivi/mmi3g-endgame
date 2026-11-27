/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"

int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");
int obex_defaultMode(void) __asm__("FUN_081e5c68");
int obex_serverRegister(void *p) __asm__("FUN_081e651c");
int obex_serverUnregister(void *p) __asm__("FUN_081e6610");
extern int obex_state __asm__("d_083d4e54");
extern struct dl obex_servers __asm__("d_083d541c");

int obex_serverSetup(struct obex *o, unsigned char mode) __asm__("FUN_081e5f08");

int obex_serverSetup(struct obex *o, unsigned char mode)
{
    int ret = 18;

    if (obex_state != 1)
        return 1;
    if (obex_serverValid(o) == 0) {
        if ((obex_defaultMode() & mode) == mode && mode != 0) {
            if ((mode & 4) == 0 || (ret = obex_serverRegister(o->f158)) == 0) {
                dl_insertTail(&obex_servers, (struct dl *)o);
                return 0;
            }
            obex_serverUnregister(o->f158);
        }
    }
    return ret;
}
