/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int obsrv_tabInit(void) __asm__("FUN_082256d4");

extern struct {
    int init;
    unsigned char f4[0x70];
} obsrv_tab __asm__("d_083d373c");

int obsrv_tabInit(void)
{
    obex_lock();
    bt_memset(&obsrv_tab, 0, sizeof obsrv_tab);
    obsrv_tab.init = 1;
    obex_unlock();
    return 1;
}
