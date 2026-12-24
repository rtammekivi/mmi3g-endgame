/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-strlen -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 */
#pragma interface

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
unsigned strlen(const char *text);
}

struct SLimDescription {
    unsigned short m_size;
    unsigned short m_previousSize;
    char m_kind;
    char m_5;
    unsigned short m_value;
    int m_8;
    char m_text[1];
};

class CLimDescriptions {
public:
    void init(char *data, unsigned short size) __asm__("FUN_0938c02e");
    int add(const char *text, unsigned short value, char kind, int isEmptyAllowed) __asm__("FUN_0938c050");
    char *reserve(unsigned short *space) __asm__("FUN_0938c114");
    int commit(int length, unsigned short value, char kind) __asm__("FUN_0938c154");
    void set(const int *data) __asm__("FUN_0938c1d8");
    const char *next() __asm__("FUN_0938c200");

private:
    enum { Rounding = 3, SizeMask = 0xfffc };

    unsigned getEntrySize(unsigned short length) const { return length + m_headSize + Rounding & SizeMask; }

    unsigned m_headSize;
    unsigned short m_space;
    unsigned short m_previousSize;
    int m_amount;
    SLimDescription *m_target;
    const SLimDescription *m_source;
    int m_index;
};

void CLimDescriptions::init(char *data, unsigned short size)
{
    m_target = (SLimDescription *)data;
    m_source = 0;
    m_space = size;
    m_previousSize = 0;
    m_amount = 0;
}

static inline int isSet(int flag)
{
    return flag;
}

int CLimDescriptions::add(const char *text, unsigned short value, char kind, int isEmptyAllowed)
{
    int isAdded = 0;
    int isGiven = m_target && text;
    if (isGiven && (*text || isSet(isEmptyAllowed))) {
        unsigned short length = strlen(text) + 1;
        unsigned size = getEntrySize(length);
        if (m_space >= size) {
            memcpy(m_target->m_text, text, length);
            m_target->m_size = size;
            m_target->m_previousSize = m_previousSize;
            m_target->m_kind = kind;
            m_target->m_value = value;
            m_target->m_8 = 0;
            m_target->m_5 = 0;
            isAdded = 1;
            m_previousSize = size;
            m_target = (SLimDescription *)((char *)m_target + size);
            m_amount++;
            m_space -= size;
        }
    }
    return isAdded;
}

char *CLimDescriptions::reserve(unsigned short *space)
{
    if (m_target)
        *space = m_headSize < m_space ? m_space - m_headSize : 0;
    else
        *space = 0;
    if (*space && m_target)
        return m_target->m_text;
    return 0;
}

int CLimDescriptions::commit(int length, unsigned short value, char kind)
{
    int isAdded = 0;
    if (m_target) {
        unsigned short textSize = length + 1;
        unsigned size = getEntrySize(textSize);
        if (m_space >= size) {
            *(length + m_target->m_text) = 0;
            m_target->m_size = size;
            m_target->m_previousSize = m_previousSize;
            m_target->m_kind = kind;
            m_target->m_value = value;
            m_target->m_8 = 0;
            m_target->m_5 = 0;
            isAdded = 1;
            m_previousSize = size;
            m_target = (SLimDescription *)((char *)m_target + size);
            m_amount++;
            m_space -= size;
        }
    }
    return isAdded;
}

void CLimDescriptions::set(const int *data)
{
    m_source = (const SLimDescription *)(data + 2);
    m_target = 0;
    m_amount = data[0];
    m_index = 0;
    m_space = 0;
    m_previousSize = 0;
}

const char *CLimDescriptions::next()
{
    const char *text = 0;
    if (m_source && m_index < m_amount) {
        text = m_source->m_text;
        m_source = (const SLimDescription *)((const char *)m_source + m_source->m_size);
        m_index++;
    }
    return text;
}
