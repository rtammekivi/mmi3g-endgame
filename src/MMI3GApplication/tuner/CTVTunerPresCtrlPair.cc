/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7TVEntryC2Eiiii=0x089b2ef0 */

struct TVBase {
    int m_0;
    int init(int a) __asm__("FUN_080641d0");
};

struct TVEntry : public TVBase {
    int m_4;
    int m_8;
    int m_c;
    TVEntry(int a, int b, int c, int d);
};

TVEntry::TVEntry(int a, int b, int c, int d)
{
    init(a);
    m_4 = b;
    m_8 = c;
    m_c = d;
}
