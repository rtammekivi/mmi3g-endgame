/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#pragma interface

extern char hbEmptyString[] __asm__("d_09a31390");

class CHBStringIterator {
public:
    ~CHBStringIterator() { m_p = hbEmptyString + 17; }
    int operator!=(const CHBStringIterator &it) const { return m_p != it.m_p; }
    int operator==(const CHBStringIterator &it) const { return m_p == it.m_p; }
    CHBStringIterator operator--(int) __asm__("FUN_08305cf8");
    const char *m_p;
};

struct CHBString {
    CHBStringIterator end() const __asm__("FUN_0806a164");
    CHBStringIterator begin() const __asm__("FUN_080776f6");
};

int positionIn(int, CHBStringIterator &position, const CHBString &text) __asm__("FUN_086e3444");

int positionIn(int, CHBStringIterator &position, const CHBString &text)
{
    if (position == text.end()) {
        return -1;
    } else {
        int count = 0;
        while (position != text.begin()) {
            position--;
            count++;
        }
        return count;
    }
}
