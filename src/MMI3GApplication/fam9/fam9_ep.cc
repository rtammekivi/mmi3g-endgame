/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void send084ced08(char *, int, int, int) __asm__("FUN_08094130");
char *mk084ced08(char *, int) __asm__("FUN_084cebc0");
void post084ced08(char *, char *) __asm__("FUN_08093164");
int f084ced08(char *self, int p1, const int *p2, const int *p3) __asm__("FUN_084ced08");
int f084ced08(char *self, int p1, const int *p2, const int *p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send084ced08(self, 0x80000009, seq, p1);
    char *e = mk084ced08(self, 8);
    int *q = (int *)(e + 56);
    q[8] = p2[0];
    q[6] = p3[0];
    *(int *)(e + 52) = *(int *)(self + 16);
    post084ced08(self, e);
    return *(int *)(self + 16);
}

void send084c8a40(char *, int, int, int) __asm__("FUN_08094130");
char *mk084c8a40(char *, int) __asm__("FUN_084c8880");
void post084c8a40(char *, char *) __asm__("FUN_08093164");
int f084c8a40(char *self, int p1, const int *p2, const int *p3) __asm__("FUN_084c8a40");
int f084c8a40(char *self, int p1, const int *p2, const int *p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send084c8a40(self, 0x80000020, seq, p1);
    char *e = mk084c8a40(self, 32);
    int *q = (int *)(e + 56);
    q[2] = p2[0];
    q[8] = p3[0];
    *(int *)(e + 52) = *(int *)(self + 16);
    post084c8a40(self, e);
    return *(int *)(self + 16);
}

void send084d7d48(char *, int, int, int) __asm__("FUN_08094130");
char *mk084d7d48(char *, int) __asm__("FUN_084d79dc");
void post084d7d48(char *, char *) __asm__("FUN_08093164");
int f084d7d48(char *self, int p1, const int *p2, const int *p3) __asm__("FUN_084d7d48");
int f084d7d48(char *self, int p1, const int *p2, const int *p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send084d7d48(self, 0x8000000d, seq, p1);
    char *e = mk084d7d48(self, 12);
    int *q = (int *)(e + 56);
    q[6] = p2[0];
    q[11] = p3[0];
    *(int *)(e + 52) = *(int *)(self + 16);
    post084d7d48(self, e);
    return *(int *)(self + 16);
}

