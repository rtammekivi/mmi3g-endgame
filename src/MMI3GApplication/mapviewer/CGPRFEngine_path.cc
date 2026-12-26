/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1Ev=0x080bbd60 _ZTV19CGPathStepperLinear=0x0982e54c _ZN17CGPathStepperBaseD2Ev=0x08d03d40 _ZN19CGPathStepperLinearC1Ev=0x08d0198c _Z15angleDifferenceiiPi=0x08d042ec pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFEngine.h"
#include "CGPathStepperLinear.h"
#include "CHBTrace.h"

struct pthread_mutex_t;
extern "C" int pthread_mutex_lock(pthread_mutex_t *mutex);
extern "C" int pthread_mutex_unlock(pthread_mutex_t *mutex);

extern const CHBTraceInfo renderTextTrace __asm__("d_09d0b760");
extern pthread_mutex_t pathMutex __asm__("d_09d0b758");
extern CGPathBuffer pathBuffer __asm__("d_09d0b750");
extern char traceText[] __asm__("d_09d0b778");
extern int isStepperStuck __asm__("d_09a5ae9c");
extern const char fileName[] __asm__("s_0982e354");
extern const char s_0982e364[] __asm__("s_0982e364");
extern const char s_0982e3c0[] __asm__("s_0982e3c0");
extern const char s_0982e3d8[] __asm__("s_0982e3d8");
extern const char s_0982e3e8[] __asm__("s_0982e3e8");
extern const char s_0982e3f0[] __asm__("s_0982e3f0");
extern const char s_0982e400[] __asm__("s_0982e400");
extern const char s_0982e438[] __asm__("s_0982e438");

enum { TraceInfoLevel = 8, MaximumLength = 1000, MaximumRetries = 10, CoordinateLimit = 5000 };
enum { LabelIsLast = 2, LabelIsFirst = 4 };

static inline int getX(const CScreenPoint &point)
{
    return point.m_x;
}

static inline int getY(const CScreenPoint &point)
{
    return point.m_y;
}

static inline void copyTraceText(const int *text)
{
    traceText[0] = 0;
    if (text) {
        char *to = traceText;
        while (*text)
            *to++ = *text++;
        *to = 0;
    }
}

