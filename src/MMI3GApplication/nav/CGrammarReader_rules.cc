/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN17CGrammarNameArrayD1Ev=0x0804d4b0 _ZN17CGrammarNameArrayD2Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEC2Ei=0x0806c468 _ZN16CGrammarNameListC1Ev=0x080642b0 _ZN14CGrammarHeaderC1Ev=0x08e5b834 _ZN14CGrammarHeaderD1Ev=0x08e5b87c */
#pragma interface
#include "CHBString.h"

template <class T> class CHBList {
public:
    CHBList(int capacity);
    void clear();
    void append(const T &value);

protected:
    CHBList() {}

    int m_0[4];
};

class CGrammarNameArray : public CHBList<CHBString> {
public:
    CGrammarNameArray() {}
    CGrammarNameArray(int capacity) : CHBList<CHBString>(capacity) {}
    ~CGrammarNameArray();
};

class CGrammarNameList : public CGrammarNameArray {
public:
    CGrammarNameList();
    ~CGrammarNameList() {}
};

class CGrammarHeader {
public:
    CGrammarHeader();
    ~CGrammarHeader();

private:
    int m_0[6];
};

class IGrammarRules {
public:
    virtual void begin(const CGrammarHeader &header);
    virtual void setSectionCount(unsigned count);
    virtual void addSection(const CHBString &name, const CHBList<CHBString> &values);
    virtual void endSections();
    virtual void beginRule();
    virtual void endRule();
    virtual void setNames(const CHBList<CHBString> &names);
    virtual void beginPhrase();
    virtual void endPhrase();
    virtual void beginAlternatives();
    virtual void setComment(const CHBString &comment);
    virtual void setLevel(unsigned char level);
    virtual void endAlternatives();
    virtual void addWord(const CHBString &word, const CHBString &name);
    virtual void addVariable(const CHBString &variable, const CHBString &name);
    virtual void addAny(const CHBString &name);
    virtual void addNumber(const CHBString &name);
    virtual void addNone(const CHBString &name);
    virtual void addRest(const CHBString &name);
    virtual void addPhrase(const CHBList<CHBString> &words);
    virtual void addChoice(const CHBList<CHBString> &words);
    virtual void addList(unsigned char kind, const CHBList<CHBString> &words, const CHBString &name);
    virtual void end();
};

class CGrammarStream;

int readRest(CGrammarStream *from, CGrammarStream *to) __asm__("FUN_0807daf4");
int readHeader(CGrammarStream *stream, CGrammarHeader &header) __asm__("FUN_08e5cd34");

inline int isTextTerminal(unsigned kind)
{
    switch (kind) {
    case 16:
    case 18:
        return 1;
    }
    return 0;
}

class CGrammarReader {
public:
    int read() __asm__("FUN_08e5d8b0");

private:
    void readVersion() __asm__("FUN_08e5cdb4");
    int readTerminal(const CHBString &name) __asm__("FUN_08e5d038");
    int skipTexts(int count) __asm__("FUN_08e5d190");
    int readNames(CHBList<CHBString> &names) __asm__("FUN_08e5d224");
    int readPhrase() __asm__("FUN_08e5d2c0");
    int readChoice() __asm__("FUN_08e5d380");
    int readList(const CHBString &name) __asm__("FUN_08e5d440");
    int readRules() __asm__("FUN_08e5d518");
    int readSections() __asm__("FUN_08e5d7a0");

    int readInt(CGrammarStream *stream, unsigned &value) __asm__("FUN_08e5cd74");
    int readByte(CGrammarStream *stream, unsigned char &value) __asm__("FUN_08e5ce70");
    int readText(CGrammarStream *stream, CHBString &text) __asm__("FUN_08e5ce54");
    void readText(unsigned length, CHBString &text) __asm__("FUN_08e5d004");
    void skipText(unsigned length, CHBString text) __asm__("FUN_08e5d15c");
    int hasVersion(int version) __asm__("FUN_08e5cd92");
    void readBodyText(CHBString &text)
    {
        unsigned length;
        readInt(body(), length);
        readText(length, text);
    }
    CGrammarStream *body() { return (CGrammarStream *)m_body; }

    CGrammarStream *m_file;
    int m_error;
    unsigned m_version;
    unsigned m_textCount;
    int m_body[25];
    IGrammarRules *m_rules;
};

void CGrammarReader::readVersion()
{
    int ok = 0;
    if (readInt(m_file, m_version))
        ok = 1;
    int isRead = ok;
    if (hasVersion(-1)) {
        CGrammarHeader header;
        isRead = 0;
        readHeader(m_file, header);
        m_rules->begin(header);
        if (ok && readInt(m_file, m_textCount))
            isRead = 1;
    } else
        m_textCount = m_version;
    if (!isRead)
        m_textCount = 0;
}

