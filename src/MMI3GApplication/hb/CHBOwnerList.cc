/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBOwnerListD0Ev=0x0808d848 _ZN12CHBOwnerListD1Ev=0x0808d8c4 _ZN12CHBOwnerListD2Ev=0x0808d938 _ZTV12CHBOwnerList=0x093d7400 _ZN12CHBOwnedListD1Ev=0x0805f374 _ZdlPv=0x0807e414 */
#include "CHBOwnerList.h"

CHBOwnerList::~CHBOwnerList()
{
    for (int i = m_objects.count() - 1; i >= 0; i--) {
        CHBOwned *object = m_objects.at(i);
        m_objects.remove(static_cast<CHBOwned *>(object));
        delete object;
    }
}
