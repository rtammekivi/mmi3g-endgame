/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int DsrPhase_2619(struct SrecSlot *slot) __asm__("FUN_081103f4");
int StarRecRules_FreeWord(struct SrecRuleTree *tree, int index) __asm__("FUN_08101af4");

int Srec_SetModel(struct Srec *srec, int rule, int word) __asm__("FUN_080bb054");

int Srec_SetModel(struct Srec *srec, int rule, int word)
{
    int ret = 0;
    int index;
    int offset;
    int nrules = srec->lex->lexicon->nrules;
    struct SrecGroup *groups = srec->lex->lexicon->groups;
    struct SrecRuleSize *sizes = srec->lex->lexicon->sizes;
    struct SrecRule *entry;
    int err;

    if (rule >= nrules)
        ret = -14;
    else if (groups[rule].first > word || sizes[rule].count < word)
        ret = -7;
    if (ret == 0) {
        entry = &srec->lex->lexicon->rules[rule];
        index = word - groups[rule].first;
        offset = sizes[rule].flags + index;
        if (srec->lex->lexicon->flags[offset] & 2) {
            DsrPhase_2619(&entry->slots[index]);
            err = StarRecRules_FreeWord(entry->tree, index);
            switch (err) {
            case 0:
                break;
            case 0xcc10:
                ret = -5;
                break;
            default:
                ret = -30000;
                break;
            }
            srec->lex->lexicon->flags[offset] &= ~2;
            srec->flags |= 2;
        } else {
            ret = -12;
        }
    }
    return ret;
}
