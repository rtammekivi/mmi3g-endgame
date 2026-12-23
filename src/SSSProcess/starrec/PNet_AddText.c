/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

extern char s_0817a2f4[];
extern char s_0817a328[];
extern char s_0817a32c[];
extern int Lex_debug __asm__("d_08180bd0");

int StarRec_PAL_strlen(const void *s);
int DynBuf_AddString(char **data, int *size, int *used, const char *text, int step) __asm__("FUN_08107b98");
int DynBuf_AddStringInclNull(char **data, int *size, int *used, const char *text, int step) __asm__("FUN_08107c08");
int *PNet_GetAlt(struct PNet *net, int index) __asm__("FUN_0810816e");
int PNet_AddText(struct PNet *net, char *text, int separate, int language, unsigned short mask,
    unsigned short other, int node, int next, int size, void *span) __asm__("FUN_08108184");

int PNet_AddText(struct PNet *net, char *text, int separate, int language, unsigned short mask,
    unsigned short other, int node, int next, int size, void *span)
{
    int ret = PNet_AddNode(net);
    int alt;
    int index = net->count - 1;
    struct PNetNode *item = &net->nodes[index];
    struct PNetNode *parent = &net->nodes[node];

    if (ret != 0)
        return ret;
    if (parent->child < 0)
        parent->child = index;
    else
        PNet_GetLastChild(net, node)->next = index;
    item->child = next;
    ret = DynBuf_AddItem(&net->alts, &net->altSize, &net->altCount, 4, 10, s_0817a2f4);
    if (ret != 0)
        return ret;
    item->f8 = net->altCount - 1;
    item->f16 = mask;
    item->f12 = size;
    item->f20 = 0;
    item->f24 = other;
    alt = net->altCount - 1;
    item->f28 = (int)span;
    *PNet_GetAlt(net, alt) = net->textUsed - 1;
    if (StarRec_PAL_strlen(text) != 0) {
        if (language >= 0) {
            ret = DynBuf_AddString(&net->text, &net->textSize, &net->textUsed,
                net->langs->items[language].language, 100);
            if (ret != 0)
                return ret;
        }
        if (separate != 0) {
            ret = DynBuf_AddString(&net->text, &net->textSize, &net->textUsed, s_0817a328, 100);
            if (ret != 0)
                return ret;
            ret = DynBuf_AddString(&net->text, &net->textSize, &net->textUsed, text, 100);
            if (ret != 0)
                return ret;
            ret = DynBuf_AddStringInclNull(&net->text, &net->textSize, &net->textUsed, s_0817a328, 100);
            if (ret != 0)
                return ret;
        } else {
            ret = DynBuf_AddStringInclNull(&net->text, &net->textSize, &net->textUsed, text, 100);
            if (ret != 0)
                return ret;
        }
    } else {
        ret = DynBuf_AddStringInclNull(&net->text, &net->textSize, &net->textUsed, text, 100);
        if (ret != 0)
            return ret;
    }
    if (Lex_debug != 0)
        Lex_Trace(s_0817a32c, text, mask, index, node, PNet_GetLastChild(net, node)->next);
    return ret;
}
