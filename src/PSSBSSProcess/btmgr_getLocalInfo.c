/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern char btmgr_localInfo[16] __asm__("d_083c0cdc");

char *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");

char *btmgr_getLocalInfo(void)
{
    return btmgr_localInfo;
}
