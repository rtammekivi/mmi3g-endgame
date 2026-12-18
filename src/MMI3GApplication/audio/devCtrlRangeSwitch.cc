/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct DevCtrl {
    void volumeRange(const short &min, const short &max) __asm__("FUN_08367938");
    void bassRange(const short &min, const short &max) __asm__("FUN_083679bc");
    void trebleRange(const short &min, const short &max) __asm__("FUN_08367a40");
    void faderRange(const short &min, const short &max) __asm__("FUN_08367ac4");
    void balanceRange(const short &max, const short &min) __asm__("FUN_08367b48");
    void subwooferRange(const short &min, const short &max) __asm__("FUN_08367bcc");
    void surroundLevelRange(const short &min, const short &max) __asm__("FUN_08367c50");
    void volumeLevelRange(const short &min, const short &max) __asm__("FUN_08367cd4");
    void inputGainRange(const short &min, const short &max) __asm__("FUN_08367d58");
};
struct DevCtrlOwner {
    char pad[32];
    DevCtrl *m_32;
};
void devCtrlRange(DevCtrlOwner *o, const int *kind, const short &a, const short &b) __asm__("FUN_0836588c");
void devCtrlRange(DevCtrlOwner *o, const int *kind, const short &a, const short &b)
{
    switch (*kind) {
    case 0:
        o->m_32->volumeRange(a, b);
        break;
    case 5:
        o->m_32->bassRange(a, b);
        break;
    case 6:
        o->m_32->trebleRange(a, b);
        break;
    case 4:
        o->m_32->faderRange(a, b);
        break;
    case 3:
        o->m_32->balanceRange(a, b);
        break;
    case 7:
        o->m_32->subwooferRange(a, b);
        break;
    case 8:
        o->m_32->surroundLevelRange(a, b);
        break;
    case 9:
        o->m_32->volumeLevelRange(a, b);
        break;
    case 13:
        o->m_32->inputGainRange(a, b);
        break;
    }
}
