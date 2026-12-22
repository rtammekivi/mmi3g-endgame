/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void TtsBuffers_Free(struct TtsBuffers *buffers)
{
    LIST_FREE(buffers->f788);
    LIST_FREE(buffers->f792);
    LIST_FREE(buffers->f796);
    LIST_FREE(buffers->f784);
    LIST_FREE(buffers->f800);
    TtsBuffers_Reset(buffers);
}

