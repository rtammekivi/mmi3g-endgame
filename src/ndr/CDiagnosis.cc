/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08067a2c _ZN5TListIP10CIOSObjectED0Ev=0x08067b94 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080684f0 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08068580 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x080685de _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08068610 _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x0806865e _ZN5TListIP10CIOSObjectE7findKeyEi=0x0806869a _ZN5TListIP10CIOSObjectE7findObjES1_=0x080686d0 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x0806870a _ZN5TListIP10CIOSObjectE5objAtEi=0x0806874a _ZN5TListIP10CIOSObjectE5keyAtEi=0x08068778 _ZN5TListIP10CIOSObjectE5countEv=0x080687a4 _ZN5TListIP10CIOSObjectE5clearEv=0x080679ec _ZN5TListIP10CIOSObjectE4findEiS1_=0x080687b4 _ZN5TListIP10CIOSObjectE8removeAtEi=0x080687f8 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x08068874 _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08067c38 _ZN5TListIP10CIOSObjectE4growERKi=0x08067bc0 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x080684d8 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08067c58 _ZTV5TListIP10CIOSObjectE=0x08091664 */
#include "CIOSObject.h"
#include "TList.h"

template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);
template <> int TList<CIOSObject *>::findKey(int key);
template <> CIOSObject *TList<CIOSObject *>::objOfKey(int key);
template <> void TList<CIOSObject *>::removeAt(int i);
template class TList<CIOSObject *>;
