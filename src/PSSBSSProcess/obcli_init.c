/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void obcli_initTimers(void) __asm__("FUN_082263a0");
int obcli_init(void) __asm__("FUN_08225a14");

int obcli_init(void)
{
    bt_memset(&obcli_tab, 0, sizeof obcli_tab);
    obcli_initTimers();
    obcli_tab.list.prev = &obcli_tab.list;
    obcli_tab.list.next = &obcli_tab.list;
    return 1;
}
