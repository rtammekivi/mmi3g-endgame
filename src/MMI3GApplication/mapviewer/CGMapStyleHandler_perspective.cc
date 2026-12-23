/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN17CGMapStyleHandler10scaleIndexEj=0x0926c90c */
#include "CGMapStyleHandler.h"

class CGMapSignStyle {
public:
    int isNumberCapital() __asm__("FUN_0927b268");
};

struct CMapPerspective {
    float m_values[6];
};

int CGMapStyleHandler::isLatinStyle(int type, int length)
{
    if (length)
        type = NamingStreetSign;
    int isLatin = m_namingAttributes[type] & 1;
    if (type == NamingStreetSign)
        isLatin = ((CGMapSignStyle &)m_signs.sign(length)).isNumberCapital();
    return isLatin;
}

int CGMapStyleHandler::findPerspective(unsigned scale, CMapPerspective &perspective)
{
    int isFound = 0;
    if (m_perspectives) {
        unsigned index = scaleIndex(scale);
        for (int i = m_perspectiveCount - 1; i >= 0; i--) {
            if (index >= m_perspectives[i].m_from && index <= m_perspectives[i].m_to) {
                isFound = 1;
                perspective.m_values[0] = m_perspectives[i].m_values[0] / 65536.0f;
                perspective.m_values[1] = m_perspectives[i].m_values[1] / 65536.0f;
                perspective.m_values[2] = m_perspectives[i].m_values[2] / 65536.0f;
                perspective.m_values[3] = m_perspectives[i].m_values[3] / 65536.0f;
                perspective.m_values[4] = m_perspectives[i].m_values[4] / 65536.0f;
                perspective.m_values[5] = m_perspectives[i].m_values[5] / 65536.0f;
                break;
            }
        }
    }
    return isFound;
}
