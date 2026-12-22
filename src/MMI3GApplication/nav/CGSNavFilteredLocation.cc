/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGSNavCurrentLD.h"

void CGSNavFilteredLocation::removeUnsupportedEntries(CNavLocation &location)
{
    for (int i = 0; i < location.size();) {
        if (location.entry(i).getCriterion() == 271
            || location.entry(i).getCriterion() == 1
            || location.entry(i).getCriterion() == 263
            || location.entry(i).getCriterion() == 2
            || location.entry(i).getCriterion() == 3
            || location.entry(i).getCriterion() == 5
            || location.entry(i).getCriterion() == 4
            || location.entry(i).getCriterion() == 16
            || location.entry(i).getCriterion() == 127
            || location.entry(i).getCriterion() == 383
            || location.entry(i).getCriterion() == 6
            || location.entry(i).getCriterion() == 124
            || location.entry(i).getCriterion() == 4096
            || location.entry(i).getCriterion() == 4097
            || location.entry(i).getCriterion() == 123
            || location.entry(i).getCriterion() == 198
            || location.entry(i).getCriterion() == 8
            || location.entry(i).getCriterion() == 279) {
            i++;
        } else {
            location.removeAt(i);
        }
    }
}
