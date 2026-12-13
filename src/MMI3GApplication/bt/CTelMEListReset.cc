/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CTelMEListState {
    int m_0;
    int m_4;
    int m_8;
    long long m_c;
};

void resetMEListState(CTelMEListState *p) __asm__("FUN_08988890");
void resetMEListState(CTelMEListState *p)
{
    p->m_0 = 0;
    p->m_4 = 0;
    p->m_8 = 0;
    p->m_c = 0;
}
