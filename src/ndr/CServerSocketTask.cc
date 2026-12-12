/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x0805765c _ZN5TListIP10CIOSObjectED0Ev=0x0805778c _ZN5TListIP10CIOSObjectE3addEiS1_=0x08057874 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08057142 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08057eb4 _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08057ee6 _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08057f34 _ZN5TListIP10CIOSObjectE7findKeyEi=0x08057f70 _ZN5TListIP10CIOSObjectE7findObjES1_=0x08057fa6 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08057fe0 _ZN5TListIP10CIOSObjectE5objAtEi=0x08057104 _ZN5TListIP10CIOSObjectE5keyAtEi=0x08058020 _ZN5TListIP10CIOSObjectE5countEv=0x08057132 _ZN5TListIP10CIOSObjectE5clearEv=0x0805761c _ZN5TListIP10CIOSObjectE4findEiS1_=0x080577b8 _ZN5TListIP10CIOSObjectE8removeAtEi=0x08057da4 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x0805804c _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08057c90 _ZN5TListIP10CIOSObjectE4growERKi=0x080577fc _ZN5TListIP10CIOSObjectE9freeIndexEv=0x08057604 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08057cb0 _ZTV5TListIP10CIOSObjectE=0x0808e684 */
#include "CIOSObject.h"
#include "TList.h"

template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);
template <> int TList<CIOSObject *>::findKey(int key);
template <> CIOSObject *TList<CIOSObject *>::objOfKey(int key);
template <> void TList<CIOSObject *>::removeAt(int i);
template class TList<CIOSObject *>;
