/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms: _ZNK7CHBListI9F08047c5cE7indexOfERKS0_=0x08047c5c _ZNK7CHBListIiE7indexOfERKi=0x0804c2c8 */
#include "CHBList.h"

struct F08047c5c {
    short m_id;
    char m_d[62];
    bool operator==(const F08047c5c &o) const
    {
        short a = m_id;
        return o.m_id == a;
    }
};
template int CHBList<F08047c5c>::indexOf(const F08047c5c &value) const;

template int CHBList<int>::indexOf(const int &value) const;
