/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN10CLimFilterC1Ev=0x08efe268 _ZN8CLimListC1Ev=0x08ea0e10 _ZN8CGtmTextC1Ev=0x0821116c _ZN12CLimIteratorD1Ev=0x0820ed16 memcpy=0x08049910 strlen=0x0804cc08 */
#include "CLim.h"

extern "C" unsigned strlen(const char *text);

extern const char s_percent[] __asm__("s_0991bfd8");
extern const char s_number[] __asm__("s_0991c010");
extern const char s_numbers[] __asm__("s_0991c014");

class CLimTracer {
public:
    int getState() const __asm__("FUN_08efd188");
    int isEmpty() const __asm__("FUN_08efd198");
    int getPosition(int *x, int *y) const __asm__("FUN_08efd1a8");
    int isStart() const __asm__("FUN_08efd168");
    int isForward() const __asm__("FUN_08efd178");

private:
    int m_0;
};

struct SLimKindTracer : CLimTracer {
    int m_4[2];
};

struct SLimPositionTracer : CLimTracer {
    int m_4[4];
};

struct SLimStartTracer : CLimTracer {
    int m_4[3];
};

void initKindTracer(SLimKindTracer *tracer, int kind) __asm__("FUN_08f06558");
void initEmptyTracer(SLimKindTracer *tracer, int kind) __asm__("FUN_08f065b8");
void initPositionTracer(SLimPositionTracer *tracer, int kind) __asm__("FUN_08f065e8");
void initStartTracer(SLimStartTracer *tracer) __asm__("FUN_08f06520");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int convertCoordinates(int format, int longitude, int latitude, int targetFormat, int *x, int *y) __asm__("FUN_08e81000");
int readNameId(CRequestItem *item, int *id) __asm__("FUN_08e9f1c4");
int readNameText(CRequestItem *item, CGtmText *text) __asm__("FUN_08e9fd60");
int compareLitText(const char *first, const char *second, int size) __asm__("FUN_08cd0178");
int copyLitText(char *target, const char *source, int size) __asm__("FUN_08cd01ec");
int findCriterion(int kind) __asm__("FUN_0938cd78");

int toCategory(int kind, int value) __asm__("FUN_08efd464");

int CLimFilter::readListId(const char *text, int separator) const
{
    while (*text && *text != separator)
        text++;
    int id = -1;
    if (*text != '\t' || text[1] != '#' || scanText(text + 2, s_percent, &id) != 1)
        id = -1;
    return id;
}

CLimFilter &CLimFilter::operator=(const CLimFilter &other)
{
    if (&other != this) {
        m_number = other.m_number;
        m_type = other.m_type;
        m_amount = other.m_amount;
        m_state = other.m_state;
        m_isSorted = other.m_isSorted;
        m_isStart = other.m_isStart;
        m_isForward = other.m_isForward;
        m_isList = other.m_isList;
        if (m_isList) {
            m_list = other.m_list;
        } else {
            memcpy(m_entries, other.m_entries, m_amount * sizeof(SLimEntry));
            m_current = 0;
        }
    }
    return *this;
}

int CLimFilter::has(int kind) const
{
    if (m_isList) {
        SLimKindTracer tracer;
        initKindTracer(&tracer, kind);
        m_list.trace(tracer);
        return tracer.getState();
    }
    for (unsigned short i = 0; i < m_amount; i++) {
        if (kind == m_entries[i].m_kind)
            return 1;
    }
    return 0;
}

int CLimFilter::hasEmpty(int kind) const
{
    if (m_isList) {
        SLimKindTracer tracer;
        initEmptyTracer(&tracer, kind);
        m_list.trace(tracer);
        return tracer.isEmpty();
    }
    for (unsigned short i = 0; i < m_amount; i++) {
        if (kind == m_entries[i].m_kind && !m_entries[i].m_text[0])
            return 1;
    }
    return 0;
}

