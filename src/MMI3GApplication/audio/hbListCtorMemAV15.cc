/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-builtin */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI9E09079598EC1Ei=0x09079598 memset=0x0804b7cc */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
extern "C" void *memset(void *, int, unsigned);
struct E09079598 {
    char m[6];
};
template <> CHBList<E09079598>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E09079598[m_capacity]))
{
    memset(&m_default, 0, 6);
}
