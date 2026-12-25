/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct PhoneWord {
    int start;
    int context;
    int f8[2];
};

struct PhoneWords {
    int f0[2];
    int count;
    int f12;
    struct PhoneWord *words;
    int f20[3];
    char *active;
    int f36[3];
    short *phones;
};

struct PhoneTrans {
    unsigned short from[3];
};

struct PhoneState {
    unsigned short first;
    unsigned short f2[3];
};

struct PhoneModel {
    int f0;
    struct PhoneTrans *phones;
    int f8[3];
    struct PhoneState *states;
};

void Phones_AddLength(struct PhoneWords *list, struct PhoneModel *model, int *nodes, int *arcs)
    __asm__("FUN_081026ec");

void Phones_AddLength(struct PhoneWords *list, struct PhoneModel *model, int *nodes, int *arcs)
{
    int numNodes = *nodes;
    int numArcs = *arcs;
    int i, prev, code, width, first, last;
    int count = list->count;
    struct PhoneWord *words = list->words;
    short *phones = list->phones;
    char *active = list->active;
    struct PhoneTrans *trans = model->phones;
    struct PhoneState *states = model->states;
    short *q;

    for (i = 0; i < count; i++) {
        if (active != 0 && active[i] == 0)
            continue;
        if (words[i].context < 0) {
            prev = 1;
        } else {
            short *p;
            p = phones + words[words[i].context].start;
            do {
                code = *p++;
            } while (code >= 0);
            code = ~code;
            prev = trans[code].from[2];
        }
        numArcs++;
        q = phones + words[i].start;
        do {
            int k;

            code = *q++;
            k = code;
            if (k < 0)
                k = ~k;
            first = trans[k].from[0];
            last = trans[k + 1].from[0];
            numNodes += last - first;
            width = trans[k + 1].from[1] - trans[k].from[1];
            if (width == 0)
                width = 1;
            numArcs += states[last].first - states[first].first + width * prev;
            numArcs--;
            prev = trans[k].from[2];
        } while (code >= 0);
    }
    *nodes = numNodes;
    *arcs = numArcs;
}
