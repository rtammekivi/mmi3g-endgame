/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPromptText(struct PromptInst *inst, int id, const char **text) __asm__("FUN_08053ee4");

int prompterGetPromptText(struct PromptInst *inst, int id, const char **text)
{
    const char **p;
    struct PromptText *t;
    int n;

    if (inst == 0)
        return -2;
    if (text == 0)
        return -2;
    if (inst->texts == 0) {
        p = inst->prompts;
        if (p == 0)
            return -2;
        n = 0;
        while (*p != 0) {
            n++;
            p++;
        }
        if (id > n)
            return -1;
        *text = inst->prompts[id];
        return id;
    }
    t = inst->texts;
    while (t->text != 0) {
        if (t->id == id) {
            *text = t->text;
            return id;
        }
        t++;
    }
    return -1;
}
