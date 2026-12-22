/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 _ZN7CHBListI9CHBStringE7reserveEi=0x0806c5c4 */
#include "CHBSqlMultiStatement.h"

template <> void CHBList<CHBString>::reserve(int count);

class CDmsStatementBatch {
public:
    void reserve(int count) __asm__("FUN_083153b0");
    void reserveNames(int count) { m_names.reserve(count); }

private:
    CDmsMultiStatement m_statements;
    CHBList<CHBString> m_names;
};

class CDmsMultiStatementPtr {
public:
    void reserve(int count) __asm__("FUN_08315480");

private:
    CDmsStatementBatch *data() const __asm__("FUN_08315314");

    void *m_p;
};

void CDmsMultiStatementPtr::reserve(int count)
{
    data()->reserve(count);
    data()->reserveNames(count);
}
