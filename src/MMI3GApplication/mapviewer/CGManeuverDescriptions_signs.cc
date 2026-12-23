/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGSignPostParserC1Ev=0x08336e5c _ZN16CGSignPostParserD1Ev=0x08336e20 */
#include "CGManeuverDescription.h"

class CGSignPostParser {
public:
    CGSignPostParser();
    ~CGSignPostParser();
    void parse(const CGSignPostTexts &texts) __asm__("FUN_0833852c");
    int itemCount() const __asm__("FUN_08336c18");
    const CGSignPostItem &item(int index) const __asm__("FUN_08336ec4");

private:
    int m_0[13];
};

int CGManeuverDescriptions::hasTurnToSign(unsigned short maneuver) const
{
    int hasSign = 0;
    for (int i = count() - 1; i >= 0; i--) {
        if ((unsigned char)(*this)[i].m_id == (unsigned char)maneuver) {
            CGSignPostParser signs;
            signs.parse((*this)[i].m_signs);
            for (int j = signs.itemCount() - 1; j >= 0; j--) {
                const CGSignPostItem &item = signs.item(j);
                if (item.isTurnTo() && item.itemType() == SPIT_NormalSignPostInfo && !item.normalInfo().isEmpty()) {
                    hasSign = 1;
                    break;
                }
            }
        }
    }
    return hasSign;
}