bool CGPRFEngine::layoutPath(const CGPathPoint *points, int count, const int *text, CGPRFGlyph *glyphs, const CGFixedValue &translation, CGPRFObstacle *obstacle, int layer, int offsetFromStart, int isForward, CScreenRect *bounds, UInt16 maximumTurn, int isRotated) const
{
    CHBTrace trace(&renderTextTrace);
    if (trace.isEnabled(TraceInfoLevel)) {
        copyTraceText(text);
        trace.info(s_0982e364, count, traceText, offsetFromStart, isForward, maximumTurn, translation.raw());
        trace.info(s_0982e3c0, m_horizontal, m_vertical);
        if (points) {
            for (int i = 0; i < count; i++)
                trace.info(s_0982e3d8, i, points[i].x(), points[i].y());
        }
    }
    int left = 0x7fffffff;
    int top = 0x7fffffff;
    int right = static_cast<int>(0x80000000);
    int bottom = static_cast<int>(0x80000000);
    if ((!text || count < 2) != 0 || (!points || !glyphs) != 0)
        return false;
    int index = 0;
    CGPathStepperBase *stepper = m_stepper;
    CGPathStepperLinear linearStepper;
    if (!stepper)
        stepper = &linearStepper;
    pthread_mutex_lock(&pathMutex);
    CGPathAngleCorrection *noCorrection = 0;
    if (!stepper || !m_font || !stepper->start(points, count, pathBuffer, translation, isRotated ? noCorrection : (CGPathAngleCorrection *)m_font, isForward)) {
        pthread_mutex_unlock(&pathMutex);
        return false;
    }
    stepper->setMinimumTurn(m_font->rotationStep());
    switch (m_horizontal) {
    case AlignCenter: {
        CScreenRect extent;
        getExtent(text, MaximumLength, extent, 0, 0);
        int length = stepper->length() - extent.m_size.m_width;
        stepper->moveSideways(length >> 1, 0);
        break;
    }
    case AlignRight: {
        CScreenRect extent;
        getExtent(text, MaximumLength, extent, 0, 0);
        int length = stepper->length();
        stepper->moveSideways(length - extent.m_size.m_width, 0);
        break;
    }
    }
    if (offsetFromStart)
        stepper->moveSideways(offsetFromStart, 0);
    UInt16 labelAngle;
    if (isRotated) {
        for (; text[index]; index++) {
            CScreenPoint position(0, 0);
            int retries = MaximumRetries;
            stepper->save();
            int angle = stepper->angle();
            glyphs->m_code = text[index];
            glyphs->m_56 = 1;
            for (;;) {
                glyphs->m_origin.m_x = stepper->x();
                glyphs->m_origin.m_y = stepper->y();
                glyphs->m_angle = angle;
                labelAngle = angle;
                m_font->loadGlyph(*glyphs);
                int isTurned = stepper->moveLabel(reinterpret_cast<const CGPathBox &>(*glyphs), glyphs->m_advanceX, reinterpret_cast<CGPathPoint *>(&position), &labelAngle, 0) == 5;
                if (index == 0)
                    break;
                angle = labelAngle;
                glyphs->m_angle = angle;
                int change = angle - glyphs[-1].m_angle;
                if (change < 0)
                    change += CGPRFont::FullCircle;
                unsigned turn = change;
                if (change > CGPRFont::FullCircle / 2)
                    turn = CGPRFont::FullCircle - change;
                if (turn > maximumTurn) {
                    pthread_mutex_unlock(&pathMutex);
                    return false;
                }
                if (!isTurned) {
                    if (--retries <= 0)
                        break;
                    int isPositive = change > 0;
                    int isSmall = change < CGPRFont::QuarterCircle;
                    if (!(isPositive & isSmall))
                        break;
                }
                if (!CGPRFont::areCrossing(glyphs[-1], *glyphs))
                    break;
                stepper->restore();
                if (!stepper->move(1))
                    break;
                angle = stepper->angle();
                stepper->save();
            }
            if (isStepperStuck) {
                hbAssertFailed(1051, fileName);
                for (int i = 0; text[i]; i++)
                    trace.info(s_0982e3e8, text[i], text[i]);
                for (int i = 0; i < count; i++)
                    trace.info(s_0982e3f0, i, points[i].x(), points[i].y());
                trace.info(s_0982e400, offsetFromStart, isForward, m_horizontal, m_vertical);
                isStepperStuck = 0;
            }
            glyphs->m_quadrant = 0;
            if (obstacle) {
                int left;
                int top;
                int right;
                int bottom;
                glyphs->getExtent(left, top, right, bottom);
                if (obstacle->test(left, top, right, bottom, layer, -1, -1, 0, 0, 0) == CGPRFObstacle::Blocked) {
                    pthread_mutex_unlock(&pathMutex);
                    return false;
                }
            }
            glyphs++;
        }
    } else {
        int previousAngle = stepper->angle();
        int angle;
        int isExact = 0;
        if (m_isExact)
            isExact = 1;
        int wasTurned = 0;
        int isTurned = 0;
        CGPRFGlyph *previous = 0;
        int previousCode = 0;
        CGPRFGlyph *glyph = glyphs;
        while ((text[index] && glyph) != 0) {
            CScreenPoint position(0, 0);
            int isLast = text[index + 1] == 0;
            stepper->save();
            angle = stepper->angle();
            UInt8 flags = (previousCode != ' ') | (isLast ? LabelIsLast : 0) | (index == 0 ? LabelIsFirst : 0);
            glyph->m_code = text[index];
            glyph->m_quadrant = 0;
            int isGlyphWanted = 1;
            int advance = 0;
            int isOverlapping;
            do {
                isOverlapping = 0;
                if (isGlyphWanted) {
                    isTurned = m_font->createGlyph(glyph->m_code, *glyph, angle, m_isDirectionWanted, &advance, 0);
                    isGlyphWanted = 0;
                }
                switch (stepper->moveLabel(reinterpret_cast<const CGPathBox &>(*glyph), advance, reinterpret_cast<CGPathPoint *>(&position), &labelAngle, flags)) {
                case 2:
                case 4:
                    m_font->createGlyph(static_cast<UInt16>(text[index]), *glyph, labelAngle, m_isDirectionWanted, 0, 0);
                    if (wasTurned) {
                        glyph->m_position += position;
                        if (previous)
                            isOverlapping = m_font->overlaps(*previous, *glyph, isExact);
                        glyph->m_position -= position;
                    }
                    break;
                case 1:
                case 3:
                    m_font->createGlyph(static_cast<UInt16>(text[index]), *glyph, labelAngle, m_isDirectionWanted, 0, 0);
                    if (index) {
                        glyph->m_position += position;
                        if (previous)
                            isOverlapping = m_font->overlaps(*previous, *glyph, isExact);
                        glyph->m_position -= position;
                    }
                    break;
                case 5:
                    glyph->m_position += position;
                    if (previous)
                        isOverlapping = m_font->overlaps(*previous, *glyph, isExact);
                    glyph->m_position -= position;
                    break;
                default:
                    if (wasTurned) {
                        glyph->m_position += position;
                        if (previous)
                            isOverlapping = m_font->overlaps(*previous, *glyph, isExact);
                        glyph->m_position -= position;
                    } else {
                        int difference;
                        if (angle != previousAngle && !angleDifference(previousAngle, angle, &difference) && index) {
                            glyph->m_position += position;
                            if (previous)
                                isOverlapping = m_font->overlaps(*previous, *glyph, isExact);
                            glyph->m_position -= position;
                        }
                    }
                    break;
                }
                if (isOverlapping) {
                    stepper->restore();
                    if (!stepper->move(previousCode != ' ')) {
                        pthread_mutex_unlock(&pathMutex);
                        return false;
                    }
                    int newAngle = stepper->angle();
                    if (angle != newAngle) {
                        angle = newAngle;
                        isGlyphWanted = 1;
                    }
                    stepper->save();
                }
                if (getX(position) > CoordinateLimit || getX(position) < -CoordinateLimit || getY(position) > CoordinateLimit || getY(position) < -CoordinateLimit) {
                    pthread_mutex_unlock(&pathMutex);
                    return false;
                }
            } while (isOverlapping);
            if (isStepperStuck) {
                trace.info(s_0982e438, isStepperStuck, 0);
                for (int i = 0; text[i]; i++)
                    trace.info(s_0982e3e8, text[i], text[i]);
                for (int i = 0; i < count; i++)
                    trace.info(s_0982e3f0, i, points[i].x(), points[i].y());
                trace.info(s_0982e400, offsetFromStart, isForward, m_horizontal, m_vertical);
                isStepperStuck = 0;
                hbAssertFailed(1266, fileName);
            }
            if (index) {
                int change = previousAngle > glyph->m_angle ? previousAngle - glyph->m_angle : glyph->m_angle - previousAngle;
                if (change > CGPRFont::FullCircle / 2)
                    change = CGPRFont::FullCircle - change;
                if (static_cast<unsigned>(change) > maximumTurn) {
                    pthread_mutex_unlock(&pathMutex);
                    return false;
                }
            }
            previousAngle = glyph->m_angle;
            wasTurned = isTurned;
            previousCode = text[index];
            glyph->m_origin = position;
            glyph->m_position += position;
            if (bounds) {
                if (left > glyph->m_position.m_x)
                    left = glyph->m_position.m_x;
                if (top > glyph->m_position.m_y)
                    top = glyph->m_position.m_y;
                if (right < glyph->right())
                    right = glyph->right();
                if (bottom < glyph->bottom())
                    bottom = glyph->bottom();
            }
            if (obstacle && obstacle->test(glyph->left(), glyph->top(), glyph->right(), glyph->bottom(), layer, -1, -1, 0, 0, 0) == CGPRFObstacle::Blocked) {
                pthread_mutex_unlock(&pathMutex);
                return false;
            }
            index++;
            previous = glyph;
            glyph++;
        }
    }
    if (bounds) {
        bounds->setPosition(CScreenPoint(left, top));
        int width = right - left;
        CScreenSize &size = bounds->m_size;
        size.m_width = width + 1;
        bounds->normalize();
        int height = bottom - top;
        size.m_height = height + 1;
        bounds->normalize();
    }
    pthread_mutex_unlock(&pathMutex);
    return true;
}
