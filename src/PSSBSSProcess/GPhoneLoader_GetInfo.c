/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void GPhoneLoader_CopyInfo(void *src, void *info) __asm__("FUN_08167e74");
int GPhoneLoader_GetInfo(void *l, void *info) __asm__("FUN_08162854");

int GPhoneLoader_GetInfo(void *l, void *info)
{
    GPhoneLoader_CopyInfo((char *)l + 0x188, info);
    return 0;
}
