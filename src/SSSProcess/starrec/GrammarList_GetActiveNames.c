/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct GrammarNames {
    unsigned char count;
    struct TextNode *head;
};

int GrammarList_GetActiveNames(struct GrammarList *list, struct GrammarNames *names) __asm__("FUN_08110344");

int GrammarList_GetActiveNames(struct GrammarList *list, struct GrammarNames *names)
{
    struct Grammar *grammar;
    struct TextNode *node;
    unsigned char n = 0;

    for (grammar = list->head; grammar != 0 && n != 255; grammar = grammar->next) {
        if (bitarray_tst(grammar->flags, 0) != 0) {
            node = internStarRec_PAL_calloc(sizeof(*node), 1);
            if (node == 0)
                return 0xce10;
            node->text = internStarRec_PAL_calloc(1, StarRec_PAL_strlen(grammar->name) + 1);
            if (node->text == 0)
                return 0xce10;
            StarRec_PAL_strcpy(node->text, grammar->name);
            node->next = names->head;
            names->head = node;
            n++;
        }
    }
    names->count = n;
    return 0;
}