int CLimFilter::isListId(const char *text, int id) const
{
    int result = 0;
    int isText;
    while (isText = *text && *text != '\t', isText)
        text++;
    if (*text && text[1] == '#') {
        int number;
        result = scanText(text + 2, s_number, &number) == 1 && id == number;
    }
    return result;
}

int toCategory(int kind, int value)
{
    switch (kind - 1281) {
    case 72:
        return value - 17152;
    case 46:
        return value - 16384;
    case 74:
        return value - 1281;
    default:
        return 0;
    }
}

int CLimFilter::getPosition(int *x, int *y, int kind, int isAnyAllowed) const
{
    int result = 0;
    if (m_isList) {
        SLimPositionTracer tracer;
        initPositionTracer(&tracer, kind);
        m_list.trace(tracer);
        if (tracer.getPosition(x, y) && (isAnyAllowed || *x || *y))
            result = 1;
    } else {
        for (unsigned short i = 0; i < m_amount; i++) {
            if (m_entries[i].m_kind == kind) {
                int longitude;
                int latitude;
                if (scanText(m_entries[i].m_text, s_numbers, &longitude, &latitude) == 2) {
                    convertCoordinates(5, longitude, latitude, 3, x, y);
                    result = isAnyAllowed || *x || *y;
                }
                break;
            }
        }
    }
    return result;
}

void CLimFilter::rewind()
{
    if (m_isList)
        m_iterator = m_list.begin();
    else
        m_current = 0;
}

int CLimFilter::findText(const char *name, int size, CGtmText *text) const
{
    int result = 0;
    for (CLimIterator iterator = m_list.begin(); iterator != m_list.end(); ++iterator) {
        int kind;
        readNameId(*iterator, &kind);
        if (kind == 523) {
            readNameText(*iterator, text);
            for (const char *current = text->getText(); *current; current++) {
                if (*current == *name && !compareLitText(current, name, size)) {
                    result = 1;
                    break;
                }
            }
            break;
        }
    }
    return result;
}

int CLimFilter::findNumber(const char *name, int *number) const
{
    int result = 0;
    if (name && m_isList) {
        CGtmText text;
        int length = strlen(name);
        if (findText(name, length, &text))
            result = scanText(text.getText() + length + 1, s_number, number) == 1;
    }
    return result;
}

int CLimFilter::hasListId(int id) const
{
    int result = 0;
    if (m_isList) {
        for (CLimIterator iterator = m_list.begin(); !result && iterator != m_list.end(); ++iterator) {
            int kind = 0;
            readNameId(*iterator, &kind);
            if (kind == 4096) {
                CGtmText text;
                readNameText(*iterator, &text);
                result = isListId(text.getText(), id);
            }
        }
    } else {
        for (unsigned short i = 0; !result && i < m_amount; i++)
            result = m_entries[i].m_kind == 4096 && isListId(m_entries[i].m_text, id);
    }
    return result;
}

int CLimFilter::hasCategory() const
{
    int result = 0;
    if (m_isList) {
        for (CLimIterator iterator = m_list.begin(); iterator != m_list.end(); ++iterator) {
            int kind = 0;
            readNameId(*iterator, &kind);
            if (kind == 1280 || isCategory(kind)) {
                result = 1;
                break;
            }
        }
    } else {
        for (unsigned short i = 0; i < m_amount; i++) {
            if (m_entries[i].m_kind == 1280 || isCategory(m_entries[i].m_kind)) {
                result = 1;
                break;
            }
        }
    }
    return result;
}

void CLimFilter::updateState()
{
    int hasNoStreet = has(121);
    hasNoStreet ^= 1;
    if (has(4096)) {
        m_isSorted = 1;
        int isGroup = hasListId(16);
        if (hasNoStreet) {
            if (has(198)) {
                if (isGroup)
                    m_state = 5;
                else if (has(124))
                    m_state = 3;
                else
                    m_state = 1;
                return;
            }
            if (has(124)) {
                m_state = 2;
                return;
            }
        }
        m_state = isGroup ? 4 : 1;
    } else if (m_amount > 1 && hasCategory() && hasNoStreet) {
        if (has(198))
            m_state = 3;
        else if (has(124) && !has(2))
            m_state = 2;
    }
}

