/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_08136278[];
extern char s_08136280[];
extern char s_08136288[];
int FUN_08047cb4();
int FUN_08048248();

int Prompt_723(int a0) __asm__("FUN_080654d0");

int Prompt_723(int a0)
{
    int t1, t2;
    if ((a0 == 0)) {
        t2 = 0;
        goto L3;
    }
    t1 = FUN_08048248(a0, (int)s_08136278, 7);
    if (!(t1 == 0)) {
        t2 = 0;
        goto L3;
    }
    t2 = (a0 + 7);
L3:
    return t2;
}

int Prompt_724(int a0) __asm__("FUN_08065504");

int Prompt_724(int a0)
{
    int t1, t2, t4;
    if ((a0 == 0)) {
        t4 = 0;
        goto L4;
    }
    t1 = FUN_08048248(a0, (int)s_08136280, 6);
    if ((t1 == 0))
        goto L3;
    t2 = FUN_08048248(a0, (int)s_08136288, 6);
    if (!(t2 == 0)) {
        t4 = 0;
        goto L4;
    }
L3:
    t4 = (a0 + 6);
L4:
    return t4;
}

int Prompt_725(int a0) __asm__("FUN_0806554c");

int Prompt_725(int a0)
{
    int t1, t4;
    if ((a0 == 0)) {
        t4 = 0;
        goto L6;
    }
    t1 = FUN_08047cb4();
    if (!(F((t1 + a0), -4, char) == 46)) {
        t4 = 0;
        goto L6;
    }
    if (!(F((t1 + a0), -3, char) == 118)) {
        t4 = 0;
        goto L6;
    }
    if (!(F((t1 + a0), -2, char) == 101))
        goto L5;
    if ((F((t1 + a0), -1, char) == 112)) {
        t4 = 1;
        goto L6;
    }
L5:
    t4 = 0;
L6:
    return t4;
}

int Prompt_726(int a0) __asm__("FUN_080655a0");

int Prompt_726(int a0)
{
    int t1, t4;
    if ((a0 == 0)) {
        t4 = 0;
        goto L6;
    }
    t1 = FUN_08047cb4();
    if (!(F((t1 + a0), -4, char) == 46)) {
        t4 = 0;
        goto L6;
    }
    if (!(F((t1 + a0), -3, char) == 116)) {
        t4 = 0;
        goto L6;
    }
    if (!(F((t1 + a0), -2, char) == 101))
        goto L5;
    if ((F((t1 + a0), -1, char) == 112)) {
        t4 = 1;
        goto L6;
    }
L5:
    t4 = 0;
L6:
    return t4;
}
