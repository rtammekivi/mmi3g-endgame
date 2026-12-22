/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

static inline void ruleReset(struct StarRecNet *net, struct StarRecRule *rule, int i)
{
    StarRecTree_Free(&rule->tree);
    STARREC_FREE(rule->order);
    if (rule->scores != 0)
        StarRec_PAL_memset(rule->scores, 0, net->ranges[i].count * 4);
}

void StarRecNet_ResetRules(struct StarRecNet *net, int shared)
{
    int n = net->nlocal + net->nglobal + net->nshared;
    struct StarRecRule *rules;
    int i;

    if (n <= 0)
        return;
    rules = net->rules;
    if (shared == 0) {
        for (i = 0; i < net->nlocal; i++) {
            ruleReset(net, &rules[i], i);
            StarRecRules_ReleaseSlots(rules, i);
        }
    }
    if (shared == 1) {
        for (i = net->nlocal; i < n; i++)
            ruleReset(net, &rules[i], i);
    }
}
