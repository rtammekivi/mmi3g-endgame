/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
struct W0933335c {
    int eq(const W0933335c &w) const __asm__("FUN_0934991c");
    char m_[12];
};
struct L0933335c {
    int m_count;
    int m_capacity;
    W0933335c *m_data;
    int lastIndexOf(const W0933335c &w) const __asm__("FUN_0933335c");
};

int L0933335c::lastIndexOf(const W0933335c &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}

void g08e66364(int *out, int a) __asm__("FUN_08e6587c");
int f08e66364(int a) __asm__("FUN_08e66364");
int f08e66364(int a)
{
    int t = 0;
    g08e66364(&t, a);
    return t;
}
