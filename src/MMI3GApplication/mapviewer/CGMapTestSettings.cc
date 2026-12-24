/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN17CGMapTestSettingsC1Ev=0x09358f90 memset=0x0804b7cc strcpy=0x08048cd0 */
#include "CHBString.h"

extern "C" {
void *memset(void *data, int value, unsigned size);
char *strcpy(char *target, const char *source);
}

extern const char noText[] __asm__("s_09a15630");
extern const char nameHamburg[] __asm__("s_09a15634");
extern const char nameFreiburg[] __asm__("s_09a1563c");
extern const char nameParis[] __asm__("s_09a15648");
extern const char nameMunich[] __asm__("s_09a15650");
extern const char nameLindau[] __asm__("s_09a15660");
extern const char nameIngolstadt[] __asm__("s_09a15668");
extern const char nameMilan[] __asm__("s_09a15674");
extern const char nameBadWindsheim[] __asm__("s_09a15684");

struct CGMapTestPlace {
    double m_x;
    double m_y;
    char m_name[20];
};

class CGMapTestSettings {
public:
    CGMapTestSettings();

private:
    enum { PlaceAmount = 8, TextSize = 255 };

    int m_0;
    int m_4;
    CHBString m_8;
    CGMapTestPlace m_places[PlaceAmount];
    int m_300;
    CHBString m_304;
    int m_308;
    int m_312;
    int m_316[4];
    char m_332[TextSize];
    char m_587[TextSize];
};

CGMapTestSettings::CGMapTestSettings()
    : m_0(0), m_4(0), m_8(noText), m_300(0), m_304(noText), m_308(0), m_312(0)
{
    m_316[0] = 0;
    m_316[1] = 0;
    m_316[2] = 0;
    m_316[3] = 0;
    memset(m_332, 0, sizeof m_332);
    memset(m_587, 0, sizeof m_587);
    m_places[0].m_x = 719007.20184186;
    m_places[0].m_y = 5950144.1706362;
    strcpy(m_places[0].m_name, nameHamburg);
    m_places[1].m_x = 563496.008;
    m_places[1].m_y = 5332800.007;
    strcpy(m_places[1].m_name, nameFreiburg);
    m_places[2].m_x = 168463.23;
    m_places[2].m_y = 5428613.2;
    strcpy(m_places[2].m_name, nameParis);
    m_places[3].m_x = 833447.996;
    m_places[3].m_y = 5348304.01;
    strcpy(m_places[3].m_name, nameMunich);
    m_places[4].m_x = 697214.20345396;
    m_places[4].m_y = 5282879.4143168;
    strcpy(m_places[4].m_name, nameLindau);
    m_places[5].m_x = 822549.0;
    m_places[5].m_y = 5418035.0;
    strcpy(m_places[5].m_name, nameIngolstadt);
    m_places[6].m_x = 658000.0;
    m_places[6].m_y = 5044000.0;
    strcpy(m_places[6].m_name, nameMilan);
    m_places[7].m_x = 750000.0;
    m_places[7].m_y = 5500000.0;
    strcpy(m_places[7].m_name, nameBadWindsheim);
}
