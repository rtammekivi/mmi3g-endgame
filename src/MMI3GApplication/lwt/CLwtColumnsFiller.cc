/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN8CGtmTextC1Ev=0x0821116c sscanf=0x0804b4d8 _ZN12CLimIteratorC1ERKS_=0x08efc3bc _ZN12CLimIteratorD1Ev=0x0820ed16 _ZN18CLwtColumnsVisitorC1ERK17CLwtColumnsFiller=0x08f0ec1e */
#include "CLwtColumnsFiller.h"
#include "CLim.h"
#include "CISLitColumns.h"

extern "C" int sscanf(const char *text, const char *format, ...);

extern const char s_rectangleFormat[] __asm__("s_0991ec2c");
extern const char s_positionFormat[] __asm__("s_0991ec3c");

int readNameId(CRequestItem *item, int *id) __asm__("FUN_08e9f1c4");
int readNameText(CRequestItem *item, CGtmText *text) __asm__("FUN_08e9fd60");

class CLwtColumnsVisitor {
public:
    CLwtColumnsVisitor(const CLwtColumnsFiller &filler);
    int operator()(CRequestItem *item) __asm__("FUN_08f0ee04");

private:
    CLwtColumnsFiller *m_filler;
};

CLimIterator findItem(CLimIterator first, CLimIterator last, CLwtColumnsVisitor visitor) __asm__("FUN_08f0fcc0");

int CLwtColumnsFiller::fill(CRequestItem *item)
{
    CGtmText text;
    int kind;
    readNameId(item, &kind);
    readNameText(item, &text);
    int isText = 1;
    switch (kind) {
    case 0:
        m_column = 34;
        break;
    case 1:
        m_column = 1;
        break;
    case 2:
        m_column = 3;
        break;
    case 16:
        m_column = 6;
        break;
    case 127:
        if (m_lastColumn == 3)
            m_column = 5;
        else if (m_lastColumn == 24)
            m_column = 25;
        else
            m_column = 36;
        break;
    case 3:
        m_column = 24;
        break;
    case 4:
        m_column = 26;
        break;
    case 5:
        m_column = 27;
        break;
    case 385:
        sscanf(text.getText(), s_rectangleFormat, &m_columns->m_areas[2].m_lower.m_x, &m_columns->m_areas[2].m_lower.m_y,
               &m_columns->m_areas[2].m_upper.m_x, &m_columns->m_areas[2].m_upper.m_y);
        isText = 0;
        break;
    case 124:
        sscanf(text.getText(), s_positionFormat, &m_columns->m_areas[2].m_position.m_x, &m_columns->m_areas[2].m_position.m_y);
        isText = 0;
        break;
    case 126:
        isText = 0;
        break;
    default:
        isText = 0;
        break;
    }
    if (isText) {
        m_lastColumn = m_column;
        if ((m_column != 34 && m_column != 36) != 0)
            copyLitText(m_columns->m_columns[m_column].m_text, text.getText(), CISLitColumns::TextSize);
    }
    return m_column == 34;
}

CLimIterator findItem(CLimIterator first, CLimIterator last, CLwtColumnsVisitor visitor)
{
    while (first != last) {
        if (visitor(*first))
            break;
        ++first;
    }
    return first;
}

int CLwtColumnsFiller::fillAll(const CLimList &list)
{
    int isComplete = findItem(list.begin(), list.end(), CLwtColumnsVisitor(*this)) == list.end();
    return isComplete ? 34 : m_column;
}
