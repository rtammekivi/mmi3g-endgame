/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSWIllegalFscListC1Ev=0x0869bb10 */
/* asmtree-syms: */
#include "CSWFscList.h"

CSWIllegalFscList::CSWIllegalFscList() : m_count(0), m_capacity(0), m_data(0), m_default()
{
}
