/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "../hb/CGHydraContainerServer.h"

class CGdbVectorRun {
public:
    int merge(const CGdbVectorRun &next) __asm__("FUN_08cade90");

private:
    int isToEnd() const { return m_flags & 1; }
    int isRaw() const { return m_flags >> 1 & 1; }
    void extend(const CGdbVectorRun &next) { m_rawVectorCount += next.m_rawVectorCount; }

    enum {
        KindMask = 70,
        MaximumCount = 32765,
        NoReference = 0xffff
    };

    int m_layer;
    unsigned short m_feature;
    short m_nodeStart;
    short m_nodeEnd;
    unsigned short m_rawVectorReference;
    short m_rawVectorCount;
    unsigned char m_flags;
};

extern const CGTraceInfo mergeInfo __asm__("d_0981e048");
extern const char rawCondition[] __asm__("s_0981dd68");
extern const char rawText[] __asm__("s_0981dd54");
extern const char nextRawCondition[] __asm__("s_0981ddb8");
extern const char nextRawText[] __asm__("s_0981dda0");
extern const char startCondition[] __asm__("s_0981de1c");
extern const char startText[] __asm__("s_0981ddf8");
extern const char endCondition[] __asm__("s_0981de60");
extern const char endText[] __asm__("s_0981de40");
extern const char beforeStartText[] __asm__("s_0981dea8");
extern const char beforeEndText[] __asm__("s_0981ded8");

int CGdbVectorRun::merge(const CGdbVectorRun &next)
{
    CGTraceScope scope(&mergeInfo);
    if (m_layer != next.m_layer)
        return 0;
    if (m_rawVectorReference == NoReference || m_rawVectorCount <= 0 || next.m_rawVectorReference == NoReference || next.m_rawVectorCount <= 0) {
        if (m_rawVectorReference == NoReference || m_rawVectorCount <= 0)
            CGCHECK(2, &mergeInfo, 96, rawCondition, (rawText));
        if (next.m_rawVectorReference == NoReference || next.m_rawVectorCount <= 0)
            CGCHECK(2, &mergeInfo, 97, nextRawCondition, (nextRawText));
        return 0;
    }
    if (m_rawVectorReference + m_rawVectorCount != next.m_rawVectorReference)
        return 0;
    if (m_rawVectorCount + next.m_rawVectorCount > MaximumCount)
        return 0;
    if (isRaw()) {
        if ((m_flags & KindMask) != (next.m_flags & KindMask))
            return 0;
        extend(next);
        return 1;
    }
    if (next.isRaw())
        return 0;
    if (m_feature != next.m_feature)
        return 0;
    if (m_nodeStart <= next.m_nodeStart && (isToEnd() || m_nodeEnd >= next.m_nodeStart)) {
        if (!isToEnd()) {
            if (next.isToEnd()) {
                m_flags |= 1;
                m_nodeEnd = -1;
            } else if (m_nodeEnd < next.m_nodeEnd) {
                m_nodeEnd = next.m_nodeEnd;
            }
        }
        if (m_nodeStart > next.m_nodeStart)
            CGCHECK(2, &mergeInfo, 159, startCondition, (startText));
        if (!isToEnd() && (m_nodeEnd < next.m_nodeEnd || next.isToEnd()))
            CGCHECK(2, &mergeInfo, 160, endCondition, (endText));
        extend(next);
        return 1;
    }
    if (m_nodeStart >= next.m_nodeStart && (next.isToEnd() || m_nodeStart <= next.m_nodeEnd)) {
        m_nodeStart = next.m_nodeStart;
        if (!isToEnd() && next.isToEnd()) {
            m_flags |= 1;
            m_nodeEnd = -1;
        }
        if (m_nodeStart > next.m_nodeStart)
            CGCHECK(2, &mergeInfo, 174, startCondition, (beforeStartText));
        if (!isToEnd() && (m_nodeEnd < next.m_nodeEnd || next.isToEnd()))
            CGCHECK(2, &mergeInfo, 175, endCondition, (beforeEndText));
        extend(next);
        return 1;
    }
    return 0;
}
