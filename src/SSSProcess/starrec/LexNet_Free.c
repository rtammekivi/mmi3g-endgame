/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

struct LexNetNode {
    int f0[14];
};

struct LexNetWord {
    int f0;
    void *text;
    void *phonemes;
    int f12;
    void *f16;
    void *f20;
    void *f24;
};

struct LexNet {
    int f0;
    void *data;
    int f8[2];
    struct LexNetNode *nodes;
    int nodeSize;
    int nodeCount;
    struct LexNetWord *words;
    int wordSize;
    int wordCount;
};

void LexNetNode_Free(struct LexNetNode *node) __asm__("FUN_08112e60");
int LexNet_Free(struct LexNet **handle) __asm__("FUN_08107c88");

int LexNet_Free(struct LexNet **handle)
{
    struct LexNet *net = *handle;
    int i;

    if (net != 0) {
        if (net->nodes != 0) {
            for (i = 0; i < net->nodeCount; i++)
                LexNetNode_Free(&net->nodes[i]);
        }
        if (net->words != 0) {
            for (i = 0; i < net->wordCount; i++) {
                struct LexNetWord *word = &net->words[i];
                struct LexNetWord *last = word;

                if (word != 0) {
                    if (word->text != 0)
                        LEX_FREE(word->text);
                    if (word->phonemes != 0)
                        LEX_FREE(word->phonemes);
                    if (word->f24 != 0)
                        LEX_FREE(word->f24);
                    if (word->f16 != 0)
                        LEX_FREE(word->f16);
                    if (last->f20 != 0)
                        LEX_FREE(last->f20);
                }
            }
        }
        if (net->data != 0)
            LEX_FREE(net->data);
        if (net->nodes != 0)
            LEX_FREE(net->nodes);
        if (net->words != 0)
            LEX_FREE(net->words);
        if (*handle != 0)
            LEX_FREE(*handle);
    }
    return 0;
}
