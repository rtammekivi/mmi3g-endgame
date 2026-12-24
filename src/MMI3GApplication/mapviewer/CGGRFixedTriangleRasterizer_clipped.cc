/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __divdi3_i4=0x0804ab70 */

static inline int toFixed(int value)
{
    return value << 16;
}

static inline int fixedProduct(int first, int second)
{
    return (long long)first * second >> 16;
}

static inline int fixedQuotient(int numerator, int denominator)
{
    return ((long long)numerator << 16) / denominator;
}

static inline int fixedCeil(int value)
{
    return (value + 0x7fff) >> 16;
}

static inline int pixelCenter(int value)
{
    return toFixed(fixedCeil(value)) + 0x8000;
}

struct CGGRFixedPoint {
    int m_x;
    int m_y;
};

struct CGGRFixedClip {
    int codeOf(const CGGRFixedPoint &point) const
    {
        int x = point.m_x >> 16;
        int y = point.m_y >> 16;
        return (x < m_left ? 1 : 0) | (x > m_right ? 2 : 0) | (y < m_top ? 4 : 0) | (y > m_bottom ? 8 : 0);
    }

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

class CGGRFixedTriangleRasterizer {
public:
    void fill(const CGGRFixedPoint &first, const CGGRFixedPoint &second, const CGGRFixedPoint &third,
              const CGGRFixedClip &clip) __asm__("FUN_0932e3ec");

private:
    void fillSpan(int y, int left, int right, const CGGRFixedClip &clip)
    {
        if (left > right) {
            int swapped = left;
            left = right;
            right = swapped;
        }
        int start = left;
        if (y < clip.m_top)
            return;
        if (left >= right)
            return;
        if (left > clip.m_right)
            return;
        if (right < clip.m_left)
            return;
        if (right > clip.m_right)
            right = clip.m_right + 1;
        if (left < clip.m_left) {
            int hidden = clip.m_left - left;
            left = clip.m_left;
            start += hidden;
        }
        int count = right - left;
        unsigned *pixel = m_pixels + y * m_stride + start;
        while (count--)
            *pixel++ = m_color;
    }

    unsigned *m_pixels;
    unsigned m_color;
    int m_stride;
};

void CGGRFixedTriangleRasterizer::fill(const CGGRFixedPoint &first, const CGGRFixedPoint &second, const CGGRFixedPoint &third,
                                       const CGGRFixedClip &clip)
{
    if (clip.codeOf(first) & clip.codeOf(second) & clip.codeOf(third))
        return;
    const CGGRFixedPoint *top = &first;
    const CGGRFixedPoint *middle = &second;
    const CGGRFixedPoint *bottom = &third;
    if (second.m_y >= first.m_y) {
        if (third.m_y >= second.m_y) {
            bottom = &third;
        } else if (third.m_y >= first.m_y) {
            middle = &third;
            bottom = &second;
        } else {
            top = &third;
            middle = &first;
            bottom = &second;
        }
    } else if (second.m_y >= third.m_y) {
        top = &third;
        bottom = &first;
    } else if (first.m_y >= third.m_y) {
        top = &second;
        middle = &third;
        bottom = &first;
    } else {
        top = &second;
        middle = &first;
    }
    int topY = top->m_y;
    int middleY = middle->m_y;
    int bottomY = bottom->m_y;
    int height = bottomY - topY;
    if (!height)
        return;
    int topX = top->m_x;
    int middleX = middle->m_x;
    int bottomX = bottom->m_x;
    int longWidth = bottomX - topX;
    int upperWidth = middleX - topX;
    int upperHeight = middleY - topY;
    int lowerWidth = bottomX - middleX;
    int lowerHeight = bottomY - middleY;
    long long side = (int)(((long long)longWidth * lowerHeight - (long long)height * lowerWidth) >> 16);
    if (!side)
        return;
    int isRight = side > 0;
    if (!upperHeight)
        upperHeight = 1;
    int leftStep;
    int rightStep;
    if (isRight) {
        leftStep = fixedQuotient(longWidth, height);
        rightStep = fixedQuotient(upperWidth, upperHeight);
    } else {
        leftStep = fixedQuotient(upperWidth, upperHeight);
        rightStep = fixedQuotient(longWidth, height);
    }
    int center = pixelCenter(topY);
    int y = center >> 16;
    int end = fixedCeil(middleY);
    center -= topY;
    int left = topX + fixedProduct(center, leftStep);
    int right = topX + fixedProduct(center, rightStep);
    int parts = 2;
    while (parts--) {
        for (; y < end && y <= clip.m_bottom; y++) {
            fillSpan(y, fixedCeil(left), fixedCeil(right), clip);
            left += leftStep;
            right += rightStep;
        }
        if (!lowerHeight)
            break;
        center = pixelCenter(middleY);
        y = center >> 16;
        end = fixedCeil(bottomY);
        int step = fixedQuotient(lowerWidth, lowerHeight);
        center -= middleY;
        if (isRight) {
            rightStep = step;
            right = middleX + fixedProduct(center, step);
        } else {
            leftStep = step;
            left = middleX + fixedProduct(center, step);
        }
    }
}