void CLimFilter::setList(const int *list, unsigned number, int type)
{
    m_number = number;
    m_type = type;
    m_amount = 0;
    if (m_list.read((const char *)(list + 1), *list)) {
        m_isStart = 0;
        m_isSorted = 0;
        m_isForward = 1;
        m_state = 0;
        m_isList = 1;
        m_amount = m_list.getCount();
        SLimStartTracer tracer;
        initStartTracer(&tracer);
        m_list.trace(tracer);
        m_isStart = tracer.isStart();
        m_isForward = tracer.isForward();
        updateState();
    }
}

int CLimFilter::getText(int kind, char *text, int size) const
{
    int result = 0;
    if (m_isList) {
        for (CLimIterator iterator = m_list.begin(); iterator != m_list.end(); ++iterator) {
            int current = 0;
            readNameId(*iterator, &current);
            if (current == kind) {
                if (text) {
                    CGtmText name;
                    readNameText(*iterator, &name);
                    copyLitText(text, name.getText(), size);
                    result = 1;
                }
                break;
            }
        }
    } else {
        for (short i = m_amount - 1; i >= 0; i--) {
            if (kind == m_entries[i].m_kind) {
                if (text) {
                    copyLitText(text, m_entries[i].m_text, size);
                    result = 1;
                }
                break;
            }
        }
    }
    return result;
}

int CLimFilter::next(int *kind, char *text, int size)
{
    int result = 0;
    *kind = 0;
    if (m_isList) {
        if (m_iterator != m_list.end()) {
            readNameId(*m_iterator, kind);
            if (*kind >= 17 && *kind <= 97) {
                int index = findCriterion(*kind);
                *kind = index == -1 ? 1280 : index + 1281;
            }
            int isWanted = text && size;
            if (isWanted) {
                CGtmText name;
                readNameText(*m_iterator, &name);
                copyLitText(text, name.getText(), size);
            }
            result = 1;
            ++m_iterator;
        }
    } else if (m_current < m_amount) {
        *kind = m_entries[m_current].m_kind;
        int isWanted = text && size;
        if (isWanted)
            copyLitText(text, m_entries[m_current].m_text, size);
        result = 1;
        m_current++;
    }
    return result;
}

int CLimFilter::getLastKind() const
{
    int kind = 0;
    if (m_isList) {
        int count = m_list.getCount();
        if (count > 0) {
            CRequestItem *item = m_list.getItem(count - 1);
            if (item)
                readNameId(item, &kind);
        }
    } else if (m_amount) {
        kind = m_entries[m_amount - 1].m_kind;
    }
    return kind;
}

CLimFilter::CLimFilter()
    : m_iterator(m_list.end())
{
    reset();
}

int CLimFilter::readName(char *name, int size, unsigned index) const
{
    int result = 0;
    unsigned short amount = 0;
    if (m_isList) {
        for (CLimIterator iterator = m_list.begin(); iterator != m_list.end(); ++iterator) {
            int kind;
            readNameId(*iterator, &kind);
            int category = kind;
            if (isCategory(category)) {
                if (amount == index) {
                    if (category >= 17 && category <= 97) {
                        int criterion = findCriterion(category);
                        kind = criterion == -1 ? 1280 : criterion + 1281;
                    }
                    result = kind;
                    if ((name && size) != 0) {
                        CGtmText text;
                        readNameText(*iterator, &text);
                        copyLitText(name, text.getText(), size);
                    }
                    break;
                }
                amount++;
            }
        }
    } else {
        const SLimEntry *entry = m_entries;
        for (unsigned short i = 0; (i < m_amount && !result) != 0; i++, entry++) {
            int kind = entry->m_kind;
            if (((kind > 1280 && kind < 4096) || (kind >= 0x4000 && kind < 0x5000)) != 0) {
                if (amount == index) {
                    result = m_entries[i].m_kind;
                    copyLitText(name, entry->m_text, size);
                }
                amount++;
            }
        }
    }
    return result;
}
