/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: strncat=0x0804b52c strlen=0x0804cc08 */
#pragma interface

extern "C" char *strncat(char *dst, const char *src, unsigned n);
extern "C" unsigned strlen(const char *text);

extern const char tokenDelimiters[] __asm__("s_0986f624");

bool copyToken(const char *text, const char *delimiters, char *buffer, unsigned size, unsigned &length) __asm__("FUN_08e7d04c");
int isSpaceCharacter(const void *text, int character) __asm__("FUN_08e7ccb8");

class CShortText {
public:
    virtual ~CShortText();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void clear();
    virtual int getLast() const __asm__("FUN_08e7cc98");
    CShortText &assign(const char *text) __asm__("FUN_08e7cb70");
    bool append(char character) __asm__("FUN_08e7cbf0");
    bool append(const char *text, unsigned length) __asm__("FUN_08e7cdec");
    int getAt(unsigned index) const __asm__("FUN_08e7cc78");
    void removeLast() __asm__("FUN_08e7cd58");
    void trimLeft() __asm__("FUN_08e7cce0");
    void trimRight() __asm__("FUN_08e7cd80");
    void truncate(unsigned length) __asm__("FUN_08e7cdc8");
    bool readToken(const char *text) __asm__("FUN_08e7d0c8");

private:
    char m_text[256];
    unsigned m_length;
};

CShortText &CShortText::assign(const char *text)
{
    if (!text) {
        clear();
        return *this;
    }
    clear();
    strncat(m_text, text, 255);
    m_length = strlen(m_text);
    return *this;
}

bool CShortText::append(char character)
{
    if (m_length == 255)
        return false;
    m_text[m_length] = character;
    m_text[m_length + 1] = 0;
    m_length++;
    return true;
}

int CShortText::getAt(unsigned index) const
{
    if (index >= m_length)
        return 0;
    return m_text[index];
}

int CShortText::getLast() const
{
    if (m_length == 0)
        return 0;
    return m_text[m_length - 1];
}

void CShortText::removeLast()
{
    if (m_length != 0)
    {
        m_text[m_length - 1] = 0;
        m_length--;
    }
}

void CShortText::trimRight()
{
    bool isDone = false;
    do {
        if (isSpaceCharacter(this, getLast()))
            removeLast();
        else
            isDone = true;
    } while (!isDone);
}

void CShortText::truncate(unsigned length)
{
    if (length < m_length) {
        m_text[length] = 0;
        m_length = length;
    }
}

bool CShortText::append(const char *text, unsigned length)
{
    if (text && 255 - m_length > length) {
        while (length--)
            m_text[m_length++] = *text++;
        m_text[m_length + 1] = 0;
        return true;
    }
    return false;
}

bool CShortText::readToken(const char *text)
{
    if (!text)
        return false;
    return copyToken(text, tokenDelimiters, m_text, 256, m_length);
}

void CShortText::trimLeft()
{
    if (!m_length)
        return;
    const char *text = m_text;
    unsigned amount = 0;
    while (isSpaceCharacter(this, *text)) {
        amount++;
        text++;
    }
    if (amount) {
        unsigned length = m_length;
        for (unsigned i = amount, target = 0; i < length; i++, target++)
            m_text[target] = m_text[i];
        m_text[length - amount] = 0;
        m_length = length - amount;
    }
}
