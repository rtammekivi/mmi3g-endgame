/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN10CTextValueC1EPKc=0x08e9d280 _ZN13CPositionItemC1Ev=0x0820ec38 _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c strcmp=0x0804bcd4 */
#include "CLwtLitAccess.h"
#include "CLwtLocationDescription.h"
#include "CLwtTextQuery.h"
#include "CLwtTryBestMatchPlus.h"

enum { UnitLit = 3, UnitWgs = 5, ColumnArea = 34, NameSize = 128 };

extern const char s_0991f748[] __asm__("s_0991f748");
extern const char s_0991f74c[] __asm__("s_0991f74c");

extern "C" int strcmp(const char *first, const char *second);
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
int isValidArea(const CISLitArea *area) __asm__("FUN_08cc7354");
int getAreaName(const CISLitColumns *columns, char *name, int size, int x, int y, char separator, int column) __asm__("FUN_08f061fc");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

void CLwtTryBestMatchPlus::describeLocation(CISLitColumns *columns, void *, CLocationDescription *description)
{
    description->clear();
    for (int column = 0; column < CISLitColumns::ColumnAmount; column++) {
        char *text = columns->m_columns[column].m_text;
        if (*text) {
            int type;
            switch (column) {
            case ColumnCountry:
                type = CLocationDescription::TypeCountry;
                break;
            case ColumnCity:
                type = CLocationDescription::TypeCity;
                break;
            case ColumnPostalCode:
                type = CLocationDescription::TypePostalCode;
                break;
            case ColumnRefinement:
            case ColumnStreetRefinement:
                if (!strcmp(text, s_0991f748))
                    *text = 0;
                type = CLocationDescription::TypeRefinement;
                break;
            case ColumnStreet:
                type = CLocationDescription::TypeStreet;
                break;
            case ColumnHouseNumber:
                type = CLocationDescription::TypeHouseNumber;
                break;
            default:
                type = 0;
                break;
            }
            if (type)
                description->add(type, CTextValue(text));
        }
    }
    const CISLitArea *area = columns->getArea(ColumnArea);
    if (area && isValidArea(area)) {
        CPositionItem position;
        convertCoordinates(UnitLit, area->m_position.m_x, area->m_position.m_y, UnitWgs, position.point(), position.point() + 1);
        description->add(CLocationDescription::TypePosition, position);
        char name[NameSize];
        if (getAreaName(columns, name, sizeof name, area->m_position.m_x, area->m_position.m_y, getLwtLitAccess()->getSeparator(), ColumnArea))
            description->add(CLocationDescription::TypePositionName, CTextValue(name));
    }
    if (columns->m_columns[ColumnCountry].m_text[0]) {
        CLwtColumns search;
        CLwtTextQuery query(s_0991f74c, CLwtTextQuery::LanguageSchema, reinterpret_cast<void *>(m_4));
        copyLitText(search.m_columns[ColumnCountry].m_text, columns->m_columns[ColumnCountry].m_text, TextSize);
        search.m_type = ColumnCountry;
        if (getLwtLitAccess()->search(&search, 1)) {
            SLwtNameResult result;
            getLwtLitAccess()->find(0, 0, 0, 0, &result, 0, &query, 0);
            const char *code = result.m_name;
            while (isDifferent(*code, 0) & isDifferent(*code, '|'))
                code++;
            if (*code == '|')
                description->add(CLocationDescription::TypeCountryCode, CTextValue(code + 1));
        }
    }
}
