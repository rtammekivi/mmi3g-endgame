/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

struct StarRecItem {
    int id;
    struct StarRecItem *next;
};

struct StarRecAlt {
    int f0;
    struct StarRecItem *items;
};

struct StarRecRule {
    int f0[5];
    struct StarRecAlt *alts;
    int f24;
};

struct StarRecNet {
    int f0[18];
    struct StarRecRule *rules;
};

struct StarRecLex {
    int f0[10];
    struct StarRecNet *net;
};

const char *StarRecNet_GetRuleName(struct StarRecNet *net, int rule) __asm__("FUN_0810430a");
int StarRec_PAL_sprintf(char *to, const char *format, ...);
int Srec_CheckWord(struct Srec *srec, int rule, int index, const char *name, const char *text, int id, int f8, int f12,
                   int *f16, int f20) __asm__("FUN_080bc3bc");
int Srec_CheckAlternatives(struct Srec *srec, int rule, int from, int to) __asm__("FUN_080baf20");

extern char s_0816157c[];

int Srec_CheckAlternatives(struct Srec *srec, int rule, int from, int to)
{
    int error = 0;
    int i;
    int id = 0;
    struct StarRecNet *net;
    struct StarRecRule *rules;
    struct StarRecAlt *alts;
    struct StarRecAlt alt;
    struct StarRecItem *item;
    int f52 = 0;
    int f56 = 0;
    const char *name;
    char text[1024];

    net = ((struct StarRecLex *)srec->lex)->net;
    rules = net->rules;
    alts = rules[rule].alts;
    name = StarRecNet_GetRuleName(net, rule);
    for (i = from; i <= to; i++) {
        alt = alts[i];
        for (item = alt.items; item; item = item->next) {
            StarRec_PAL_sprintf(text, s_0816157c, name, i);
            id = item->id;
            error = Srec_CheckWord(srec, rule, i, text, text, id, 2, 0, &f52, f56);
            if (error)
                return error;
        }
    }
    return error;
}
