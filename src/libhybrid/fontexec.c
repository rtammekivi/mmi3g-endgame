#include <string.h>

typedef struct HGFontSize {
    int size;
    int numMarks;
} HGFontSize;

typedef struct HGFontMark {
    int id;
    int offset;
} HGFontMark;

typedef struct HGFontFrame {
    const unsigned char *pc;
    int label;
    int numLocals;
} HGFontFrame;

typedef struct HGFontLabel {
    unsigned short offset;
    unsigned short label;
} HGFontLabel;

typedef struct HGFontReloc {
    unsigned short offset;
    unsigned short label;
    unsigned char pos;
    unsigned char bits;
} HGFontReloc;

typedef union HGFontTemp {
    HGFontFrame frame;
    HGFontLabel label;
    HGFontReloc reloc;
} HGFontTemp;

extern int hgReadSVar(const unsigned char **pp);
extern unsigned hgGetLE32(const unsigned char *p);
extern void hgPutLE32(unsigned char *p, unsigned v);
extern unsigned hgPutBits(unsigned w, int pos, int n, unsigned v);
extern int hgEvalBinary(int op, int a, int b);
extern int hgPairFind(const unsigned char *t, int n, int key);
extern void hgPatchField(int op, int off, unsigned char *base, unsigned char *end, int *tab, int v);
extern const unsigned char hgOperandCounts[] __asm__("d_0004a7c8") __attribute__((visibility("hidden")));

static __inline__ int hgOperandCount(int op)
{
    int i = op >> 1;
    int odd = op & 1;

    return hgOperandCounts[i] >> odd * 4 & 15;
}

static __inline__ void hgPush(int **sp, int v)
{
    *(*sp)++ = v;
}

static __inline__ int hgPop(int **sp)
{
    int *p = *sp - 1;
    int v = *p;

    *sp = p;
    return v;
}

static __inline__ int hgEvalUnary(int op, int v)
{
    switch (op) {
    case 37:
        return v == 0;
    }
    return 0;
}

static __inline__ int hgLoad(int op, const char *p)
{
    int v = 0;

    switch (op) {
    case 9:
        v = *(const signed char *)p;
        break;
    case 10:
        v = *(const unsigned char *)p;
        break;
    case 11:
        v = *(const short *)p;
        break;
    case 12:
        v = *(const unsigned short *)p;
        break;
    case 13:
    case 14:
        v = *(const int *)p;
        break;
    }
    return v;
}

static __inline__ int hgLoadIndexed(int op, int i, int off, char *c)
{
    int v = 0;
    const void **p = (const void **)(c + off);

    switch (op) {
    case 43:
        v = ((const signed char *)*p)[i];
        break;
    case 44:
        v = ((const unsigned char *)*p)[i];
        break;
    case 45:
        v = ((const short *)*p)[i];
        break;
    case 46:
        v = ((const unsigned short *)*p)[i];
        break;
    case 47:
    case 48:
        v = ((const int *)*p)[i];
        break;
    }
    return v;
}

