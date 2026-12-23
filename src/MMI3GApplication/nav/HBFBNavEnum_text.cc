/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

extern const char noDataText[] __asm__("s_0986a1d0");
extern const char reservedTypeText[] __asm__("s_0986a1e8");
extern const char dataTypeText[] __asm__("s_0986a230");
extern const char criterionText[] __asm__("s_0986ab64");
extern const char unknownCriterionText[] __asm__("s_0986ab6c");

struct SCriterionName {
    int m_type;
    const char *m_name;
};

extern const SCriterionName criterionNames[] __asm__("d_0986aba0");

class HBFBNavEnum {
public:
    int dataTypeText(int type, CHBString &text) const __asm__("FUN_08e3f618");
    int criterionTypeText(int type, CHBString &text) const __asm__("FUN_08e3f66c");
};

int HBFBNavEnum::dataTypeText(int type, CHBString &text) const
{
    if (type == 0)
        text.format(noDataText);
    else if (type >= 23 && type <= 255)
        text.format(reservedTypeText, type);
    else
        text.format(::dataTypeText, type);
    return 1;
}

int HBFBNavEnum::criterionTypeText(int criterion, CHBString &text) const
{
    int type = criterion;
    if (type > 8) {
        if (type <= 15)
            type = 9;
        else if (type > 41) {
            if (type <= 63)
                type = 42;
            else if (type > 97) {
                if (type <= 120) {
                    if (type <= 103)
                        type = 98;
                    else
                        type = 104;
                } else if (type > 127) {
                    if (type <= 191)
                        type = 128;
                    if (type > 199) {
                        if (type <= 255)
                            type = 200;
                        if (type > 259) {
                            if (type > 1021)
                                type = 260;
                            if (type > 1023)
                                type = 1024;
                        }
                    }
                }
            }
        }
    }
    for (const SCriterionName *entry = criterionNames; entry->m_type != -1; entry++) {
        if (type == entry->m_type) {
            text.format(criterionText, entry->m_name, type);
            return 1;
        }
    }
    text.format(unknownCriterionText, type);
    return 0;
}
