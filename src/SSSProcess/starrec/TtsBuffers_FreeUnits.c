/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void TtsBuffers_FreeUnits(struct TtsBuffers *buffers)
{
    buffers->f820 = 0;
    buffers->f824 = 0;
    buffers->f828 = 0;
    buffers->f832 = 0;
    buffers->f856 = 0;
    buffers->f860 = 0;
    LIST_FREE(buffers->f836);
    LIST_FREE(buffers->f840);
    LIST_FREE(buffers->f844);
    LIST_FREE(buffers->f848);
    LIST_FREE(buffers->f852);
}

