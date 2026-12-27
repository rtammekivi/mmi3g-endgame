/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: _ZN10SWordFlagsC1Ei=0x08294444 */
struct SWordFlags {
    SWordFlags(int flags);

    short m_flags;
};

struct SManPointChoice {
    void clear() __asm__("FUN_08294454");
    void initBase() __asm__("FUN_08295c04");

    int m_0[5];
    short m_index;
    short m_second;
    short m_deciding;
    short m_26;
    int m_28;
    int m_32;
    SWordFlags m_flags;
    int m_40;
};

void SManPointChoice::clear()
{
    initBase();
    m_index = m_second = m_deciding = -1;
    m_28 = 0;
    m_32 = 0;
    m_flags = SWordFlags(0);
    m_40 = 0;
}
