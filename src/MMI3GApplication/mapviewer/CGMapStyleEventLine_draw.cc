/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 ceilf=0x0804c594 fmodf=0x08048d40 _ZN11CGNameColorC1Ej=0x08cf939e _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZmlRK11CGMapVectorf=0x08d0f2c0 _ZplRK11CGMapVectorS1_=0x08d0f2f0 _ZmiRK11CGMapVectorS1_=0x09275ddc _ZmlRK11CGMapVectorS1_=0x09275ea4 _ZeqRK11CGMapVectorS1_=0x09275f04 _ZngRK11CGMapVector=0x09275e10 _ZpLR11CGMapVectorRKS_=0x09275ed0 _ZN7CHBListI11CGMapVectorEC1Ev=0x09275f3c _ZN7CHBListI11CGMapVectorEC1Ei=0x09276350 _ZN7CHBListI11CGMapVectorED1Ev=0x09276120 _ZN7CHBListI11CGMapVectorEaSERKS1_=0x092763ec _ZN7CHBListI11CGMapVectorE4swapERS1_=0x092763c0 _ZN7CHBListI11CGMapVectorEixEi=0x09276284 _ZNK7CHBListI11CGMapVectorEixEi=0x0927624c _ZN7CHBListI11CGMapVectorE7reserveEi=0x092761b0 _ZN7CHBListI11CGMapVectorE6resizeEiRKS0_=0x09276550 _ZN7CHBListI11CGMapVectorE6insertEiiPKS0_=0x092765d0 _ZN7CHBListI12CScreenPointEC1Ei=0x08d13198 _ZN7CHBListI12CScreenPointED1Ev=0x08d12e04 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZN7CHBListI12CScreenPointE6insertEiiPKS0_=0x08d16108 _ZN16CGMapMarkerBrushC1EP16CGMapImageDevicePK11CScreenSizeP15SGMapNameImagesP15CGMapNameDevicePK24SGMapStyleAnimationFramei=0x09275d20 _ZTV16CGMapMarkerBrush=0x099fca6c _ZN14CGMapPathBrushD2Ev=0x0935ab0c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMapStyleOutline.h"
#include "CGMapStyleEventLine.h"
#include "CGMapVector.h"
#include "CHBList.h"

extern const char mapStyleTmcStreetFile[] __asm__("s_099fcad4");

extern "C" float ceilf(float value);
extern "C" float fmodf(float value, float divisor);

int roundToInt(double value) __asm__("FUN_09259a98");
float length(const CGMapVector &vector) __asm__("FUN_08d12bac");
void normalize(CGMapVector &vector) __asm__("FUN_09275e40");
CGMapVector operator*(const CGMapVector &vector, float factor);
CGMapVector operator+(const CGMapVector &a, const CGMapVector &b);
CGMapVector operator-(const CGMapVector &a, const CGMapVector &b);
CGMapVector operator-(const CGMapVector &vector);
CGMapVector &operator+=(CGMapVector &vector, const CGMapVector &other);
float operator*(const CGMapVector &a, const CGMapVector &b);
int operator==(const CGMapVector &a, const CGMapVector &b);

extern template struct CHBList<CGMapVector>;
extern template struct CHBList<CScreenPoint>;

class CGMapVectorList : public CHBList<CGMapVector> {
public:
    CGMapVectorList() {}
    CGMapVectorList(int capacity) : CHBList<CGMapVector>(capacity) {}
};

int isAreaIntersecting(const CGNamePoint *points, unsigned count, const CScreenRect &area) __asm__("FUN_09256ad4");

class CGMapPathBrush {
public:
    virtual ~CGMapPathBrush();
    virtual void draw(const CScreenPoint &position, int index);
};

class CGMapImageDevice {
public:
    void drawImage(const CScreenSize &screen, CGMapNameIcon *image, const CScreenRect &target, const CScreenPoint &source, const CGNameColor &color,
                   int isBlended) __asm__("FUN_08d09450");
};

