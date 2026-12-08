/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
struct L2 {
    int m_count;
    int m_cap;
    char *m_data;
    char m_dflt[2];
};

int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");

char *f08926610(L2 *l, int i) __asm__("FUN_08926610");
char *f08926610(L2 *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return l->m_data + i * 2;
    return l->m_dflt;
}

void f089266dc(void *, L2 *l, char *out) __asm__("FUN_089266dc");
void f089266dc(void *, L2 *l, char *out)
{
    *out = 0;
    int n = l->m_count;
    int i = 0;
    while (i < n) {
        if (f08926610(l, i)[1] == 1) {
            *out = *f08926610(l, i);
            break;
        }
        i++;
    }
}
