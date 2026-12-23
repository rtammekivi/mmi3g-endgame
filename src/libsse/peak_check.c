typedef struct {
    char pad0[102];
    short maxWidth;
    int f68;
    float scale[64];
} PeakParams;

int peak_check(const short mid, const short left, const short right, const short rise, const short area,
    const float *const v, const PeakParams *const o)
{
    int ret = 0;
    short width;
    const short maxWidth = o->maxWidth;
    const int half = (maxWidth + 1) >> 1;
    float x, y;

    x = v[mid] - v[left];
    y = v[mid] - v[right];
    if (x > (float)rise && y > (float)rise) {
        width = right - left;
        if (width > maxWidth || width <= 2)
            ret = 0;
        else if (!(mid - left <= half && right - mid <= half))
            ret = 0;
        else if (2.0f * v[mid] - (v[mid + 1] + v[mid - 1]) >= 600.0f && (x + y) * 0.5f * o->scale[width] > (float)area)
            ret = 1;
    }
    return ret;
}
