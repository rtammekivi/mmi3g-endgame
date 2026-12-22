/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CTextValueC1EPKc=0x08e9d280 */
#include "CWhereAmI.h"
#include "navTrace.h"

extern const char s_criterionFailed[] __asm__("s_0941e374");
int readName(int nameId, char *name, int size) __asm__("FUN_08279acc");

void CWhereAmI::addCriterionWithNid(const int criterion, const int nameId, CSelectionCriteria &criteria)
{
    char name[224];
    do {
        if (readName(nameId, name, sizeof name) == 0) {
            if (criteria.add(criterion, CTextValue(name)) >= 0)
                break;
        } else {
            name[0] = 0;
        }
        navTrace(whereAmITrace, s_criterionFailed, criterion, nameId, name);
    } while (0);
}
