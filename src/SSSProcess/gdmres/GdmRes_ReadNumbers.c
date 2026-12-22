/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResNumber *GdmRes_ReadNumbers(struct GdmRes *res, struct GdmResCode *code, struct GdmResStream *stream,
                                        int *count)
{
    struct GdmResNumber *numbers = 0;
    struct GdmResNumber *p;
    int n;

    n = GdmResStream_ReadShort(stream);
    *count = n;
    if (n != 0) {
        numbers = GdmResHeap_Alloc(res->heap, n * sizeof(*numbers), 0);
        if (numbers == 0) {
            res->error = 1;
            return 0;
        }
        p = numbers;
        while (n-- != 0) {
            p->name = (const unichar *)GdmResStream_ReadShort(stream);
            p->value = (int)GdmResCode_ReadText(code, stream);
            p++;
        }
    }
    return numbers;
}
