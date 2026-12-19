/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int mutexLock(char *) __asm__("FUN_0804c770");
int mutexUnlock(char *) __asm__("FUN_0804bd28");
void notifyChanged(char *, int) __asm__("FUN_08d3a3e4");

int lockedGet08d3a4c8(char *, int) __asm__("FUN_09285c8c");
void locked08d3a4c8(char *self, int a) __asm__("FUN_08d3a4c8");
void locked08d3a4c8(char *self, int a)
{
    char *b = self + 0xc88;
    mutexLock(b + 0x8cbc);
    int r = lockedGet08d3a4c8(b + 0x48b0, a);
    mutexUnlock(b + 0x8cbc);
    if (r)
        notifyChanged(self, 0);
}

int lockedGet08d3a620(char *, int, int) __asm__("FUN_092868d0");
void locked08d3a620(char *self, int a, int c) __asm__("FUN_08d3a620");
void locked08d3a620(char *self, int a, int c)
{
    char *b = self + 0xc88;
    mutexLock(b + 0x8cbc);
    int r = lockedGet08d3a620(b + 0x8650, c, a);
    mutexUnlock(b + 0x8cbc);
    if (r)
        notifyChanged(self, 0);
}

int lockedGet08d3a784(char *, int, int) __asm__("FUN_09286988");
void locked08d3a784(char *self, int a, int c) __asm__("FUN_08d3a784");
void locked08d3a784(char *self, int a, int c)
{
    char *b = self + 0xc88;
    mutexLock(b + 0x8cbc);
    int r = lockedGet08d3a784(b + 0x8650, c, a);
    mutexUnlock(b + 0x8cbc);
    if (r)
        notifyChanged(self, 0);
}

void lockedSet08d3ac74(char *, int) __asm__("FUN_0928fb50");
void locked08d3ac74(char *self, int a) __asm__("FUN_08d3ac74");
void locked08d3ac74(char *self, int a)
{
    char *b = self + 0xc88;
    mutexLock(b + 0x8cbc);
    lockedSet08d3ac74(b + 0x8650, a);
    mutexUnlock(b + 0x8cbc);
    notifyChanged(self, 0);
}

void lockedSet08d3acd8(char *, int, int, int) __asm__("FUN_0928fba0");
void locked08d3acd8(char *self, int a, int c, int d) __asm__("FUN_08d3acd8");
void locked08d3acd8(char *self, int a, int c, int d)
{
    char *b = self + 0xc88;
    mutexLock(b + 0x8cbc);
    lockedSet08d3acd8(b + 0x8650, a, c, d);
    mutexUnlock(b + 0x8cbc);
    notifyChanged(self, 0);
}

int lockedGet08d3add0(char *, int, int, char *) __asm__("FUN_0928fd08");
void locked08d3add0(char *self, int a, int c) __asm__("FUN_08d3add0");
void locked08d3add0(char *self, int a, int c)
{
    char *b = self + 0xc88;
    char *x = self + 0x9e64;
    mutexLock(b + 0x8cbc);
    int r = lockedGet08d3add0(b + 0x8650, a, c, x);
    mutexUnlock(b + 0x8cbc);
    if (r) {
        *(int *)(self + 0x9e88) = 1;
        notifyChanged(self, 0);
    }
}

void lockedSet08d3fbf4(char *, int) __asm__("FUN_0928679c");
void locked08d3fbf4(char *self, int a) __asm__("FUN_08d3fbf4");
void locked08d3fbf4(char *self, int a)
{
    char *p = *(char **)(self + 0x2a0);
    char *b = p + 0xc88;
    mutexLock(b + 0x8cbc);
    lockedSet08d3fbf4(b + 0x8650, a);
    mutexUnlock(b + 0x8cbc);
    char *o = *(char **)(p + 0x134);
    (*(void (**)(char *, int))(*(char **)o + 0xf8))(o, a);
}

void hbAssert(int, const char *) __asm__("FUN_08084cfc");

extern const char lockedFile08d340d0[] __asm__("s_09833bcc");
void lockedSet08d340d0(char *, int, int, int) __asm__("FUN_0928ea04");
void locked08d340d0(char *self, int a, int c) __asm__("FUN_08d340d0");
void locked08d340d0(char *self, int a, int c)
{
    int q = *(int *)(self + 0x9b54);
    if (!q) {
        hbAssert(0x389, lockedFile08d340d0);
        return;
    }
    int x = *(int *)(*(char **)(0x1a8 + q) + 32);
    char *b = self + 0xc88;
    mutexLock(b + 0x8cbc);
    lockedSet08d340d0(b + 0x8650, a, c, x);
    mutexUnlock(b + 0x8cbc);
}

struct LockedField { int v; };
struct LockedOwner { char pad[120]; LockedField m; };
extern const char lockedFile08d3f270[] __asm__("s_098349e0");
int lockedGet08d3f270(char *, int, int) __asm__("FUN_09286a5c");
void locked08d3f270(LockedOwner *self, int a, const int *pv) __asm__("FUN_08d3f270");
void locked08d3f270(LockedOwner *self, int a, const int *pv)
{
    LockedField *m = &self->m;
    if (!m->v)
        hbAssert(0x61e, lockedFile08d3f270);
    char *p = *(char **)((char *)self + 0x2a0);
    int v = *pv;
    if (*(int *)(p + 0x9b54)) {
        char *b = p + 0xc88;
        mutexLock(b + 0x8cbc);
        int r = lockedGet08d3f270(b + 0x8650, a, v);
        mutexUnlock(b + 0x8cbc);
        if (r)
            notifyChanged(p, 0);
    }
}