HGFontSize hgFontExec(unsigned char *code, int size, const unsigned char *prog, char *consts, char *data, const int *ids, HGFontMark *marks,
                     int maxMarks, int *vars, unsigned char *labels, unsigned char *relocs)
{
    int stack[64];
    HGFontFrame frames[16];
    const unsigned char *pc = prog + 1;
    int numLabels = 0;
    int pos = 0;
    int numMarks = 0;
    int numRelocs = 0;
    int nextLabel = 0;
    int label = 0;
    int *sp = stack;
    int *locals = &stack[63];
    HGFontFrame *frame = frames;
    unsigned char *out = code;
    unsigned char *end = code + size;
    char *bases[2] = {data, consts};
    HGFontSize result;
    int k;

    result.size = result.numMarks = -1;
    for (;;) {
        unsigned op = *pc++;
        const unsigned char *start;
        int i, n;
        int args[4];
        HGFontTemp t;

        if (op >= 60) {
            hgPush(&sp, op - 60);
            continue;
        }
        if (op >= 19 && op <= 36) {
            int b = hgPop(&sp);
            int a = hgPop(&sp);

            hgPush(&sp, hgEvalBinary(op, a, b));
            continue;
        }
        start = pc;
        n = hgOperandCount(op);
        i = 0;
        if (i < n) {
            do {
                args[i] = hgReadSVar(&pc);
                i++;
            } while (i < n);
        }
        switch (op) {
        case 0:
        case 1:
            if (hgPop(&sp) == 0 ? op != 1 : op != 0)
                pc = args[0] + start;
            break;
        case 2:
            pc = args[0] + start;
            break;
        case 49:
            t.frame.pc = pc;
            t.frame.label = label;
            t.frame.numLocals = 0;
            *frame++ = t.frame;
            pc = args[0] + start;
            nextLabel += 256;
            label = nextLabel;
            break;
        case 50:
            locals -= args[0];
            frame[-1].numLocals = args[0];
            break;
        case 51:
            t.frame = *--frame;
            locals += t.frame.numLocals;
            label = t.frame.label;
            pc = t.frame.pc;
            break;
        case 3:
            hgPush(&sp, sp[-2]);
            break;
        case 4:
            sp--;
            break;
        case 5:
        case 6: {
            int *p = vars + args[0];

            if (op == 5)
                *p = hgPop(&sp);
            else
                hgPush(&sp, *p);
            break;
        }
        case 7:
        case 8: {
            int *p = locals + args[0];

            if (op == 7)
                *p = hgPop(&sp);
            else
                hgPush(&sp, *p);
            break;
        }
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14: {
            int a = args[0];
            int b = args[1];
            int v = hgLoad(op, bases[a] + b);

            hgPush(&sp, v);
            break;
        }
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48: {
            int k = hgPop(&sp);
            int v = hgLoadIndexed(op, k, args[0], consts);

            hgPush(&sp, v);
            break;
        }
        case 15: {
            int a = args[0];
            int b = args[1];
            int id = a + label;
            int off = pos + b;

            t.label.offset = off;
            t.label.label = id;
            memcpy(labels + numLabels * 4, &t.label, 4);
            numLabels++;
            break;
        }
        case 16: {
            int a = args[0];
            int b = args[1];
            int off = pos + b;
            int id = a + label;

            t.reloc.offset = off;
            t.reloc.label = id;
            t.reloc.pos = args[2];
            t.reloc.bits = args[3];
            memcpy(relocs + numRelocs++ * 6, &t.reloc, 6);
            break;
        }
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
            hgPatchField(op, pos, code, end, args, hgPop(&sp));
            break;
        case 17: {
            int k = args[0];

            if ((int)(out + k) > (int)end)
                return result;
            pos = out - code;
            memcpy(out, pc, k);
            out += k;
            pc += k;
            break;
        }
        case 18:
            hgPush(&sp, args[0]);
            break;
        case 37: {
            int v = hgPop(&sp);

            hgPush(&sp, hgEvalUnary(op, v));
            break;
        }
        case 38: {
            int a = args[0];

            if (sp[-2] == a)
                sp[-1] = 1;
            break;
        }
        case 39: {
            int k = 0;
            unsigned mask = args[0];
            int v = sp[-1];
            int key = sp[-2];

            do {
                if ((mask & 1) & (key == k)) {
                    v = 1;
                    break;
                }
                mask >>= 1;
                k++;
            } while (mask != 0);
            sp[-1] = v;
            break;
        }
        case 41: {
            int a = args[0];

            if ((marks != 0) & (ids != 0)) {
                if (numMarks < maxMarks) {
                    HGFontMark m;

                    m.id = ids[a];
                    m.offset = out - code;
                    marks[numMarks] = m;
                    numMarks++;
                }
            }
            break;
        }
        case 42:
            goto done;
        }
    }
done:
    for (k = 0; k < numRelocs; k++) {
        HGFontReloc r;
        unsigned char *p;
        unsigned w;
        int to, v, kind;

        memcpy(&r, relocs + k * 6, 6);
        to = hgPairFind(labels, numLabels, r.label);
        p = code + r.offset;
        kind = *prog;
        if (kind == 1)
            v = (to - r.offset - 8) >> 1 >> 1;
        else if (kind == 2)
            v = to - r.offset - 4;
        else
            v = 0;
        w = hgPutBits(hgGetLE32(p), r.pos, r.bits, v);
        hgPutLE32(p, w);
    }
    result.size = out - code;
    result.numMarks = numMarks;
    return result;
}
