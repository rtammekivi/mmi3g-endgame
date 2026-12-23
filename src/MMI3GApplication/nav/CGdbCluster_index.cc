/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"

extern const CGTraceInfo objectInfo __asm__("d_0981ed64");
extern const CGTraceInfo coordinateInfo __asm__("d_0981ed70");
extern const CGTraceInfo valueInfo __asm__("d_0981ed7c");
extern const CGTraceInfo tableInfo __asm__("d_0981ed88");
extern const CGTraceInfo switchInfo __asm__("d_0981ed94");
extern const char objectCondition[] __asm__("s_0981e5c0");
extern const char objectText[] __asm__("s_0981e5e4");
extern const char coordinateCondition[] __asm__("s_0981e60c");
extern const char coordinateText[] __asm__("s_0981e648");
extern const char valueCondition[] __asm__("s_0981e668");
extern const char valueText[] __asm__("s_0981e6bc");
extern const char tableCondition[] __asm__("s_0981e6d0");
extern const char tableText[] __asm__("s_0981e70c");
extern const char falseCondition[] __asm__("s_0981e724");
extern const char switchText[] __asm__("s_0981e72c");

class CGTraceScopedCheck {
public:
    CGTraceScopedCheck(const CGTraceInfo *info, int level, int line, const char *condition) : m_scope(info), m_check(info, level, line, condition) {}

    CGTraceScope m_scope;
    CGTraceCheck m_check;
};

#define CGSCOPECHECK(level, info, line, condition, arguments) \
    if (cgIsTraceEnabled(level)) { \
        CGTraceScopedCheck check(info, level, line, condition); \
        check.m_check.log arguments; \
    }

#define CGVERIFY(expression, info, line, condition, arguments) \
    if (!int(expression)) { \
        if (!int(expression)) \
            CGSCOPECHECK(2, info, line, condition, arguments) \
        return; \
    }

inline int isInvalid(const void *object)
{
    return !object | (unsigned long)object <= 10000;
}

void CGdbCluster::setTileAt(int x, int y, int tile, int isLayer)
{
    if (isInvalid(this)) {
        CGSCOPECHECK(2, &objectInfo, 501, objectCondition, (objectText))
        return;
    }
    CGVERIFY(x >= 0 && x < (1 << m_xShift) && y >= 0 && y <= (1 << m_yShift), &coordinateInfo, 507, coordinateCondition, (coordinateText));
    CGVERIFY(tile >= 0 && tile < m_count && tile < (0x100 << (8 * m_indexKind)), &valueInfo, 513, valueCondition, (valueText));
    int position = (y << m_xShift) + x;
    unsigned long table = reinterpret_cast<unsigned long>(isLayer ? m_layers : m_index);
    CGVERIFY(table && table > 10000, &tableInfo, 525, tableCondition, (tableText));
    switch (m_indexKind) {
    case 0:
        reinterpret_cast<unsigned char *>(table)[position] = tile;
        break;
    case 1:
        reinterpret_cast<unsigned short *>(table)[position] = tile;
        break;
    case 2:
        reinterpret_cast<int *>(table)[position] = tile;
        break;
    default:
        CGSCOPECHECK(4, &switchInfo, 536, falseCondition, (switchText));
    }
}
