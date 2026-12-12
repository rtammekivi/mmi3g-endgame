/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x080495d8 _ZN5TListIP10CIOSObjectED0Ev=0x080496e8 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080497d0 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08049b2c _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08049b8a _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08049bbc _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08049c0a _ZN5TListIP10CIOSObjectE7findKeyEi=0x08049c46 _ZN5TListIP10CIOSObjectE7findObjES1_=0x08049c7c _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08049cb6 _ZN5TListIP10CIOSObjectE5objAtEi=0x080493ea _ZN5TListIP10CIOSObjectE5keyAtEi=0x08049cf6 _ZN5TListIP10CIOSObjectE5countEv=0x080493da _ZN5TListIP10CIOSObjectE5clearEv=0x08049598 _ZN5TListIP10CIOSObjectE4findEiS1_=0x08049714 _ZN5TListIP10CIOSObjectE8removeAtEi=0x08049d24 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x08049da0 _ZN5TListIP10CIOSObjectE4initERKiS4_=0x080499c4 _ZN5TListIP10CIOSObjectE4growERKi=0x08049758 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x08049580 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x080499e4 _ZTV5TListIP10CIOSObjectE=0x0808ba10 */
#include "CIOSObject.h"
#include "TList.h"

template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);
template <> int TList<CIOSObject *>::findKey(int key);
template <> CIOSObject *TList<CIOSObject *>::objOfKey(int key);
template <> void TList<CIOSObject *>::removeAt(int i);
template class TList<CIOSObject *>;
