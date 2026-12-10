typedef struct VGIPoint {
    float x, y;
} VGIPoint;

extern void vgiPointMid(VGIPoint *o, const VGIPoint *a, const VGIPoint *b, int flag) __asm__("FUN_0002d2f0");

void vgiPointBisect(VGIPoint *out, const VGIPoint *a, const VGIPoint *b, float limit, int flag)
{
    VGIPoint hiPoint, mid;
    float lo = 0.0f;
    float hi = 1.0f;
    int i;
    VGIPoint *p = &hiPoint;

    out->x = a->x;
    out->y = a->y;
    p->x = b->x;
    p->y = b->y;
    for (i = 0; i < 8; i++) {
        float t = lo * 0.5f + hi * 0.5f;

        vgiPointMid(&mid, out, &hiPoint, flag);
        if (t > limit) {
            hiPoint.x = mid.x;
            hiPoint.y = mid.y;
            hi = t;
        } else {
            out->x = mid.x;
            out->y = mid.y;
            lo = t;
        }
    }
}
