/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08083420 _ZN5TListIP10CIOSObjectED0Ev=0x08083518 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08083600 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08083afc _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08083b5a _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08083b8c _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08083bda _ZN5TListIP10CIOSObjectE7findKeyEi=0x08083c16 _ZN5TListIP10CIOSObjectE7findObjES1_=0x08083c4c _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08083c86 _ZN5TListIP10CIOSObjectE5objAtEi=0x0808247c _ZN5TListIP10CIOSObjectE5keyAtEi=0x08083cc6 _ZN5TListIP10CIOSObjectE5countEv=0x080833d0 _ZN5TListIP10CIOSObjectE5clearEv=0x080833e0 _ZN5TListIP10CIOSObjectE4findEiS1_=0x08083544 _ZN5TListIP10CIOSObjectE8removeAtEi=0x08083cf4 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x08083d70 _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08083998 _ZN5TListIP10CIOSObjectE4growERKi=0x08083588 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x080833b8 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x080839b8 _ZTV5TListIP10CIOSObjectE=0x080968e8 */
#include "CIOSObject.h"
#include "TList.h"

template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);
template <> int TList<CIOSObject *>::findKey(int key);
template <> CIOSObject *TList<CIOSObject *>::objOfKey(int key);
template <> void TList<CIOSObject *>::removeAt(int i);
template class TList<CIOSObject *>;
