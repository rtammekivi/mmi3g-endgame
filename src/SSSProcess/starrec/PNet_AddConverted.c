/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct PNetConv {
    int f0[18];
};

struct PNetText {
    int f0[18];
    unsigned short *text;
    int f76[38];
    struct PNetConv *convs;
};

struct PNetSpan {
    int f0;
    int begin;
    int end;
};

int StarRec_UniConv_HangulDecomposition_UCS2(unsigned short *text, int size, void *buffer, void *map,
    unsigned short **out, int *count);
unsigned short PNet_GetBit(int bit) __asm__("FUN_0810835c");
int PNet_Convert(struct PNetConv *conv, unsigned short *text, unsigned int size, char **out) __asm__("FUN_08112fe4");
int PNet_AddText(struct PNetText *net, char *text, int separate, int language, unsigned short mask,
    unsigned short other, int node, int next, int size, struct PNetSpan *span) __asm__("FUN_08108184");
int PNet_AddConverted(char *work, struct PNetText *net, struct PNetSpan *span, int language, unsigned short mask,
    int node, int next) __asm__("FUN_08108370");

int PNet_AddConverted(char *work, struct PNetText *net, struct PNetSpan *span, int language, unsigned short mask,
    int node, int next)
{
    int res = 0;
    unsigned short *text = net->text + span->begin;
    int size = span->end - span->begin;
    char *out = 0;
    int n = size;
    int err;
    struct PNetConv *conv = &net->convs[language];
    int ret;

    if (conv == 0) {
        ret = 54237;
    } else if ((res = StarRec_UniConv_HangulDecomposition_UCS2(text, n, work + 1092, work + 1104, &text, &size)) == 0) {
        err = 0;
        for (n = size; n > 0; n--) {
            err = PNet_Convert(conv, text, n, &out);
            if (err != 20609)
                break;
        }
        if (err == 20609) {
            ret = 21458;
        } else if (err == 20610) {
            ret = 21456;
        } else if (err != 0) {
            ret = 21424;
        } else {
            if (mask == 0)
                mask = PNet_GetBit(language);
            ret = PNet_AddText(net, out, 1, language, mask, 65535, node, next, size, span);
        }
    } else {
        ret = 21457;
    }
    return ret;
}
