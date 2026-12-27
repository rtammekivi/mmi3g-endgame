/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN7CNavWayC1ERKS_=0x082c2ecc */
#include "CRGManeuverCalc.h"

extern const short *g_characterTypes __asm__("d_09a610f0");

class CNavWay {
public:
    CNavWay(const CNavWay &other);
    int number() const __asm__("FUN_0828c5e0");

private:
    const void *m_way;
};

struct CRGSignText {
    char m_text[224];
    int m_reserved[2];
};

struct CRGSignedManeuver {
    char m_0[2080];
    int m_roadClass;
    char m_road[226];
    short m_count;
    char m_reserved[8];
    CRGSignText m_texts[4];
    char m_3248[16];
    CNavWay m_way;
};

int copyText(char *to, const char *from, unsigned int size) __asm__("FUN_08edb6a0");
int roadClassOf(int number) __asm__("FUN_0829b7c0");

static inline int isDigit(char character)
{
    return g_characterTypes[(unsigned char)character] & 32;
}

bool CRGManeuverCalc::readSign(CRGManeuver *maneuver, const char **text, int *size)
{
    if (!CRGRoundabouts::instance()->isEnabled())
        return false;
    int length = getTextLength(*text, *size);
    if (length < 0)
        return false;
    if (length > 0 && length <= 223) {
        CRGSignedManeuver *sign = (CRGSignedManeuver *)maneuver;
        CNavWay way(sign->m_way);
        sign->m_roadClass = roadClassOf(way.number());
        if (isDigit(**text)) {
            copyText(sign->m_road, *text, length + 1);
        } else {
            short &count = sign->m_count;
            if (count <= 3) {
                char *to = sign->m_texts[count].m_text;
                count++;
                copyText(to, *text, length + 1);
            }
        }
    }
    *text += length + 1;
    *size -= length - 1;
    return true;
}
