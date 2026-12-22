/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct CRGSignPostCalculator {
    char m_0[32912];
    void *m_route;
    char m_8094[20];
    int m_count;
    int m_candidates;
    int m_matches;
    int m_match;
};

struct SVectorEnds {
    int m_x;
    int m_y;
    char m_8[60];
};


void resetCalculator(CRGSignPostCalculator *self) __asm__("FUN_082c32e8");
int parseSignPosts(CRGSignPostCalculator *self, int way) __asm__("FUN_082c422c");
int signPostCount(CRGSignPostCalculator *self) __asm__("FUN_082c327c");
int directedWayAt(void *route, int index) __asm__("FUN_08298b58");
int readVector(int way, SVectorEnds *ends) __asm__("FUN_0829bdb0");
void maskPosition(CRGSignPostCalculator *self, int x, int y, int way) __asm__("FUN_082c3368");
void *signPostAt(CRGSignPostCalculator *self, int index) __asm__("FUN_082c328c");
void describeSignPost(CRGSignPostCalculator *self, void *signPost, void *description, unsigned char kind) __asm__("FUN_082c360c");

int calculateSignPost(CRGSignPostCalculator *self, int way, int index, void *description, char kind) __asm__("FUN_082c379c");

int calculateSignPost(CRGSignPostCalculator *self, int way, int index, void *description, char kind)
{
    unsigned char field = kind;
    resetCalculator(self);
    if (!parseSignPosts(self, way))
        return 0;
    int end = index + 20;
    self->m_count = signPostCount(self);
    self->m_candidates = self->m_count;
    while (self->m_candidates) {
        int next = directedWayAt(self->m_route, index);
        if (!next)
            break;
        SVectorEnds ends;
        if (readVector(next, &ends))
            break;
        maskPosition(self, ends.m_x, ends.m_y, next);
        index++;
        if (index >= end)
            break;
    }
    if (self->m_candidates == 1 && self->m_matches) {
        describeSignPost(self, signPostAt(self, self->m_match), description, field);
        return 1;
    }
    return 0;
}
