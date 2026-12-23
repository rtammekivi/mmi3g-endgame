/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: strlen=0x0804cc08 strcpy=0x08048cd0 memcpy=0x08049910 sscanf=0x0804b4d8 */
#include "CLwtPoiDetailBuilder.h"
#include "CLwtLitAccess.h"
#include "lwtText.h"
#include "lwtTracing.h"

extern "C" {
unsigned strlen(const char *text);
char *strcpy(char *target, const char *source);
void *memcpy(void *target, const void *source, unsigned size);
int sscanf(const char *text, const char *format, ...);
}

extern const char numberFormat[] __asm__("s_099227f0");
extern const char transformFailed[] __asm__("s_099227fc");

int appendLwtDetail(char **target, char tag, const char *text, short *size, int &isAdded) __asm__("FUN_08f24c90");
void mergeLwtDetails(const char *text, char *target, short size, const CISLitColumns *columns) __asm__("FUN_08f24d18");
void finishLitSearch(CISLitSearchPool *pool) __asm__("FUN_08ccb614");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

void CLwtPoiDetailBuilder::loadTexts(int country)
{
    if (country != m_country) {
        getLwtText(m_groupText, sizeof m_groupText, TypeSchema, country, 0, 2);
        getLwtText(m_typeText, sizeof m_typeText, TypeSchema, country, 0, 1);
        m_country = country;
    }
}

int appendLwtDetail(char **target, char tag, const char *text, short *size, int &isAdded)
{
    int isHandled = *text == 0;
    short length = strlen(text) + 2;
    isAdded = 0;
    const short &available = *size;
    if (length > 2 && length < available) {
        **target = tag;
        strcpy(*target + 1, text);
        *target += length;
        (*target)[-1] = '\n';
        *size -= length;
        isHandled = 1;
        isAdded = isHandled;
    }
    return isHandled;
}

void mergeLwtDetails(const char *text, char *target, short size, const CISLitColumns *columns)
{
    int hasStreet;
    int hasNumber;
    int hasCity;
    if (appendLwtDetail(&target, CLwtPoiDetailBuilder::StreetTag, columns->m_columns[CLwtPoiDetailBuilder::StreetColumn].m_text, &size, hasStreet) &&
        appendLwtDetail(&target, CLwtPoiDetailBuilder::NumberTag, columns->m_columns[CLwtPoiDetailBuilder::NumberColumn].m_text, &size, hasNumber) &&
        appendLwtDetail(&target, CLwtPoiDetailBuilder::CityTag, columns->m_columns[CLwtPoiDetailBuilder::CityColumn].m_text, &size, hasCity)) {
        *target = 0;
        while (*text && size > 1) {
            short length = 0;
            while (isDifferent(text[length], 0) & isDifferent(text[length], '\n'))
                length++;
            if (text[length] == '\n')
                length++;
            if ((*text == CLwtPoiDetailBuilder::NumberTag && hasNumber) || (*text == CLwtPoiDetailBuilder::StreetTag && hasStreet) ||
                (*text == CLwtPoiDetailBuilder::CityTag && hasCity)) {
                text += length;
            } else {
                if (size <= length)
                    break;
                memcpy(target, text, length);
                text += length;
                target += length;
                size -= length;
            }
            *target = 0;
        }
    }
}

int CLwtPoiDetailBuilder::buildPoiDetails(CLwtPoiResultEntry *entry, int country)
{
    int isBuilt = 0;
    if (entry->m_detailCountry != country) {
        m_columns.reset();
        m_columns.m_number = country;
        if (getLwtLitAccess()->getNamePool()->openLocation(&entry->getLocation(), &m_columns)) {
            char text[DetailSize];
            int type;
            copyLitText(text, entry->m_details, sizeof entry->m_details);
            entry->m_details[0] = 0;
            if (sscanf(m_columns.m_columns[CategoryColumn].m_text, numberFormat, &type) != 1)
                type = 0;
            entry->m_type = type;
            entry->m_number = 0;
            mergeLwtDetails(text, entry->m_details, sizeof entry->m_details - 1, &m_columns);
            getLwtText(entry->m_text, TextSize, CategorySchema, country, 2, entry->getType());
            entry->m_detailCountry = country;
        } else {
            lwtTrace(lwtTraceInfo, transformFailed);
        }
    }
    if (entry->m_detailCountry == country) {
        loadTexts(country);
        isBuilt = 1;
    }
    finishLitSearch(getLwtLitAccess()->getNamePool());
    return isBuilt;
}
