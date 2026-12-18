/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */

long long target080693b4(void *a, void *b) __asm__("FUN_0807125c");
void *call080693b4(void *a, void *b) __asm__("FUN_080693b4");

void *call080693b4(void *a, void *b)
{
    target080693b4(a, b);
    return b;
}

long long target080693d4(void *a, void *b) __asm__("FUN_08071290");
void *call080693d4(void *a, void *b) __asm__("FUN_080693d4");

void *call080693d4(void *a, void *b)
{
    target080693d4(a, b);
    return b;
}

long long target0806ebac(void *a, void *b) __asm__("FUN_0807125c");
void *call0806ebac(void *a, void *b) __asm__("FUN_0806ebac");

void *call0806ebac(void *a, void *b)
{
    target0806ebac(a, b);
    return b;
}

long long target0806ebcc(void *a, void *b) __asm__("FUN_08071290");
void *call0806ebcc(void *a, void *b) __asm__("FUN_0806ebcc");

void *call0806ebcc(void *a, void *b)
{
    target0806ebcc(a, b);
    return b;
}

long long target0806ede0(void *a, void *b) __asm__("FUN_08049b80");
void *call0806ede0(void *a, void *b) __asm__("FUN_0806ede0");

void *call0806ede0(void *a, void *b)
{
    target0806ede0(a, b);
    return b;
}

long long target0806ee00(void *a, void *b) __asm__("FUN_08049bb4");
void *call0806ee00(void *a, void *b) __asm__("FUN_0806ee00");

void *call0806ee00(void *a, void *b)
{
    target0806ee00(a, b);
    return b;
}

long long first08063898(void *a, void *b) __asm__("FUN_0807125c");
long long second08063898(void *b, void *a) __asm__("FUN_080636cc");
void *call08063898(char *a, void *b) __asm__("FUN_08063898");

void *call08063898(char *a, void *b)
{
    first08063898(a, b);
    second08063898(b, a + 56);
    return b;
}

long long first080638cc(void *a, void *b) __asm__("FUN_08071290");
long long second080638cc(void *b, void *a) __asm__("FUN_08063730");
void *call080638cc(char *a, void *b) __asm__("FUN_080638cc");

void *call080638cc(char *a, void *b)
{
    first080638cc(a, b);
    second080638cc(b, a + 56);
    return b;
}

long long first08063c8c(void *a, void *b) __asm__("FUN_08049b80");
long long second08063c8c(void *b, void *a) __asm__("FUN_08063ab0");
void *call08063c8c(char *a, void *b) __asm__("FUN_08063c8c");

void *call08063c8c(char *a, void *b)
{
    first08063c8c(a, b);
    second08063c8c(b, a + 56);
    return b;
}

long long first08063cc0(void *a, void *b) __asm__("FUN_08049bb4");
long long second08063cc0(void *b, void *a) __asm__("FUN_08063b30");
void *call08063cc0(char *a, void *b) __asm__("FUN_08063cc0");

void *call08063cc0(char *a, void *b)
{
    first08063cc0(a, b);
    second08063cc0(b, a + 56);
    return b;
}

long long first08069718(void *a, void *b) __asm__("FUN_08049bb4");
long long second08069718(void *b, void *a) __asm__("FUN_080695b8");
void *call08069718(char *a, void *b) __asm__("FUN_08069718");

void *call08069718(char *a, void *b)
{
    first08069718(a, b);
    second08069718(b, a + 56);
    return b;
}
