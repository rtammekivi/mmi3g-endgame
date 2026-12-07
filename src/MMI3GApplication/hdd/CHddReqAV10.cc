/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void *operator new(unsigned) __asm__("FUN_0807e738");
struct Key0853 {
    int m_a;
    int m_b;
};
struct Msg0853 {
    char m_pad[84];
};
int f06fb00() __asm__("FUN_0806fb00");
void keyctor0853(Key0853 *k, const int *mode, int v) __asm__("FUN_08533930");
void msgctor0853(Msg0853 *m, const Key0853 *k, int kind, int p, int z1, int z2) __asm__("FUN_08533ad4");
void send0853(char *target, Msg0853 *m) __asm__("FUN_08533a14");

void f085313ec(char *self, int a) __asm__("FUN_085313ec");
void f085313ec(char *self, int a)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 64;
        Key0853 err;
        err.m_a = s;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + 60))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 1, a, 0, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

void f085314dc(char *self, int a, int *b) __asm__("FUN_085314dc");
void f085314dc(char *self, int a, int *b)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        Key0853 err;
        err.m_a = 0x204;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + 12))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 2, a, *b, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

void f085315f0(char *self, int a) __asm__("FUN_085315f0");
void f085315f0(char *self, int a)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        Key0853 err;
        err.m_a = 0x204;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + 20))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 3, a, 0, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

void f08531694(char *self, int a) __asm__("FUN_08531694");
void f08531694(char *self, int a)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        Key0853 err;
        err.m_a = s;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + 24))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 4, a, 0, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

void f08531734(char *self) __asm__("FUN_08531734");
void f08531734(char *self)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        Key0853 err;
        err.m_a = s;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + 28))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 5, 0, 0, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

void f08531aa8(char *self) __asm__("FUN_08531aa8");
void f08531aa8(char *self)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        Key0853 err;
        err.m_a = s;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + 48))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 10, 0, 0, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

void f08531b44(char *self, int a) __asm__("FUN_08531b44");
void f08531b44(char *self, int a)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        Key0853 err;
        err.m_a = s;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + 52))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 13, 0, *b, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

void f08531c28(char *self, int a) __asm__("FUN_08531c28");
void f08531c28(char *self, int a)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + 124;
        Key0853 err;
        err.m_a = s;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + 56))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, 15, 0, *b, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

