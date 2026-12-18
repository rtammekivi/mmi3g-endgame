/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void del08047a00(void *p) __asm__("FUN_080458b0");
struct L08047a00 {
    int m_count;
    int m_capacity;
    void *m_data;
};
void dtor08047a00(L08047a00 *l) __asm__("FUN_08047a00");

void dtor08047a00(L08047a00 *l)
{
    if (l->m_data)
        del08047a00(l->m_data);
    l->m_data = 0;
}

void del08047d14(void *p) __asm__("FUN_080458b0");
struct L08047d14 {
    int m_count;
    int m_capacity;
    void *m_data;
};
void dtor08047d14(L08047d14 *l) __asm__("FUN_08047d14");

void dtor08047d14(L08047d14 *l)
{
    if (l->m_data)
        del08047d14(l->m_data);
    l->m_data = 0;
}

void del0804b43c(void *p) __asm__("FUN_080458b0");
struct L0804b43c {
    int m_count;
    int m_capacity;
    void *m_data;
};
void dtor0804b43c(L0804b43c *l) __asm__("FUN_0804b43c");

void dtor0804b43c(L0804b43c *l)
{
    if (l->m_data)
        del0804b43c(l->m_data);
    l->m_data = 0;
}

void del0804c104(void *p) __asm__("FUN_080458b0");
struct L0804c104 {
    int m_count;
    int m_capacity;
    void *m_data;
};
void dtor0804c104(L0804c104 *l) __asm__("FUN_0804c104");

void dtor0804c104(L0804c104 *l)
{
    if (l->m_data)
        del0804c104(l->m_data);
    l->m_data = 0;
}

void del0804c214(void *p) __asm__("FUN_080458b0");
struct L0804c214 {
    int m_count;
    int m_capacity;
    void *m_data;
};
void dtor0804c214(L0804c214 *l) __asm__("FUN_0804c214");

void dtor0804c214(L0804c214 *l)
{
    if (l->m_data)
        del0804c214(l->m_data);
    l->m_data = 0;
}
