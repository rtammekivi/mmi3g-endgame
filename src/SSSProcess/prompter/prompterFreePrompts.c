/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct Prompt {
    void *data;
    int count;
    unsigned int type;
};

int prompterFreePrompts(struct Prompt **prompts, int count) __asm__("FUN_08054074");

int prompterFreePrompts(struct Prompt **prompts, int count)
{
    int i = 0;
    int j;

    if (prompts != 0) {
        for (; i < count; i++) {
            if (prompts[i] != 0) {
                switch (prompts[i]->type) {
                case 2:
                    internStarRec_PAL_free(prompts[i]->data);
                    break;
                case 3:
                    internStarRec_PAL_free(prompts[i]->data);
                    break;
                case 4:
                    for (j = 0; j < prompts[i]->count; j++) {
                        if (((void ***)prompts[i]->data)[j] != 0 && *((void ***)prompts[i]->data)[j] != 0)
                            internStarRec_PAL_free(*((void ***)prompts[i]->data)[j]);
                        if (((void ***)prompts[i]->data)[j] != 0)
                            internStarRec_PAL_free(((void ***)prompts[i]->data)[j]);
                    }
                    internStarRec_PAL_free(prompts[i]->data);
                    break;
                }
            }
            internStarRec_PAL_free(prompts[i]);
            prompts[i] = 0;
        }
        if (*prompts != 0) {
            internStarRec_PAL_free(*prompts);
            *prompts = 0;
        }
        internStarRec_PAL_free(prompts);
    }
}
