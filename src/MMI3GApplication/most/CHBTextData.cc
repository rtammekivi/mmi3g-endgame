/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc _ZN14CHBMMIDataBaseC2Ev=0x0805ebc4 _ZN11CHBTextDataC1Ev=0x0805f080 */
typedef __SIZE_TYPE__ size_t;

extern "C" void *memcpy(void *to, const void *from, size_t size);
extern "C" void *memset(void *to, int value, size_t size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char textDataFile[] __asm__("s_093d2b58");

char *hbTextAlloc(size_t size) __asm__("FUN_0805e5e0");
char *hbTextRealloc(char *text, size_t size) __asm__("FUN_0805e680");
unsigned hbTextLength(const char *text) __asm__("FUN_0805efc0");

class CHBSharedData {
public:
    const char *lock(int offset, unsigned *size) __asm__("FUN_08084eb8");
    void unlock() __asm__("FUN_08084fe0");
};

class CHBMMIDataBase {
public:
    CHBMMIDataBase();

    int m_0[4];
};

class CHBTextData : public CHBMMIDataBase {
public:
    CHBTextData();
    void setLength(char *text, unsigned size) __asm__("FUN_0805ef7c");
    void set(const char *text) __asm__("FUN_0805efe8");
    void fetch() __asm__("FUN_0805f0ac");
    void set(int id, const char *text) __asm__("FUN_0805f1a0");

private:
    char *m_text;
    unsigned short m_length;
    int m_shared;
    int m_valid;
    CHBSharedData m_data;
};

char *hbTextAllocCleared(size_t size) __asm__("FUN_0805edd0");

char *hbTextAllocCleared(size_t size)
{
    char *text = hbTextAlloc(size);
    if (text == 0)
        hbAssertFailed(913, textDataFile);
    memset(text, 0, size);
    return text;
}

void CHBTextData::setLength(char *text, unsigned size)
{
    if (size > 0xffff)
        hbAssertFailed(57, textDataFile);
    m_length = size == 0 ? 0 : size - 1;
}

unsigned hbTextLength(const char *text)
{
    if (text == 0)
        return 0;
    const char *end = text;
    while (*end)
        end++;
    return end - text;
}

void CHBTextData::set(const char *text)
{
    unsigned length = hbTextLength(text);
    if (length > 0xffff)
        hbAssertFailed(89, textDataFile);
    m_length = length;
    m_shared = 0;
    if (m_length) {
        m_text = hbTextRealloc(m_text, length + 1);
        memcpy(m_text, text, length + 1);
    } else {
        if (m_text == 0)
            hbAssertFailed(100, textDataFile);
        if (m_text)
            *m_text = 0;
    }
}

CHBTextData::CHBTextData()
{
    m_valid = 0;
    m_length = 0;
    m_shared = 1;
    m_text = 0;
}

void CHBTextData::fetch()
{
    if (m_shared && m_text) {
        m_shared = 0;
        unsigned size = 0;
        const char *data = m_data.lock((int)m_text, &size);
        if (data) {
            if (size > 0xffff)
                hbAssertFailed(167, textDataFile);
            m_length = size - 1;
            m_text = hbTextRealloc(m_text, size);
            memcpy(m_text, data, size);
        } else {
            *m_text = 0;
        }
        m_data.unlock();
    } else if (m_text == 0) {
        m_text = hbTextAlloc(1);
        if (m_text == 0)
            hbAssertFailed(184, textDataFile);
        if (m_text)
            *m_text = 0;
    }
}

void CHBTextData::set(int id, const char *text)
{
    const char *source = 0;
    m_shared = 0;
    m_length = 0;
    if (text) {
        m_valid = 1;
        source = text;
        m_length = hbTextLength(text);
    }
    m_text = hbTextRealloc(m_text, m_length + 1);
    if (source)
        memcpy(m_text, source, m_length + 1);
    else if (m_text)
        *m_text = 0;
}
