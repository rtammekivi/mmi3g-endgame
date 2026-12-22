/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CRGManeuverCalcEntry {
public:
    void construct() __asm__("FUN_0828b9c8");
    void destroy() __asm__("FUN_082c4844");

    char m_data[3400];
};

extern CRGManeuverCalcEntry maneuverCalcEntries[8] __asm__("d_09cc7500");

void staticInitRGMultipleManeuverCalc(int initialize, int priority) __asm__("FUN_082c6dd0");

void staticInitRGMultipleManeuverCalc(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1) {
        CRGManeuverCalcEntry *entry = maneuverCalcEntries;
        for (int i = 7;; --i) {
            if (i == -1)
                break;
            entry->construct();
            ++entry;
        }
    }
    if (int now = priority == 0xffff && initialize == 0) {
        CRGManeuverCalcEntry *entry = maneuverCalcEntries + 8;
        for (;;) {
            if (entry == maneuverCalcEntries)
                break;
            --entry;
            entry->destroy();
        }
    }
}
