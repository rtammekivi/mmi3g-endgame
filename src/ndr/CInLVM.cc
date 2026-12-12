/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08054f70 _ZN5TListIP10CIOSObjectED0Ev=0x080551e8 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080552e8 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08056198 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x080561f6 _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08056228 _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08056276 _ZN5TListIP10CIOSObjectE7findKeyEi=0x080562b2 _ZN5TListIP10CIOSObjectE7findObjES1_=0x080562e8 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08056322 _ZN5TListIP10CIOSObjectE5objAtEi=0x08054448 _ZN5TListIP10CIOSObjectE5keyAtEi=0x08056362 _ZN5TListIP10CIOSObjectE5countEv=0x08054438 _ZN5TListIP10CIOSObjectE5clearEv=0x08054bfc _ZN5TListIP10CIOSObjectE4findEiS1_=0x0805522c _ZN5TListIP10CIOSObjectE8removeAtEi=0x08056390 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x0805640c _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08055f78 _ZN5TListIP10CIOSObjectE4growERKi=0x08055270 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x08055214 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08055f98 _ZTV5TListIP10CIOSObjectE=0x0808ddb8 */
#include "CIOSObject.h"
#include "TList.h"

template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);
template <> int TList<CIOSObject *>::findKey(int key);
template <> CIOSObject *TList<CIOSObject *>::objOfKey(int key);
template <> void TList<CIOSObject *>::removeAt(int i);
template class TList<CIOSObject *>;
