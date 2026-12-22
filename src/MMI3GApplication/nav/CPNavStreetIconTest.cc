/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHBTimerListenerC2Ev=0x0808581c _ZTV19CPNavStreetIconTest=0x095747c8 _ZN19CPNavStreetIconTestC1EP12CNavSignCtrl=0x0859662c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN13CNavSignEntryC1Ev=0x085740c8 _ZN13CNavSignEntryD1Ev=0x085740f0 _ZN7CHBListI13CNavSignEntryEC1Ei=0x0857427c _ZN7CHBListI13CNavSignEntryED1Ev=0x08574144 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 sscanf=0x0804b4d8 */
#include "CPNavStreetIconTest.h"
#include "CPNavStreetIcon.h"

class CConsoleCommand;
class CConsoleArg;

int hbStrcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
extern "C" int sscanf(const char *text, const char *format, ...);
void getArgString(CConsoleCommand *command, CConsoleArg *argument, CHBString *text) __asm__("FUN_0807c09c");

extern CPNavStreetIconTest *streetIconTest __asm__("d_09a37bb4");
extern const char testCountries[][3] __asm__("d_09a37a88");
extern CConsoleCommand showCommand __asm__("d_09ce1330");
extern CConsoleArg nameArgument __asm__("d_09ce1320");
extern CConsoleArg countryArgument __asm__("d_09ce1310");
extern CConsoleArg prefixArgument __asm__("d_09ce1300");
extern CConsoleArg typeArgument __asm__("d_09ce12f0");
extern CConsoleArg numberArgument __asm__("d_09ce12e0");
extern const char s_US[] __asm__("s_09574828");
extern const char s_empty[] __asm__("s_095747e8");
extern const char s_SR[] __asm__("s_09574a7c");
extern const char s_MW[] __asm__("s_09574a80");
extern const char s_Eu[] __asm__("s_09574a84");
extern const char s_NA[] __asm__("s_09574a88");
extern const char s_RE[] __asm__("s_09574a8c");
extern const char s_X[] __asm__("s_09574a90");
extern const char s_prefixNumber[] __asm__("s_09574a94");
extern const char s_countryTypeIcon[] __asm__("s_09574a9c");
extern const char s_unknown[] __asm__("s_09574aa8");
extern const char s_EU[] __asm__("s_09574aac");
extern const char s_REopen[] __asm__("s_09574ab0");
extern const char s_IS[] __asm__("s_09574ab4");
extern const char s_open[] __asm__("s_09574ab8");
extern const char s_close[] __asm__("s_09574abc");
extern const char s_integer[] __asm__("s_095747dc");

CPNavStreetIconTest::CPNavStreetIconTest(CNavSignCtrl *ctrl) : m_timer(listener()), m_byCountry(0), m_ctrl(ctrl)
{
    streetIconTest = this;
}

void CPNavStreetIconTest::onTimer(CHBTimerEvent *event)
{
    if (*event->m_timer == m_timer) {
        int number = m_country;
        const char *country = testCountries[number];
        if (*country) {
            const char *type = s_empty;
            int roadType;
            if (m_byCountry) {
                type = s_SR;
                roadType = 10;
                m_country = number + 1;
            } else {
                roadType = m_roadType;
                if (roadType == 2) {
                    type = s_MW;
                    m_roadType = 6;
                } else if (roadType == 6) {
                    type = s_Eu;
                    m_roadType = 4;
                } else if (roadType == 4) {
                    type = s_NA;
                    m_roadType = 8;
                } else if (roadType == 8) {
                    type = s_RE;
                    m_roadType = 2;
                    if (hbStrcmp(country, s_US) == 0)
                        m_byCountry = 1;
                    m_country++;
                }
            }
            m_previous = m_current;
            m_current = m_next;
            CHBString name(s_X);
            CHBString prefix(s_X);
            CHBString countryText(country);
            int icon;
            if (m_byCountry) {
                CHBString state(country);
                CHBString us(s_US);
                icon = CPNavStreetIcon::calculateStreetIconId(name, us, state, roadType, number, 0);
                prefix = s_empty;
            } else {
                icon = CPNavStreetIcon::calculateStreetIconId(m_next.m_text, countryText, prefix, roadType, number, 0);
            }
            m_next.m_roadIcon = icon;
            m_next.m_road.format(s_prefixNumber, prefix.c_str(), number);
            m_next.m_text.format(s_countryTypeIcon, country, type, icon);
            m_next.m_40 = -1;
            SNavSignIcon signIcon;
            signIcon.m_kind = 2;
            signIcon.m_alpha = 128;
            signIcon.m_flags = 0;
            m_next.m_icons.append(signIcon);
            m_next.m_distance = 99999999;
            m_next.m_4 = 0;
            CHBList<CNavSignEntry> signs(4);
            signs.append(m_next);
            signs.append(m_current);
            signs.append(m_previous);
            m_ctrl->update(signs);
            m_timer.start(m_interval, 1);
            if (hbStrcmp(country, s_US) == 0)
                m_byCountry = 1;
        }
    }
}

int CPNavStreetIconTest::show()
{
    if (streetIconTest) {
        CHBString name;
        CHBString country;
        CHBString prefix;
        CHBString type;
        CHBString number;
        getArgString(&showCommand, &nameArgument, &name);
        getArgString(&showCommand, &countryArgument, &country);
        getArgString(&showCommand, &prefixArgument, &prefix);
        getArgString(&showCommand, &typeArgument, &type);
        getArgString(&showCommand, &numberArgument, &number);
        int roadNumber;
        int typeIndex;
        sscanf(number.c_str(), s_integer, &roadNumber);
        sscanf(type.c_str(), s_integer, &typeIndex);
        int roadType = 9;
        CHBString text(s_unknown);
        if (typeIndex == 0) {
            roadType = 6;
            text = s_EU;
        } else if (typeIndex == 1) {
            roadType = 2;
            text = s_MW;
        } else if (typeIndex == 2) {
            roadType = 4;
            text = s_NA;
        } else if (typeIndex == 3) {
            roadType = 8;
            text = s_REopen;
        } else if (typeIndex == 4) {
            roadType = 11;
            text = s_IS;
        } else if (typeIndex == 5) {
            roadType = 10;
            text = s_SR;
        }
        text.append(CHBString(s_open));
        text.append(prefix);
        text.append(number);
        text.append(CHBString(s_close));
        int icon = CPNavStreetIcon::calculateStreetIconId(name, country, prefix, roadType, roadNumber, 0);
        CNavSignEntry sign;
        sign.m_roadIcon = icon;
        sign.m_road.format(s_prefixNumber, prefix.c_str(), roadNumber);
        sign.m_text.format(s_countryTypeIcon, country.c_str(), text.c_str(), icon);
        sign.m_40 = -1;
        SNavSignIcon signIcon;
        signIcon.m_kind = 4;
        signIcon.m_alpha = 128;
        signIcon.m_flags = 0;
        sign.m_icons.append(signIcon);
        sign.m_distance = 99999999;
        sign.m_4 = 0;
        CHBList<CNavSignEntry> signs(4);
        signs.append(sign);
        if (streetIconTest)
            streetIconTest->m_ctrl->update(signs);
    }
    return 1;
}
