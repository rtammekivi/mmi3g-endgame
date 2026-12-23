/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

extern char s_0817a368[];
extern char s_0817a398[];
extern char s_0817a3c4[];
extern char s_0817a3c8[];
extern char s_0817a3cc[];
extern char s_0817a3d0[];
extern char s_0817a3d4[];
extern char s_0817a3d8[];
extern char s_0817a3dc[];
extern int Lex_debug __asm__("d_08180bd0");
extern int Lex_verbose __asm__("d_0817fe28");

int DynBuf_InitString(char **data, int *size, int *used, int step, const char *caller) __asm__("FUN_08107b44");
int DynBuf_AddString(char **data, int *size, int *used, const char *text, int step) __asm__("FUN_08107b98");
int *PNet_GetAlt(struct PNet *net, int index) __asm__("FUN_0810816e");
unsigned short PNet_GetPhoneticWord(struct PNet *net, char **out) __asm__("FUN_081084b4");

unsigned short PNet_GetPhoneticWord(struct PNet *net, char **out)
{
    int i = 0;
    unsigned short ret = DynBuf_InitString(&net->word, &net->wordSize, &net->wordUsed, 100, s_0817a368);
    struct PNetNode *node;
    char *text;
    int err;
    int j;

    if (ret == 0) {
        if (Lex_debug != 0)
            Lex_Trace(s_0817a398);
        do {
            node = &net->nodes[i];
            if (Lex_debug != 0)
                Lex_Trace(s_0817a3c4, i);
            if (node->f8 >= 0) {
                text = net->text + *PNet_GetAlt(net, node->f8);
                if (Lex_verbose != 0) {
                    Lex_Trace(s_0817a3c4, (unsigned short)node->f16);
                    Lex_Trace(s_0817a3c8, s_0817a3cc);
                    for (j = 0; j < net->nlangs; j++)
                        Lex_Trace(s_0817a3c4, ((unsigned short *)node->f40)[j]);
                    Lex_Trace(s_0817a3c8, s_0817a3d0);
                }
                if (*text != 0) {
                    if (Lex_debug != 0)
                        Lex_Trace(s_0817a3d4, text);
                    err = DynBuf_AddString(&net->word, &net->wordSize, &net->wordUsed, text, 100);
                    if (err == 0)
                        err = DynBuf_AddString(&net->word, &net->wordSize, &net->wordUsed, s_0817a3d8, 100);
                    ret = err;
                    if (ret != 0)
                        return ret;
                }
            }
            if (Lex_debug != 0)
                Lex_Trace(s_0817a3dc);
            i = node->first;
        } while (~i < 0);
        if (out != 0)
            *out = net->word;
    }
    return ret;
}
