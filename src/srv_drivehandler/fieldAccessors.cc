/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */

struct S08047b08 {
    char m_d[20];
    unsigned short m_20;
};

unsigned short get08047b08(const S08047b08 *s) __asm__("FUN_08047b08");

unsigned short get08047b08(const S08047b08 *s)
{
    return s->m_20;
}

struct S0805b9f8 {
    char m_d[20];
    unsigned short m_20;
};

unsigned short get0805b9f8(const S0805b9f8 *s) __asm__("FUN_0805b9f8");

unsigned short get0805b9f8(const S0805b9f8 *s)
{
    return s->m_20;
}

struct S0805bdf0 {
    char m_d[20];
    unsigned short m_20;
};

unsigned short get0805bdf0(const S0805bdf0 *s) __asm__("FUN_0805bdf0");

unsigned short get0805bdf0(const S0805bdf0 *s)
{
    return s->m_20;
}

struct S0805f126 {
    char m_d[20];
    unsigned short m_20;
};

unsigned short get0805f126(const S0805f126 *s) __asm__("FUN_0805f126");

unsigned short get0805f126(const S0805f126 *s)
{
    return s->m_20;
}

struct S08047a8c {
    char m_d[20];
    unsigned short m_20;
};

int target08047a8c(S08047a8c *s, unsigned short v) __asm__("FUN_0804eb48");
int call08047a8c(S08047a8c *s) __asm__("FUN_08047a8c");

int call08047a8c(S08047a8c *s)
{
    return target08047a8c(s, s->m_20);
}

struct S0805b968 {
    char m_d[20];
    unsigned short m_20;
};

int target0805b968(S0805b968 *s, unsigned short v) __asm__("FUN_0804eb48");
int call0805b968(S0805b968 *s) __asm__("FUN_0805b968");

int call0805b968(S0805b968 *s)
{
    return target0805b968(s, s->m_20);
}

struct S0805bd60 {
    char m_d[20];
    unsigned short m_20;
};

int target0805bd60(S0805bd60 *s, unsigned short v) __asm__("FUN_0804eb48");
int call0805bd60(S0805bd60 *s) __asm__("FUN_0805bd60");

int call0805bd60(S0805bd60 *s)
{
    return target0805bd60(s, s->m_20);
}

struct S0805effc {
    char m_d[20];
    unsigned short m_20;
};

int target0805effc(S0805effc *s, unsigned short v) __asm__("FUN_0804eb48");
int call0805effc(S0805effc *s) __asm__("FUN_0805effc");

int call0805effc(S0805effc *s)
{
    return target0805effc(s, s->m_20);
}

char *field08060542(char *p) __asm__("FUN_08060542");

char *field08060542(char *p)
{
    return p + 269;
}

char *field0806810c(char *p) __asm__("FUN_0806810c");

char *field0806810c(char *p)
{
    return p + 168;
}

char *field08068120(char *p) __asm__("FUN_08068120");

char *field08068120(char *p)
{
    return p + 444;
}
