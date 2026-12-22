#ifndef SCOUTTREE_H
#define SCOUTTREE_H

#include "scoutTraffic.h"

enum {
    SCOUT_LABEL_OPEN = 0,
    SCOUT_LABEL_TRAFFIC = 1,
    SCOUT_LABEL_DETACHED = 2,
    SCOUT_ERROR_TREE = 10,
    SCOUT_ERROR_DETACH = 30,
    SCOUT_ERROR_REPLACE = 31
};

void scoutUnlinkBranch(ScoutLabel *parent, const ScoutLabel *branch) __asm__("FUN_082494b4");
int scoutHasLiveBranch(const ScoutLabel *label) __asm__("FUN_082494e2");
ScoutLabel *scoutDetachBranch(ScoutLabel *parent, ScoutLabel *branch) __asm__("FUN_08249514");
ScoutLabel *scoutReplaceBranch(ScoutLabel *label, ScoutLabel *traffic) __asm__("FUN_082495b4");
void scoutFreeBranches(ScoutLabel *label) __asm__("FUN_082496a0");

#endif
