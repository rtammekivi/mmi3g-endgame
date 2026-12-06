/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CEnumEntry {
    int value;
    const char *name;
};

extern const CEnumEntry enumTable_9523648[] __asm__("d_09523648");
extern const CEnumEntry enumTable_952b738[] __asm__("d_0952b738");

class CTelDevEnumValue3 {
public:
    int fromValue_0848902c(const int &v) __asm__("FUN_0848902c");
    int fromValue_0849dd4c(const int &v) __asm__("FUN_0849dd4c");

private:
    int m_0;
    CHBString m_4;
    int m_8;
};

int CTelDevEnumValue3::fromValue_0848902c(const int &v)
{
    for (unsigned i = 0; i <= 6; i++) {
        if (enumTable_9523648[i].value == v) {
            m_4 = enumTable_9523648[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 3;
    return 0;
}

int CTelDevEnumValue3::fromValue_0849dd4c(const int &v)
{
    for (unsigned i = 0; i <= 12; i++) {
        if (enumTable_952b738[i].value == v) {
            m_4 = enumTable_952b738[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = 5;
    return 0;
}
