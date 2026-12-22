/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CTmcEventTextC1Ev=0x085b0218 _ZN13CTmcEventTextC1Eiiii=0x085b0260 _ZN13CTmcEventTextD1Ev=0x085b01e4 _ZN14CTmcStringListC1Ev=0x080642b0 _ZN14CTmcStringListD1Ev=0x0804d4b0 _ZN12CTmcCodeListC1Ev=0x085b0150 _ZN12CTmcCodeListD1Ev=0x085b0180 */
#include "CTmcEventFormatter.h"

int CTmcEventTextCompare::operator()(const CTmcEventText &a, const CTmcEventText &b) const
{
    if (a.precedes(b))
        return -1;
    if (b.precedes(a))
        return 1;
    return 0;
}

inline int CTmcEventFormatter::indexOf(int code) const
{
    CTmcEventText text(code, 0, 21, 0);
    return m_texts.find(text);
}

CTmcEventText CTmcEventFormatter::format(const CTmcEvent *event) const
{
    CTmcEventText result;
    if (event) {
        CTmcStringList lines;
        CTmcCodeList icons;
        int selected = 0;
        for (int i = 0; i < event->phrases().m_count; i++) {
            int index = indexOf(event->phrases()[i].m_code);
            if (index != -1) {
                if (m_texts[index]->priority() < result.priority()) {
                    result = *m_texts[index];
                    result.m_selected = i;
                    selected = index;
                }
                lines.append(event->phrases()[i].m_text);
                icons.append(m_texts[index]->icon());
            } else {
                lines.append(event->phrases()[i].m_text);
                icons.append(21);
            }
        }
        if (result.m_selected < lines.m_count) {
            result.addLine(lines[result.m_selected]);
            result.addIcon(m_texts[selected]->icon());
        }
        for (int i = 0; i < lines.m_count; i++) {
            result.addLine(lines[i]);
            if (i < icons.m_count)
                result.addIcon(icons[i]);
        }
    }
    return result;
}

int CTmcEventText::iconId(const unsigned &index) const
{
    switch (m_icons[index]) {
    case 0:
    case 1:
    case 2:
        return 3;
    case 3:
        return 0;
    case 4:
        return 11;
    case 5:
        return 16;
    case 6:
        return 2;
    case 7:
        return 8;
    case 8:
        return 7;
    case 9:
        return 4;
    case 10:
        return 12;
    case 11:
        return 5;
    case 12:
        return 6;
    case 13:
        return 13;
    case 14:
        return 9;
    case 15:
        return 19;
    case 16:
        return 14;
    case 17:
        return 1;
    case 18:
        return 15;
    case 19:
        return 17;
    case 20:
        return 18;
    case 21:
        return -1;
    }
    return -1;
}