int CGrammarReader::readTerminal(const CHBString &name)
{
    unsigned char kind = 0;
    unsigned length = 0;
    CHBString text;
    const CHBString &word = text;
    int ok = 1;
    readByte(body(), kind);
    if (isTextTerminal(kind)) {
        readInt(body(), length);
        readText(length, text);
    }
    switch (kind) {
    case 16:
        m_rules->addVariable(word, name);
        break;
    case 18:
        m_rules->addWord(word, name);
        break;
    case 19:
        m_rules->addAny(name);
        break;
    case 20:
        m_rules->addNumber(name);
        break;
    case 21:
        m_rules->addNone(name);
        break;
    case 22:
        m_rules->addRest(name);
        break;
    default:
        ok = 0;
        break;
    }
    return ok;
}

int CGrammarReader::skipTexts(int count)
{
    CHBString text;
    unsigned length;
    while (count != 0) {
        if (readInt(m_file, length)) {
            if (!readText(m_file, text))
                break;
            skipText(length, text);
        }
        count--;
    }
    return count == 0;
}

int CGrammarReader::readNames(CHBList<CHBString> &names)
{
    CHBString name;
    unsigned count = 0;
    names.clear();
    readInt(body(), count);
    for (unsigned i = 0; i < count; i++) {
        readBodyText(name);
        names.append(name);
    }
    return 1;
}

int CGrammarReader::readPhrase()
{
    unsigned char count;
    CHBString word;
    CGrammarNameList words;
    readByte(body(), count);
    for (int i = 0; i < count; i++) {
        readBodyText(word);
        words.append(word);
    }
    m_rules->addChoice(words);
    return 1;
}

int CGrammarReader::readChoice()
{
    unsigned char count;
    CHBString word;
    CGrammarNameList words;
    readByte(body(), count);
    for (int i = 0; i < count; i++) {
        readBodyText(word);
        words.append(word);
    }
    m_rules->addPhrase(words);
    return 1;
}

int CGrammarReader::readList(const CHBString &name)
{
    unsigned count = 0;
    unsigned char kind = 0;
    CHBString word;
    CGrammarNameList words;
    readByte(body(), kind);
    readInt(body(), count);
    for (unsigned i = 0; i < count; i++) {
        readBodyText(word);
        words.append(word);
    }
    m_rules->addList(kind, words, name);
    return 1;
}

int CGrammarReader::readRules()
{
    unsigned char tag = 0;
    CHBString text;
    unsigned length;
    int ok = 1;
    readRest(m_file, body());
    while (readByte(body(), tag) && ok) {
        switch (tag) {
        case 1:
            m_rules->beginRule();
            break;
        case 2:
            m_rules->endRule();
            break;
        case 3: {
            CGrammarNameArray names(1);
            if (hasVersion(-2)) {
                int isRead = 0;
                if (ok && readNames(names))
                    isRead = 1;
                ok = isRead;
            }
            m_rules->setNames(names);
            break;
        }
        case 4:
            m_rules->beginPhrase();
            break;
        case 5:
            m_rules->endPhrase();
            break;
        case 6:
            m_rules->beginAlternatives();
            break;
        case 7: {
            readInt(body(), length);
            readText(length, text);
            m_rules->setComment(text);
            break;
        }
        case 8: {
            unsigned char level = 0;
            readByte(body(), level);
            m_rules->setLevel(level);
            break;
        }
        case 9:
            m_rules->endAlternatives();
            break;
        case 10:
            ok = readTerminal(CHBString());
            break;
        case 11: {
            readInt(body(), length);
            readText(length, text);
            ok = readTerminal(text);
            break;
        }
        case 12:
            ok = readList(CHBString());
            break;
        case 13: {
            readInt(body(), length);
            readText(length, text);
            ok = readList(text);
            break;
        }
        case 24:
            ok = readChoice();
            break;
        case 14:
            ok = readPhrase();
            break;
        default:
            ok = 0;
            break;
        }
    }
    return ok;
}

int CGrammarReader::readSections()
{
    unsigned count = 0;
    CHBString name;
    CHBString value;
    CHBString text;
    unsigned nameLength = 0;
    unsigned length = 0;
    CGrammarNameArray values(20);
    readInt(m_file, count);
    m_rules->setSectionCount(count);
    while (readInt(m_file, nameLength)) {
        if (nameLength == 0)
            break;
        readText(nameLength, name);
        values.clear();
        while (readInt(m_file, length)) {
            if (length == 0)
                break;
            readText(length, value);
            values.append(value);
        }
        m_rules->addSection(name, values);
    }
    m_rules->endSections();
    return 1;
}

int CGrammarReader::read()
{
    if (m_error)
        return 0;
    readVersion();
    int ok = skipTexts(m_textCount) && readSections();
    ok = ok && readRules();
    if (!ok)
        m_rules->end();
    return ok;
}
