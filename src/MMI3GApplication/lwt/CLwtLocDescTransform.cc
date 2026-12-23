/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN17CISLitSearchMatchC1Ev=0x08301d88 _ZN11CLwtColumnsC1Ev=0x08ccdc4c memcpy=0x08049910 strcpy=0x08048cd0 sscanf=0x0804b4d8 strstr=0x0804ae2c */
#include "CLwtLocDescTransform.h"
#include "CLwtTextQuery.h"
#include "lwtPosition.h"
#include "lwtTracing.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
char *strcpy(char *target, const char *source);
char *strstr(const char *text, const char *part);
int sscanf(const char *text, const char *format, ...);
}

enum { Unlimited = 0x7fffffff };

int getResultAmount(const CISLitSearchPool *pool) __asm__("FUN_08f0dd74");

extern const char s_aliasMark[] __asm__("s_0991ec44");
extern const char s_aliasFormat[] __asm__("s_0991ec48");
extern const char s_refinementByDistance[] __asm__("s_0991ec50");

int CLwtLocDescTransform::openDatabase()
{
    int isOpen = CLwtJobBase::openDatabase();
    if (isOpen && m_pool && (unsigned)m_pool->getLowestValue(0) >> 28 & 1)
        m_isUtf8 = 1;
    return isOpen;
}

int CLwtLocDescTransform::cutAmbiguity(CISLitColumns *columns, int column)
{
    int isAmbiguous = 0;
    char *text = columns->m_columns[column].m_text;
    if (*text) {
        char *mark = strstr(text, s_aliasMark);
        if (mark) {
            if (mark[2] == '1')
                isAmbiguous = 1;
            *mark = 0;
        }
    }
    return isAmbiguous;
}

void CLwtLocDescTransform::replaceAlias(CISLitColumns *columns)
{
    char *mark = strstr(columns->m_columns[1].m_text, s_aliasMark);
    if (mark) {
        int alias;
        int value;
        sscanf(mark + 2, s_aliasFormat, &alias, &value);
        const char *name = m_pool->openAlias((unsigned short)alias, (short)value, 0);
        if (name)
            copyLitText(columns->m_columns[1].m_text, name, CISLitColumns::TextSize);
        else
            *mark = 0;
    }
    CLwtColumns search;
    copyLitText(search.m_columns[1].m_text, columns->m_columns[1].m_text, CISLitColumns::TextSize);
    search.m_type = 1;
    search.m_number = 0;
    if ((unsigned)m_pool->getLowestValue(0) >> 7 & 1) {
        if (!m_pool->prepare(&search, 1)) {
            search.m_columns[1].m_text[0] = 0;
            copyLitText(search.m_columns[0].m_text, columns->m_columns[1].m_text, CISLitColumns::TextSize);
            search.m_type = 0;
            if (m_pool->prepare(&search, 1)) {
                copyLitText(columns->m_columns[0].m_text, columns->m_columns[1].m_text, CISLitColumns::TextSize);
                columns->m_columns[1].m_text[0] = 0;
            }
        }
    }
}

int CLwtLocDescTransform::isSameName(const char *name, const char *text)
{
    char first;
    char second;
    do {
        second = *text++;
        first = *name++;
    } while ((second != 0 && second == first) != 0);
    return first == 0 & (unsigned char)second < 64;
}

int CLwtLocDescTransform::getMatchState(CISLitColumns *columns, int isStreet)
{
    int state = 0;
    char crossing = columns->m_columns[ColumnCrossing].m_text[0];
    columns->m_columns[ColumnCrossing].m_text[0] = 0;
    columns->m_type = isStreet ? ColumnStreet : ColumnCity;
    if (m_pool->prepare(columns, 1)) {
        CISLitSearchMatch match;
        if (m_pool->findOne(0, 0, 0, &match, 0, 0))
            state = match.m_state;
    }
    columns->m_columns[ColumnCrossing].m_text[0] = crossing;
    return state;
}
