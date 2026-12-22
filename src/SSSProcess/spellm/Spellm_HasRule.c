/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_HasRule(struct Spellm *spellm, int from, int to)
{
    struct SpellmRules *rules = &spellm->rules;
    struct SpellmRule *list = rules->list;
    int i;

    for (i = 0; i < rules->num; i++) {
        if (list[i].from == from && (list[i].to == to || Spellm_HasRule(spellm, list[i].to, to) != 0))
            return 1;
    }
    return 0;
}
