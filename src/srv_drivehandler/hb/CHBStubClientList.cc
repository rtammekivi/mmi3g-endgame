/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZN13CHBStubClientC1Ev=0x080628f8 _ZN7CHBListI13CHBStubClientEC1Ei=0x080714e4 */
#include "CHBList.h"

struct CHBStubClient {
    CHBStubClient();
    ~CHBStubClient() {}
    int m_0[4];
};

template <> CHBList<CHBStubClient>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CHBStubClient[m_capacity])), m_default()
{
}
