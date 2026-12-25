/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResNode *GdmRes_FindNode(struct GdmResValue *list, int no, struct GdmResValue *path)
{
    struct GdmResNode *node;
    const unichar *p;
    const unichar *a;
    const unichar *b;

    if (list == 0 || path == 0)
        return 0;
    else if (GDMRES_EMPTY(list) || GDMRES_EMPTY(path) || no < 0 || no >= list->len)
        return 0;
    node = list->u.fields[no].tree;
    p = path->u.str;
    for (; *p != 0 && node != 0;) {
        b = p;
        a = node->name->u.str;
        while (*a != 0 && *b != 0 && *b == *a) {
            a++;
            b++;
        }
        if (*a != 0 || (*b != 0 && *b != '.')) {
            node = node->next;
        } else {
            if (*b == '.' && node->type == 2) {
                node = node->child;
                p = b + 1;
            } else if (*b == 0) {
                return node;
            } else {
                return 0;
            }
        }
    }
    return 0;
}
