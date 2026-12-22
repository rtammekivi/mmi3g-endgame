/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CMoipManagerListC1Ev=0x08182ac0 */
#include "CHBMOSTOverIPManager.h"

CMoipManagerList::CMoipManagerList() : m_count(0), m_capacity(0), m_entries(0), m_c(0)
{
}
