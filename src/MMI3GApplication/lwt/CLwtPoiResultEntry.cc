/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN18CLwtPoiResultEntryC1Ev=0x08f1fddc memset=0x0804b7cc memcpy=0x08049910 strlen=0x0804cc08 sprintf=0x0804bf58 strcpy=0x08048cd0 __movstrSI12_i4=0x0804d180 */
#pragma interface

#include "CISLitDatabaseIterator.h"
#include "CLwtPoiSearchResult.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
unsigned strlen(const char *text);
int sprintf(char *text, const char *format, ...);
char *strcpy(char *target, const char *source);
}

extern const char entryNumberFormat[] __asm__("s_09921614");
extern int entryNumber __asm__("d_09a5c178");

void CLwtPoiResultEntry::set(const SLwtPosition &position, const CISLitLocation &location, const char *name, const char *details, int type, int number, int index,
                             short language)
{
    m_position = position;
    copyLitText(m_name, name, sizeof m_name);
    if (details)
        copyLitText(m_details, details, sizeof m_details);
    else
        m_details[0] = 0;
    memcpy(&m_location, &location, 6);
    m_type = type;
    m_number = number;
    m_index = index;
    m_hasDetails = 0;
    m_detailCountry = -1;
    m_language = language;
    m_kind = type;
    m_source = 0;
}

CLwtPoiResultEntry::CLwtPoiResultEntry()
    : m_position()
    , m_type(0)
    , m_language(0)
    , m_index(0)
    , m_number(0)
    , m_location()
    , m_kind(0)
    , m_elementAmount(0)
    , m_hasDetails(0)
    , m_detailCountry(-1)
    , m_next(0)
    , m_previous(0)
    , m_source(0)
    , m_isSelected(0)
{
    m_name[0] = 0;
    m_details[0] = 0;
    m_text[0] = 0;
}

void CLwtPoiResultEntry::load(CISLitDatabaseIterator *iterator, int isNumbered)
{
    if ((!m_name[0] || !m_details[0]) && iterator->position(&m_location, 0, 0)) {
        if (!m_name[0])
            copyLitText(m_name, iterator->getDisplayText(), sizeof m_name);
        if (!m_details[0])
            copyLitText(m_details, iterator->getName(), sizeof m_details);
        m_elementAmount = (unsigned short)iterator->m_tileAmount;
        m_hasDetails = ((unsigned)iterator->m_tileStart.m_block >> 31) ^ 1;
    }
    if (isNumbered) {
        char text[16];
        sprintf(text, entryNumberFormat, entryNumber);
        entryNumber++;
        unsigned length = strlen(m_name);
        unsigned added = strlen(text);
        char *name = m_name;
        char *target = name - added + sizeof m_name - 1;
        unsigned size = length + added;
        size++;
        if (size <= sizeof m_name)
            target = name + length;
        strcpy(target, text);
    }
}
