/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

struct StarRecCodeBook {
    int f0;
    void *f4;
    int f8;
    void *f12;
    void *f16;
    int f20;
    void *f24;
};

void StarRecCodeBook_Free(struct StarRecCodeBook **handle)
{
    struct StarRecCodeBook *book = *handle;

    if (book != 0) {
        LEX_FREE(book->f24);
        LEX_FREE(book->f16);
        LEX_FREE(book->f12);
        LEX_FREE(book->f4);
        LEX_FREE(book);
    }
}
