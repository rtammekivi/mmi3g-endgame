typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x1c];
    int active;
    char pad020[4];
    int join;
    char pad028[0x78 - 0x28];
    int xx, xy, yx, yy;
    int unk88;
    int flip;
    int shift;
    int round;
    char pad098[0x160 - 0x98];
    VGIPair first;
    char pad168[0x180 - 0x168];
    int firstExp;
    int minX, minY, maxX, maxY;
    char pad194[0x1b0 - 0x194];
    VGIPair origin;
    char pad1b8[0x1f0 - 0x1b8];
    VGIPair last;
    int lastExp;
    int started;
    VGIPair dir;
    VGIPair startNormal;
    VGIPair startLeft;
    VGIPair startRight;
    int count;
    int closed;
    VGIPair point;
    VGIPair normal;
    void *chain;
} VGIStroker;

extern void vgiChainLine(void *l, VGIPair a, int ea, VGIPair b, int eb);

void vgiStrokeMove(VGIStroker *c, VGIPair a, VGIPair s, VGIPair b)
{
    int x = b.x;
    int mx = ~(x >> 31);
    int y = b.y;
    int my = ~(y >> 31);
    VGIPair m;
    int inside;

    m.x = x & mx;
    m.y = y & my;
    inside = 0;
    if (a.x + m.x >= c->minX && s.x - m.x <= c->maxX && a.y + m.y >= c->minY && s.y - m.y <= c->maxY)
        inside = 1;
    if (inside) {
        vgiChainLine(c->chain, c->last, c->lastExp, a, c->firstExp);
        vgiChainLine(c->chain, a, c->firstExp, s, c->firstExp);
        c->last = s;
        c->lastExp = c->firstExp;
    } else if ((c->minX <= a.x && c->minX > s.x) || (c->minY <= a.y && c->minY > s.y) ||
               (c->maxX >= a.x && c->maxX < s.x) || (c->maxY >= a.y && c->maxY < s.y)) {
        vgiChainLine(c->chain, c->last, c->lastExp, s, c->firstExp);
        c->last = s;
        c->lastExp = c->firstExp;
    }
}