class CGMapMarkerBrush : public CGMapPathBrush {
public:
    CGMapMarkerBrush(CGMapImageDevice *device, const CScreenSize *screen, SGMapNameImages *images, CGMapNameDevice *context,
                     const SGMapStyleAnimationFrame *frames, int frameCount);
    virtual ~CGMapMarkerBrush() {}
    virtual void draw(const CScreenPoint &position, int index);

private:
    int m_reserved[6];
};

void drawPath(unsigned short frameCount, unsigned short distance, const CHBList<CScreenPoint> &points, CGMapPathBrush &brush) __asm__("FUN_0935ab58");

template <class T> inline void append(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

void CGMapStyleEventLine::subdivide(const CHBList<CGMapVector> &points, CHBList<CGMapVector> &result, float distance)
{
    if (points.count() > 2) {
        result = points;
        CHBList<CGMapVector> source(points.count());
        do {
            source.resize(0, CGMapVector());
            source.swap(result);
            int i = 0;
            const float limit = distance * distance;
            for (; i < source.count() - 1; i++) {
                CGMapVector delta(source[i + 1] - source[i]);
                if (delta * delta < limit) {
                    append(result, source[i] + delta * 0.5f);
                    i++;
                } else {
                    append(result, source[i]);
                }
            }
            if (i <= source.count()) {
                if (!result.count() || !(source[source.count() - 1] == result[result.count() - 1]))
                    append(result, source[source.count() - 1]);
            }
        } while (result.count() < source.count());
    } else {
        result = points;
    }
}

void CGMapStyleEventLine::shift(int side, const CHBList<CGMapVector> &points, float distance, CHBList<CGMapVector> &result)
{
    if (points.count() > 2) {
        result.reserve(points.count());
        CGMapVector direction(points[1] - points[0]);
        CGMapVector previous;
        CGMapVector normal(-direction.m_y, direction.m_x);
        normal = normal * (float)side;
        normalize(normal);
        append(result, -direction);
        for (int i = 1; i < points.count() - 1; i++) {
            previous = normal;
            direction = points[i + 1] - points[i];
            float size = length(direction);
            normal = CGMapVector(-direction.m_y, direction.m_x) * (1.0f / size);
            normal = normal * (float)side;
            if (previous * direction < 0.0f) {
                CGMapVector middle(previous + normal);
                normalize(middle);
                append(result, points[i] + middle * distance);
            } else {
                CGMapVector delta((previous - normal) * 0.5f);
                CGMapVector middle((previous + normal) * 0.5f);
                float height = length(middle);
                float width = delta * delta;
                if (height * height > width)
                    middle += middle * (width / height / height);
                else
                    middle = middle * (1.0f / height);
                append(result, points[i] + middle * distance);
            }
        }
        const CGMapVector &next = result[1];
        result[0] += next;
        append(result, result[result.count() - 1] + direction);
    }
    if (points.count() == 2) {
        result.reserve(2);
        CGMapVector direction(points[1] - points[0]);
        CGMapVector normal(-direction.m_y, direction.m_x);
        normal = normal * (float)side;
        normalize(normal);
        append(result, points[0] + normal * distance);
        append(result, points[1] + normal * distance);
    }
}

static inline int toPixel(float value, unsigned size) { return (int)(value - (float)(size / 2)); }
static inline const CScreenSize &sizeOf(const CScreenRect &area)
{
    return area.m_size;
}

static inline int contains(const CScreenRect &area, const CScreenPoint &point)
{
    return !(area.m_position.m_x > point.m_x) && !(point.m_x > area.m_position.m_x + sizeOf(area).m_width)
           && !(area.m_position.m_y > point.m_y) && !(point.m_y > area.m_position.m_y + sizeOf(area).m_height);
}

void CGMapStyleEventLine::drawImages(CGMapImageDevice *device, const CScreenSize &screen, const CHBList<CScreenPoint> &points, signed char side)
{
    if (!m_frames)
        return;
    CGMapNameIcon *icon = m_context->icon(m_frames->m_icon);
    if (!icon)
        return;
    unsigned height = icon->height();
    unsigned width = icon->width();
    float size = height > width ? (float)(height / 2) : (float)(width / 2);
    if (size > 0.0f) {
        CHBList<CGMapVector> shifted;
        CHBList<CGMapVector> divided;
        CHBList<CGMapVector> source(points.count());
        for (int i = 0; i < points.count(); i++)
            append(source, CGMapVector((float)points[i].m_x, (float)points[i].m_y));
        if (source.count() <= 1)
            hbAssertFailed(275, mapStyleTmcStreetFile);
        subdivide(source, divided, size);
        shift(side, divided, size, shifted);
        float offset = size;
        int isEmpty = 1;
        CGNamePoint ends[2];
        CScreenRect area(CScreenPoint(-(int)width, -(int)height), CScreenSize(screen.m_width * 2, screen.m_height * 2));
        for (int i = shifted.count() - 1; i > 0; i--) {
            const CGMapVector &from = shifted[i];
            const CGMapVector &to = shifted[i - 1];
            CGMapVector delta(to - from);
            float distance = length(delta);
            ends[0].m_x = roundToInt(from.m_x);
            ends[0].m_x = roundToInt(from.m_y);
            CGNamePoint &end = ends[1];
            end.m_x = roundToInt(to.m_x);
            end.m_x = roundToInt(to.m_y);
            if (isAreaIntersecting(ends, 2, area)) {
                while (offset < distance - size) {
                    CGMapVector position(from + delta * (offset / distance));
                    CScreenPoint pixel(toPixel(position.m_x, width), toPixel(position.m_y, height));
                    if (contains(area, pixel))
                        device->drawImage(screen, icon, CScreenRect(pixel, CScreenSize(0, 0)), CScreenPoint(0, 0), CGNameColor(0), 1);
                    offset += size + size;
                    isEmpty = 0;
                }
                offset -= distance;
            } else {
                offset += fmodf(distance, size + size);
                isEmpty = 0;
            }
        }
        if (isEmpty && shifted.count()) {
            const CGMapVector &first = shifted[0];
            const CGMapVector &last = shifted[shifted.count() - 1];
            CGMapVector position((first + last) * 0.5f);
            CScreenPoint pixel(toPixel(position.m_x, width), toPixel(position.m_y, height));
            device->drawImage(screen, icon, CScreenRect(pixel, CScreenSize(0, 0)), CScreenPoint(0, 0), CGNameColor(0), 1);
        }
    }
}

void CGMapStyleEventLine::drawAnimated(CGMapImageDevice *device, const CScreenSize &screen, const CHBList<CScreenPoint> &points, signed char)
{
    if (!m_frames)
        return;
    CGMapNameIcon *icon = m_context->icon(m_frames->m_icon);
    if (!icon)
        return;
    unsigned height = icon->height();
    unsigned width = icon->width();
    float size = height > width ? (float)(height / 2) : (float)(width / 2);
    if (size > 0.0f) {
        CHBList<CGMapVector> path;
        CHBList<CGMapVector> divided;
        CHBList<CGMapVector> source(points.count());
        for (int i = 0; i < points.count(); i++)
            append(source, CGMapVector((float)points[i].m_x, (float)points[i].m_y));
        if (source.count() <= 1)
            hbAssertFailed(382, mapStyleTmcStreetFile);
        subdivide(source, divided, size);
        path = divided;
        CHBList<CScreenPoint> pixels(path.count());
        for (int i = 0; i < path.count(); i++) {
            const CGMapVector &point = path[i];
            append(pixels, CScreenPoint((int)(point.m_x + 0.5f), (int)(point.m_y + 0.5f)));
        }
        CGMapMarkerBrush brush(device, &screen, m_context->m_images, m_context->m_device, m_frames, m_frameCount);
        drawPath(m_frameCount, (int)ceilf(size), pixels, brush);
    }
}

void CGMapStyleEventLine::draw(CGMapImageDevice *device, const CScreenSize &screen, const CHBList<CScreenPoint> &points, signed char side)
{
    if (m_marker) {
        if (!m_marker->m_type)
            drawAnimated(device, screen, points, side);
        else
            drawImages(device, screen, points, side);
    }
}
