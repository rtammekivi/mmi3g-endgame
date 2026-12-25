/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct DecoderNet;
#include "signal.h"

struct DecoderNet {
    int f0[63];
    struct DecoderState *states;
    int f256[3];
    struct DecoderState *arcs;
    int f272;
    int *words;
};

int DecoderNet_HasArc(struct DecoderNet *net, int from, int to)
{
    int word = net->states[from].f4;
    int arc = net->states[to].f4;
    int lo = net->arcs[arc].first;
    int hi = net->arcs[arc + 1].first - 1;
    int mid = lo;
    int *words = net->words;

    for (;;) {
        if (lo > hi)
            break;
        if (words[mid] == word)
            return 1;
        if (words[mid] > word)
            hi = mid - 1;
        else
            lo = mid + 1;
        mid = (unsigned int)(lo + hi) >> 1;
    }
    return 0;
}
