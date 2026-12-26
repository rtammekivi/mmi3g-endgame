/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE5countEv=0x08045b0c _ZN5TListIP10CIOSObjectE5objAtEi=0x08045b1c _ZN5TListIP10CIOSObjectE5keyAtEi=0x08046754 _ZN5TListIP10CIOSObjectE5clearEv=0x08046154 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1El=0x080483b4 */
#include "CComponent.h"
#include "TList.h"

extern template class TList<CIOSObject *>;

typedef TList<CIOSObject *> CArgList;

class COperator : public CComponent {
public:
    COperator(int id, const char *name, const char *b, const char *c);
    virtual ~COperator();
    virtual int reconstruct(const CValue &v) __asm__("FUN_080883e8");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08088afc");
    virtual void addOperand(CIOSObject *o) __asm__("FUN_08088c38");
    virtual void addOperator(int op) __asm__("FUN_08088c20");
    virtual CValue &evaluate(int op, CArgList *args) __asm__("FUN_080883f8");

    CArgList mArgs;
    CArgList mStack;
};

void COperator::notify(CIOSObject *src, int arg)
{
    mStack.clear();
    update(CValue(1L), -1);
    for (int i = 0; i < mArgs.count(); i++) {
        CIOSObject *o = mArgs.objAt(i);
        if (o == this) {
            int op = mArgs.keyAt(i);
            switch (mode()) {
            case 1:
                update(evaluate(op, &mStack), -1);
                break;
            case 2:
                update2(evaluate(op, &mStack), -1);
                break;
            }
            mStack.clear();
        } else {
            mStack.add(o->id(), o);
        }
    }
    notifyListeners();
}
