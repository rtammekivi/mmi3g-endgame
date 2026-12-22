/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline int GdmRes_StrCmp(const unichar *a, const unichar *b)
{
    if (a == 0 || b == 0)
        return 1;
    while (*a == *b && *a != 0) {
        a++;
        b++;
    }
    return *a != *b;
}

int GdmRes_GetNumber(struct GdmRes *res, const unichar *name)
{
    struct GdmResNumber *numbers;
    int i;

    if (name == 0 || *name == 0)
        return 0;
    if (res->code->nnumbers != 0) {
        numbers = res->code->numbers;
        for (i = 0; i < res->code->nnumbers; i++) {
            if (GdmRes_StrCmp(numbers[i].name, name) == 0)
                return numbers[i].value;
        }
    }
    return GdmRes_StrToInt(name);
}
