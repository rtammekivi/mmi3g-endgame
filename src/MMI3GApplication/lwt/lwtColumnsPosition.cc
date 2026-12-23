/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN12CLimTextItemC1EPKc=0x08e9d280 _ZN8CLimListC1Ev=0x08ea0e10 _ZN8CLimListD1Ev=0x08203350 sprintf=0x0804bf58 */
#include "CLwtLitAccess.h"

extern "C" int sprintf(char *text, const char *format, ...);

enum { KindCity = 2, KindStreet = 3, KindCrossing = 4, KindHouse = 5, KindPosition = 124, KindArea = 385 };
enum { ColumnCity = 3, ColumnStreet = 24, ColumnCrossing = 26, ColumnHouse = 27, BufferSize = 128 };

struct SNavLocation {
    int isValid() const __asm__("FUN_08cc7354");

    int m_x;
    int m_y;
    int m_minimumX;
    int m_minimumY;
    int m_maximumX;
    int m_maximumY;
};

class CLimTextItem {
public:
    CLimTextItem(const char *text);

private:
    int m_0[66];
};

class CLimList {
public:
    CLimList();
    ~CLimList();
    int add(const int &kind, const CLimTextItem &text) __asm__("FUN_08ea10fc");

private:
    int m_0[519];
};

extern const char s_positionFormat[] __asm__("s_0991e5e4");
extern const char s_areaFormat[] __asm__("s_0991e5ec");

char getSeparator(CLwtLitAccess *access) __asm__("FUN_08f07156");
int locate(const CLimList *list, SNavLocation *location) __asm__("FUN_08f0c180");

void replaceAllSeparators(CISLitColumns *columns) __asm__("FUN_08f0bbcc");
int locateColumns(CISLitColumns *columns) __asm__("FUN_08f0c368");

void replaceAllSeparators(CISLitColumns *columns)
{
    char text[CISLitColumns::TextSize];
    int separator = getSeparator(getLwtLitAccess());
    for (unsigned i = 0; i < CISLitColumns::ColumnAmount; i++) {
        if (columns->m_columns[i].m_text[0]) {
            copyLitTextRotated(columns->m_columns[i].m_text, text, CISLitColumns::TextSize, separator);
            copyLitText(columns->m_columns[i].m_text, text, CISLitColumns::TextSize);
        }
    }
}

int locateColumns(CISLitColumns *columns)
{
    SNavLocation *location = (SNavLocation *)&columns->m_areas[2];
    if (!location->isValid())
        return 0;
    CLimList list;
    char text[CISLitColumns::TextSize];
    int separator = getSeparator(getLwtLitAccess());
    copyLitTextRotated(columns->m_columns[ColumnCity].m_text, text, CISLitColumns::TextSize, separator);
    list.add(KindCity, CLimTextItem(text));
    copyLitTextRotated(columns->m_columns[ColumnStreet].m_text, text, CISLitColumns::TextSize, separator);
    list.add(KindStreet, CLimTextItem(text));
    if (columns->m_columns[ColumnCrossing].m_text[0]) {
        copyLitTextRotated(columns->m_columns[ColumnCrossing].m_text, text, CISLitColumns::TextSize, separator);
        list.add(KindCrossing, CLimTextItem(text));
    } else {
        list.add(KindHouse, CLimTextItem(columns->m_columns[ColumnHouse].m_text));
    }
    char buffer[BufferSize];
    sprintf(buffer, s_positionFormat, location->m_x, location->m_y);
    list.add(KindPosition, CLimTextItem(buffer));
    sprintf(buffer, s_areaFormat, location->m_minimumX, location->m_minimumY, location->m_maximumX, location->m_maximumY);
    list.add(KindArea, CLimTextItem(buffer));
    return locate(&list, location);
}
