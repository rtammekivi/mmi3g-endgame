/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN5EntryC2ERK9CHBStringRKi=0x0881f968 */
#include "CHBString.h"

class Entry {
public:
    Entry(const CHBString &s, const int &v);

private:
    CHBString m_s;
    int m_v;
};

Entry::Entry(const CHBString &s, const int &v) : m_s(s), m_v(v) {}
