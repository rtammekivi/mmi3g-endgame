/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int ampIsSet(char *list, int i) __asm__("FUN_0809b520");
void ampSet(char *list, int i) __asm__("FUN_0809b566");
void ampText(char *w, int v) __asm__("FUN_0809e120");
void ampFlag(char *w, int a, int b) __asm__("FUN_0809b69c");

int ampSetAll0837110c(char *self) __asm__("FUN_0837110c");
int ampSetAll0837110c(char *self)
{
    for (int i = 0; i < *(int *)(self + 0x1a8); i++)
        if (!ampIsSet(self + 0x184, i))
            ampSet(self + 0x184, i);
    return 1;
}

int ampSetAll08374210(char *self) __asm__("FUN_08374210");
int ampSetAll08374210(char *self)
{
    for (int i = 0; i < *(int *)(self + 0x1a8); i++)
        if (!ampIsSet(self + 0x184, i))
            ampSet(self + 0x184, i);
    return 1;
}

void ampClear(char *self, char *w) __asm__("FUN_08372164");
void ampClear(char *self, char *w)
{
    if (w) {
        ampText(w + 72, 0);
        ampText(w + 32, 0);
        ampText(w + 52, 0);
        ampText(w + 112, 0);
        ampFlag(w + 0x90, 0, 0);
        ampFlag(w + 0x84, 0, 0);
        ampFlag(w + 0x84, 0, 0);
        ampFlag(w + 0x9c, 0, 0);
    }
}

void ampBaseUpdate(char *self) __asm__("FUN_08c6d80c");
char **ampAt(char *list, int i) __asm__("FUN_0805f3e4");
void ampRefresh(char *w) __asm__("FUN_0809e5c4");

void ampUpdateLists(char *self) __asm__("FUN_08374b38");
void ampUpdateLists(char *self)
{
    int i = 0;
    ampBaseUpdate(self);
    for (i = 0; i < *(unsigned char *)(self + 0x1aa); i++)
        ampRefresh(*ampAt(self + 0x1b8, i));
    for (i = 0; i < *(unsigned char *)(self + 0x1aa); i++)
        ampRefresh(*ampAt(self + 0x1c8, i));
    for (i = 0; i < *(unsigned char *)(self + 0x1aa); i++)
        ampRefresh(*ampAt(self + 0x1d8, i));
}

int ampBaseSelect(char *self, char *list, int idx, int arg) __asm__("FUN_08c638fc");

int ampSelect(char *self, int idx, int arg) __asm__("FUN_083824c0");
int ampSelect(char *self, int idx, int arg)
{
    int r = ampBaseSelect(self, self + 0x260, idx, arg);
    if (!ampIsSet(self + 0x178, idx) && r)
        ampSet(self + 0x178, idx);
    return r;
}
