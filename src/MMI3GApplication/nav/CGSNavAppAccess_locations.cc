/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavAppAccess.h"


void CGSNavAppAccess::removeTownDetails(CNavLocation &location)
{
    CHBString district;
    CHBString town;
    for (int i = 0; i < location.size();) {
        if (location.entry(i).getCriterion() == 1) {
            town = location.entry(i).getValue();
            i++;
        } else if (location.entry(i).getCriterion() == 271) {
            district = location.entry(i).getValue();
            i++;
        } else if (location.entry(i).getCriterion() == 2 || location.entry(i).getCriterion() == 3
            || location.entry(i).getCriterion() == 5 || location.entry(i).getCriterion() == 4
            || location.entry(i).getCriterion() == 16 || location.entry(i).getCriterion() == 127
            || location.entry(i).getCriterion() == 383 || location.entry(i).getCriterion() == 6
            || location.entry(i).getCriterion() == 123) {
            i++;
        } else {
            location.removeAt(i);
        }
    }
    if (town == district)
        location.remove(271);
}

void CGSNavAppAccess::removeStreetDetails(CNavLocation &location)
{
    CHBString district;
    CHBString town;
    for (int i = 0; i < location.size();) {
        if (location.entry(i).getCriterion() == 1) {
            town = location.entry(i).getValue();
            i++;
        } else if (location.entry(i).getCriterion() == 271) {
            district = location.entry(i).getValue();
            i++;
        } else if (location.entry(i).getCriterion() == 2 || location.entry(i).getCriterion() == 3
            || location.entry(i).getCriterion() == 5 || location.entry(i).getCriterion() == 4
            || location.entry(i).getCriterion() == 16 || location.entry(i).getCriterion() == 127
            || location.entry(i).getCriterion() == 6 || location.entry(i).getCriterion() == 4096
            || location.entry(i).getCriterion() == 4097 || location.entry(i).getCriterion() == 124
            || location.entry(i).getCriterion() == 383 || location.entry(i).getCriterion() == 198
            || location.entry(i).getCriterion() == 123) {
            i++;
        } else {
            location.removeAt(i);
        }
    }
    if (town == district)
        location.remove(271);
}
