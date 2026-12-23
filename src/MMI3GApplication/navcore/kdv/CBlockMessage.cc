/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: _ZN13CBlockMessageC1Eiiii=0x08ed6608 memset=0x0804b7cc */
#include "CBlockMessage.h"

extern "C" void *memset(void *to, int value, unsigned size);

CBlockMessage::CBlockMessage(int number, int type, int usage, int option)
{
    memset(this, 0, sizeof *this);
    m_number = number;
    m_type = type;
    m_usage = usage;
    m_option = option;
}
