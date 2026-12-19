/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
bool f0923be6c(char *self) __asm__("FUN_0923be6c");
bool f0923be6c(char *self)
{
    switch (*(unsigned *)(self + 64 + 48)) {
    case 1:
    case 16:
    case 17:
    case 18:
        return true;
    default:
        return false;
    }
}
int indexOf(char *self, int id) __asm__("FUN_080a19b0");
unsigned short *at(char *l, int i) __asm__("FUN_080a1868");
int f0923bf70(char *self, int id) __asm__("FUN_0923bf70");
int f0923bf70(char *self, int id)
{
    if (indexOf(self, id) == -1)
        id = *at(self + 0x1a4, 0);
    return id;
}
