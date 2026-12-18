/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms: _ZdaPv=0x080458b0 _ZN9E080443b4D1Ev=0x0804434c _ZN7CHBListI9E080443b4ED1Ev=0x080443b4 _ZN9E0804b488D1Ev=0x0804b41e _ZN7CHBListI9E0804b488ED1Ev=0x0804b488 _ZN9E0804b4e0D1Ev=0x0804b42c _ZN7CHBListI9E0804b4e0ED1Ev=0x0804b4e0 _ZN9E0804b538D1Ev=0x0804b410 _ZN7CHBListI9E0804b538ED1Ev=0x0804b538 */
#include "CHBList.h"

struct E080443b4 {
    char m_d[8];
    ~E080443b4();
};
template CHBList<E080443b4>::~CHBList();

struct E0804b488 {
    char m_d[8];
    ~E0804b488();
};
template CHBList<E0804b488>::~CHBList();

struct E0804b4e0 {
    char m_d[8];
    ~E0804b4e0();
};
template CHBList<E0804b4e0>::~CHBList();

struct E0804b538 {
    char m_d[8];
    ~E0804b538();
};
template CHBList<E0804b538>::~CHBList();
