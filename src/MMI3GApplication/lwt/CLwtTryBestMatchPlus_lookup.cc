/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/xac -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14SLwtNameResultC1Ev=0x08301d88 sprintf=0x0804bf58 memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "CLwtLitAccess.h"
#include "CLwtTryBestMatchPlus.h"
#include "CXacDb.h"
#include "lwtPosition.h"
#include "lwtTracing.h"

enum { Unlimited = 0x7fffffff };

int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");
unsigned currentPosition(int *segment, SLwtPosition *position, const char *caller) __asm__("FUN_08eabf20");
int getNdlDatabase() __asm__("FUN_08210c08");
CXacDb *getXacDatabase(int database) __asm__("FUN_0823423e");
int tmcCountryOfArea(int area) __asm__("FUN_0827e02c");
int getCurrentLanguage() __asm__("FUN_08edb268");
const char *countryName(int country, int language) __asm__("FUN_08281d90");

extern const char rangeFormat[] __asm__("s_0991eef8");
extern const char carPositionCaller[] __asm__("s_0991ef6c");
extern const char noCountryGiven[] __asm__("s_0991ef9c");
extern const char noXacDatabase[] __asm__("s_0991f018");

static inline int hasFeature(const SXacGridFeature &feature)
{
    return feature.m_amount != 0;
}

int CLwtTryBestMatchPlus::getRangeDistance(unsigned number, const char *range, unsigned *nearest)
{
    unsigned first = 0;
    unsigned last = 0;
    int distance = Unlimited;
    if (!scanText(range, rangeFormat, &first, &last))
        first = 0;
    if (!last)
        last = first;
    if (first) {
        if (number >= first && number <= last) {
            *nearest = number;
            distance = 0;
        } else {
            int before = first - number;
            int behind = number - last;
            if (before > 0) {
                *nearest = first;
                distance = before;
            } else if (behind > 0) {
                *nearest = last;
                distance = behind;
            }
        }
    }
    return distance;
}

void CLwtTryBestMatchPlus::getCountryFromCarPosition(char *country)
{
    SLwtPosition position = lwtNoPosition;
    int segment = 0;
    unsigned state = currentPosition(&segment, &position, carPositionCaller);
    lwtTrace(lwtTraceInfo, noCountryGiven);
    if (country && (state >> 1 & 1)) {
        CXacDb *database = getXacDatabase(getNdlDatabase());
        if (database) {
            SXacGridNeighbours neighbours = database->getFeAtGeoPos(position.m_x, position.m_y);
            if (hasFeature(neighbours.m_features[4]))
                copyLitText(country, countryName(tmcCountryOfArea((short)neighbours.m_features[4].m_feature), getCurrentLanguage()), TextSize);
        } else {
            lwtTrace(lwtTraceInfo, noXacDatabase);
        }
    }
}
