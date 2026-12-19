/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void send080886f8(char *, int, int, int) __asm__("FUN_08094130");
char *mk080886f8(char *, int) __asm__("FUN_08088658");
void post080886f8(char *, char *) __asm__("FUN_08093164");
int f080886f8(char *self, int p1, int p2, int p3) __asm__("FUN_080886f8");
int f080886f8(char *self, int p1, int p2, int p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send080886f8(self, 0x80000002, seq, p1);
    char *e = mk080886f8(self, 2);
    int *q = (int *)(e + 56);
    q[1] = p2;
    q[2] = p3;
    *(int *)(e + 52) = *(int *)(self + 16);
    post080886f8(self, e);
    return *(int *)(self + 16);
}

void send080d1bc4(char *, int, int, int) __asm__("FUN_08094130");
char *mk080d1bc4(char *, int) __asm__("FUN_080d19f0");
void post080d1bc4(char *, char *) __asm__("FUN_08093164");
int f080d1bc4(char *self, int p1, const int *p2, int p3) __asm__("FUN_080d1bc4");
int f080d1bc4(char *self, int p1, const int *p2, int p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send080d1bc4(self, 0x80000002, seq, p1);
    char *e = mk080d1bc4(self, 5);
    int *q = (int *)(e + 56);
    q[4] = p2[0];
    q[9] = p3;
    *(int *)(e + 52) = *(int *)(self + 16);
    post080d1bc4(self, e);
    return *(int *)(self + 16);
}

void send085f5880(char *, int, int, int) __asm__("FUN_08094130");
char *mk085f5880(char *, int) __asm__("FUN_085f54d0");
void post085f5880(char *, char *) __asm__("FUN_08093164");
int f085f5880(char *self, int p1, const int *p2, int p3) __asm__("FUN_085f5880");
int f085f5880(char *self, int p1, const int *p2, int p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send085f5880(self, 0x80000005, seq, p1);
    char *e = mk085f5880(self, 14);
    int *q = (int *)(e + 56);
    q[10] = p2[0];
    q[9] = p3;
    *(int *)(e + 52) = *(int *)(self + 16);
    post085f5880(self, e);
    return *(int *)(self + 16);
}

void send085f592c(char *, int, int, int) __asm__("FUN_08094130");
char *mk085f592c(char *, int) __asm__("FUN_085f54d0");
void post085f592c(char *, char *) __asm__("FUN_08093164");
int f085f592c(char *self, int p1, const int *p2, int p3) __asm__("FUN_085f592c");
int f085f592c(char *self, int p1, const int *p2, int p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send085f592c(self, 0x80000006, seq, p1);
    char *e = mk085f592c(self, 15);
    int *q = (int *)(e + 56);
    q[10] = p2[0];
    q[9] = p3;
    *(int *)(e + 52) = *(int *)(self + 16);
    post085f592c(self, e);
    return *(int *)(self + 16);
}

void send085f59d8(char *, int, int, int) __asm__("FUN_08094130");
char *mk085f59d8(char *, int) __asm__("FUN_085f54d0");
void post085f59d8(char *, char *) __asm__("FUN_08093164");
int f085f59d8(char *self, int p1, const int *p2, int p3) __asm__("FUN_085f59d8");
int f085f59d8(char *self, int p1, const int *p2, int p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send085f59d8(self, 0x80000007, seq, p1);
    char *e = mk085f59d8(self, 16);
    int *q = (int *)(e + 56);
    q[10] = p2[0];
    q[9] = p3;
    *(int *)(e + 52) = *(int *)(self + 16);
    post085f59d8(self, e);
    return *(int *)(self + 16);
}

void send085f5a84(char *, int, int, int) __asm__("FUN_08094130");
char *mk085f5a84(char *, int) __asm__("FUN_085f54d0");
void post085f5a84(char *, char *) __asm__("FUN_08093164");
int f085f5a84(char *self, int p1, const int *p2, int p3) __asm__("FUN_085f5a84");
int f085f5a84(char *self, int p1, const int *p2, int p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send085f5a84(self, 0x80000008, seq, p1);
    char *e = mk085f5a84(self, 17);
    int *q = (int *)(e + 56);
    q[10] = p2[0];
    q[9] = p3;
    *(int *)(e + 52) = *(int *)(self + 16);
    post085f5a84(self, e);
    return *(int *)(self + 16);
}

void send08dd2900(char *, int, int, int) __asm__("FUN_08094130");
char *mk08dd2900(char *, int) __asm__("FUN_08dd2874");
void post08dd2900(char *, char *) __asm__("FUN_08093164");
int f08dd2900(char *self, int p1, const int *p2, const int *p3) __asm__("FUN_08dd2900");
int f08dd2900(char *self, int p1, const int *p2, const int *p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send08dd2900(self, 0x80000000, seq, p1);
    char *e = mk08dd2900(self, 3);
    int *q = (int *)(e + 56);
    q[2] = p2[0];
    q[3] = p3[0];
    *(int *)(e + 52) = *(int *)(self + 16);
    post08dd2900(self, e);
    return *(int *)(self + 16);
}

void send08dd2a2c(char *, int, int, int) __asm__("FUN_08094130");
char *mk08dd2a2c(char *, int) __asm__("FUN_08dd2874");
void post08dd2a2c(char *, char *) __asm__("FUN_08093164");
int f08dd2a2c(char *self, int p1, int p2, int p3) __asm__("FUN_08dd2a2c");
int f08dd2a2c(char *self, int p1, int p2, int p3)
{
    int seq = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = seq;
    send08dd2a2c(self, 0x80000002, seq, p1);
    char *e = mk08dd2a2c(self, 6);
    int *q = (int *)(e + 56);
    q[13] = p2;
    q[14] = p3;
    *(int *)(e + 52) = *(int *)(self + 16);
    post08dd2a2c(self, e);
    return *(int *)(self + 16);
}

