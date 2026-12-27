/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 strlen=0x0804cc08 strncmp=0x0804b0cc __movstrSI12_i4=0x0804d180 _ZN13CLocationTextC1Ev=0x08e7cad4 _ZN20SLocationDescriptionC1Eii=0x08f28a78 _ZN19CLocationItemReaderC1EP20SLocationDescriptioni=0x08f2877c _ZN12CLimItemTextC1Ev=0x0821116c _ZN16CLimItemPositionC1Ev=0x0820ec38 _ZN14CLimItemNumberC1Ev=0x08e9f870 */
#include "LocationDescriptionTransformer.h"

extern "C" int strcmp(const char *first, const char *second);
extern "C" int strncmp(const char *first, const char *second, unsigned size);
extern "C" unsigned strlen(const char *text);

int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
int readNameLanguage(unsigned name, int *language) __asm__("FUN_08279f2c");
int setCode(SLocationCode *code, const char *text) __asm__("FUN_08ede024");
int readNotePoint(const SLocationCode *code, SLwtPosition *position) __asm__("FUN_08eddb94");
int checkText(const char *text, const char **position) __asm__("FUN_08e7e2c4");

enum { NameSize = 224 };

CLocationItemReader::CLocationItemReader(SLocationDescription *description, int radius)
    : m_description(description)
{
    description->m_name.assign(0);
    description->m_kind = 0;
    description->m_position = lwtNoPosition;
    description->m_from = lwtNoPosition;
    description->m_to = lwtNoPosition;
    description->m_radius = radius;
}

static inline const char *codeName(const SLocationCode &code)
{
    return code.m_type == SLocationCode::TypeRoad ? code.m_name : 0;
}

static inline int isEither(int kind, int first, int second)
{
    return kind == first || kind == second;
}

void CLocationItemReader::read(const CLimItem *item)
{
    int type = 0;
    if (m_description->m_code.m_type == SLocationCode::TypeNone) {
        item->getType(&type);
        int itemType = type;
        switch (itemType) {
        case ItemCode: {
            CLimItemText text;
            if (item->getText(&text)) {
                setCode(&m_description->m_code, text.getText());
                readNotePoint(&m_description->m_code, &m_description->m_position);
                const unsigned short &codeKind = m_description->m_code.m_kind;
                unsigned short kind = codeKind;
                if (isEither(kind, SLocationDescription::KindCity, SLocationDescription::KindHouse) || isEither(kind, SLocationDescription::KindJunction, SLocationDescription::KindRoad) || isEither(kind, SLocationDescription::KindPosition, SLocationDescription::KindCoordinates)) {
                    m_description->m_kind = kind;
                    m_description->m_name.assign(codeName(m_description->m_code));
                }
            }
            break;
        }
        case ItemPosition: {
            CLimItemPosition position;
            if (item->getPosition(&position)) {
                convertCoordinates(LwtFormatSDS, position.getPoint()[0], position.getPoint()[1], LwtFormatStored, &m_description->m_position.m_x, &m_description->m_position.m_y);
                initScale(&m_description->m_position);
                if (m_description->m_position.m_x || m_description->m_position.m_y)
                    m_description->m_kind = itemType;
            }
            break;
        }
        case ItemName: {
            CLimItemText text;
            if (item->getText(&text))
                m_description->m_name = text.getValue();
            break;
        }
        case ItemRadius: {
            CLimItemNumber number;
            if (item->getNumber(&number))
                m_description->m_radius = number.getValue() * 10;
            break;
        }
        }
    }
}

int CAliasByText::getCosts(const unsigned &name) const
{
    char text[NameSize];
    if (!readFullName(name, text)) {
        if (!strcmp(m_text, text))
            return CostsEqual;
        int length = strlen(text);
        if (!strncmp(m_text, text, length)) {
            if (!m_refinement || !strncmp(m_text + length, m_refinement, m_refinementLength))
                return CostsRefined;
        }
    }
    return CostsDifferent;
}

int CAliasByLanguage::getCosts(const unsigned &name) const
{
    int isForeign = 0;
    int isSameLanguage = 0;
    int costs = NoCosts;
    char text[NameSize];
    int language;
    if (m_language != AnyLanguage && !readNameLanguage(name, &language) && language == m_language)
        isSameLanguage = 1;
    if (!readFullName(name, text)) {
        const char *position = 0;
        if (checkText(text, &position) >= 0) {
            const char *character = text;
            while (*character > 0)
                character++;
            isForeign = *character < 0;
        }
        costs = isSameLanguage ? !isForeign : isForeign ? 3 : 2;
    }
    return costs;
}

SLocationDescription::SLocationDescription(int country, int isTarget)
    : m_country(country), m_radius(DefaultRadius), m_position(lwtNoPosition), m_from(lwtNoPosition), m_to(lwtNoPosition), m_kind(0), m_isTarget(isTarget)
{
}

int CAliasByLanguage::find(unsigned *name, int *costs)
{
    unsigned alias = 0;
    unsigned best = 0;
    *costs = NoCosts;
    int isFound = m_aliases.getFirst(&alias);
    while (isFound == 1) {
        int aliasCosts = getCosts(alias);
        if (aliasCosts < *costs && m_filter.isMatching(&alias)) {
            *costs = aliasCosts;
            best = alias;
            if (aliasCosts <= 0) {
                *name = best;
                return 1;
            }
        }
        isFound = m_aliases.getNext(&alias);
    }
    if (*costs != NoCosts) {
        *name = best;
        return 1;
    }
    return 0;
}

int CAliasByText::find(unsigned *name, int *costs)
{
    unsigned alias = 0;
    unsigned best = 0;
    *costs = CostsDifferent;
    int isFound = m_aliases.getFirst(&alias);
    while (isFound == 1) {
        int aliasCosts = getCosts(alias);
        if (aliasCosts < *costs && m_filter.isMatching(&alias)) {
            *costs = aliasCosts;
            best = alias;
            if (aliasCosts <= 0) {
                *name = best;
                return 1;
            }
        }
        isFound = m_aliases.getNext(&alias);
    }
    if (*costs < CostsDifferent) {
        *name = best;
        return 1;
    }
    return 0;
}
