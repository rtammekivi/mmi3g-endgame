/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int btio_devIsOpen(struct btio_dev *d) __asm__("FUN_08226778");
int btio_cbClose(int on, const char *addr, struct btio_dev *d) __asm__("FUN_08226914");
int btio_devResume(struct btio_dev *d) __asm__("FUN_082269ac");

int btio_devDisconnect(struct btio_dev *d, const char *addr)
{
    int ret = -1;

    if ((btio_devIsOpen(d) != 0) & (addr != 0)) {
        if (btio_cbClose(0, addr, d) == 0)
            ret = 0;
    } else
        ret = btio_devResume(d) ? -1 : 0;
    return ret;
}
