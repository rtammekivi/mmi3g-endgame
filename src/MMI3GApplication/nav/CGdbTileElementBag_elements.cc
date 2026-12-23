/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN18CGdbElementAddressD1Ev=0x09250d14 _ZN15CGdbElementTextD1Ev=0x09252280 _ZN19CGdbElementIteratorC1ERK15CGHeapReference=0x08cb4b04 _ZN15CGdbElementTypeC1Ei=0x08caab44 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbDatabase.h"
#include "CGdbTile.h"

struct SGdbBagElement {
    int m_0[12];
};

class CGdbElementAddress {
public:
    ~CGdbElementAddress();

private:
    int m_0[36];
};

class CGdbElementText {
public:
    ~CGdbElementText();

private:
    int m_0[50];
};

class CGdbElementIterator {
public:
    CGdbElementIterator(const CGHeapReference &tile);
    void start() __asm__("FUN_08cb3e70");
    int next() __asm__("FUN_08cb3f90");
    int putToBagElement(SGdbBagElement *element) __asm__("FUN_08cb3d8c");
    unsigned char kind() const { return m_kind; }
    int type() const { return m_type; }
    int index() const { return m_index; }
    int count() const { return m_count; }
    int isNamed() const { return m_kind == 1; }

private:
    int m_0[2];
    char m_kind;
    int m_12[3];
    int m_type;
    int m_28[7];
    int m_index;
    int m_60[7];
    CGHeapReference m_tile;
    int m_count;
    int m_96[130];
    CGdbElementAddress m_address;
    CGdbElementText m_text;
};

class CGdbElementType {
public:
    CGdbElementType(int value);
    unsigned feature() const { return m_feature; }

private:
    unsigned m_feature : 10;
    unsigned m_10 : 22;
};

extern const CGTraceInfo elementsInfo __asm__("d_0981d2cc");
extern const char tileCondition[] __asm__("s_0981c99c");
extern const char tileText[] __asm__("s_0981c9b0");
extern const char levelCondition[] __asm__("s_0981c9cc");
extern const char levelText[] __asm__("s_0981c9c8");
extern const char countCondition[] __asm__("s_0981c9f4");
extern const char countText[] __asm__("s_0981c9d4");
extern const char elementsCondition[] __asm__("s_0981c850");
extern const char elementsText[] __asm__("s_0981ca50");
extern const char orderCondition[] __asm__("s_0981ca94");
extern const char orderText[] __asm__("s_0981ca78");
extern const char falseCondition[] __asm__("s_0981cac0");
extern const char switchText[] __asm__("s_0981caa8");
extern const char putCondition[] __asm__("s_0981cae8");
extern const char putText[] __asm__("s_0981cac8");

inline CGdbTile *tileOf(const CGHeapReference &reference)
{
    return reinterpret_cast<CGdbTile *>(reference.get());
}

inline int isBetween(unsigned value, unsigned first, unsigned last)
{
    if (value < first)
        return 0;
    if (value > last)
        return 0;
    return 1;
}

int CGdbTileElementBag::readElements(const CGHeapReference &reference)
{
    CGTraceScope scope(&elementsInfo);
    if (!reference.isUsed() || !tileOf(reference)->database())
        CGCHECK(2, &elementsInfo, 183, tileCondition, (tileText));
    m_content.m_database = tileOf(reference)->database();
    m_content.m_id = tileOf(reference)->get_id();
    m_content.m_contentKind = tileOf(reference)->contentKind();
    m_content.m_tileKind = tileOf(reference)->kind();
    const CGdbLevel *level = m_content.m_database->level(tileOf(reference)->layerNumber());
    unsigned i;
    if (level) {
        for (i = 0; i < 16; i++)
            m_content.m_levelValues[i] = level->value(i);
    } else {
        CGCHECK(2, &elementsInfo, 199, levelCondition, (levelText));
    }
    CGdbElementIterator iterator(reference);
    int count = iterator.count();
    if (static_cast<unsigned>(count) != m_content.getNumberOfElements()) {
        CGCHECK(2, &elementsInfo, 206, countCondition, (countText));
        return 0;
    }
    m_content.m_firstArea = count;
    m_content.m_firstLine = count;
    m_content.m_firstPoint = count;
    m_content.m_lastArea = count;
    m_content.m_lastLine = count;
    m_content.m_lastPoint = count;
    m_content.m_areaCount = 0;
    m_content.m_lineCount = 0;
    m_content.m_pointCount = 0;
    m_content.m_isShared = m_content.m_database->isShared();
    m_content.m_isLoaded = 0;
    m_content.m_isIncomplete = 0;
    m_content.m_52[0] = 0;
    m_content.m_52[1] = 0;
    m_content.m_52[2] = 0;
    m_content.m_52[3] = 0;
    m_content.m_76[0] = 0;
    m_content.m_76[1] = 0;
    m_content.m_76[2] = 0;
    m_content.m_76[3] = 0;
    m_content.m_firstOther = count;
    m_content.m_firstRoadSign = count;
    m_content.m_otherCount = 0;
    m_content.m_roadSignCount = 0;
    SGdbBagElement *elements = m_content.elements();
    if (!elements)
        CGCHECK(2, &elementsInfo, 238, elementsCondition, (elementsText));
    if (!elements)
        return 0;
    unsigned short *paintOrder = m_content.paintOrder();
    if (!paintOrder)
        CGCHECK(2, &elementsInfo, 243, orderCondition, (orderText));
    if (!paintOrder)
        return 0;
    i = 0;
    iterator.start();
    unsigned short *order = paintOrder;
    SGdbBagElement *element = elements;
    while (iterator.next()) {
        switch (iterator.kind()) {
        case 0:
            if (m_content.m_firstArea == count)
                m_content.m_firstArea = iterator.index();
            m_content.m_areaCount++;
            break;
        case 1:
            if (m_content.m_firstLine == count)
                m_content.m_firstLine = iterator.index();
            m_content.m_lineCount++;
            break;
        case 2: {
            if (m_content.m_firstPoint == count)
                m_content.m_firstPoint = iterator.index();
            CGdbElementType type(iterator.type());
            if (isBetween(type.feature(), 67, 74)) {
                if (m_content.m_firstRoadSign == count)
                    m_content.m_firstRoadSign = iterator.index();
                m_content.m_roadSignCount++;
            } else {
                if (m_content.m_firstOther == count)
                    m_content.m_firstOther = iterator.index();
                m_content.m_otherCount++;
            }
            m_content.m_pointCount++;
            break;
        }
        default:
            CGCHECK(4, &elementsInfo, 307, falseCondition, (switchText));
        }
        if (!iterator.putToBagElement(element))
            CGCHECK(2, &elementsInfo, 312, putCondition, (putText));
        element++;
        *order = i;
        i++;
        order++;
    }
    int areas = m_content.m_areaCount;
    if (areas)
        m_content.m_lastArea = m_content.m_firstArea + areas - 1;
    int lines = m_content.m_lineCount;
    if (lines)
        m_content.m_lastLine = m_content.m_firstLine + lines - 1;
    int points = m_content.m_pointCount;
    if (points)
        m_content.m_lastPoint = m_content.m_firstPoint + points - 1;
    expandStrings(reference);
    return 1;
}
