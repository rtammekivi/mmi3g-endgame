/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-builtin-strlen -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc strncpy=0x0804b1ac strlen=0x0804cc08 snprintf=0x080492f0 */
#pragma interface

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
unsigned strlen(const char *text);
int snprintf(char *text, unsigned size, const char *format, ...);
}

extern const char g_messageStart[] __asm__("s_09a1c980");
extern const char g_plainFormat[] __asm__("s_09a1c984");
extern const char g_messageFormat[] __asm__("s_09a1c988");
extern const char g_messageTextFormat[] __asm__("s_09a1c990");

struct SSensorTelegram {
    enum { MaximumSize = 436, HeadSize = 4, TextSize = 260 };

    enum { NamedText = 4, PlainText = 5 };

    int m_kind;
    union {
        char m_data[432];
        struct {
            unsigned short m_identifier;
            char m_text[430];
        };
    };
};

class CBitWriter {
public:
    void begin(char *buffer, int size) __asm__("FUN_08e7d544");
    void put(unsigned value, int amount) __asm__("FUN_08e7d578");
    const char *finish() __asm__("FUN_08e7d614");

private:
    int m_0[6];
};

class CBitReader {
public:
    void begin(const char *buffer) __asm__("FUN_08e7deb4");
    int get(int amount) __asm__("FUN_09383684");
    int hasMore() __asm__("FUN_09383674");

private:
    int m_0[5];
};

class CSentenceReader {
public:
    int hasWord(const char *word) __asm__("FUN_08e7de38");
    const char *getRest() const __asm__("FUN_08e7d968");
    void skipField() __asm__("FUN_08e7d9f4");
};

int getSensorTelegramSize(const SSensorTelegram *telegram, int size) __asm__("FUN_09383dcc");
void swapSensorTelegram(SSensorTelegram *telegram) __asm__("FUN_093836ac");
int escapeText(char *text) __asm__("FUN_08e7d760");
int unescapeText(const char *text, char *target, int size) __asm__("FUN_08e7e0e4");

class CSensorTelegramText {
public:
    virtual void write(const char *format, ...);

    int decode(CSentenceReader *reader, SSensorTelegram *telegram, int *size) __asm__("FUN_09383c60");
    void encode(const SSensorTelegram *source, int size) __asm__("FUN_09383e84");
};

int CSensorTelegramText::decode(CSentenceReader *reader, SSensorTelegram *telegram, int *size)
{
    enum { BufferSize = 500, KindBits = 7, IdentifierBits = 16, CharacterBits = 8, SizeLimit = 431 };

    if (!reader->hasWord(g_messageStart))
        return 0;
    char buffer[BufferSize];
    CBitReader bits;
    memset(telegram, 0, sizeof *telegram);
    unescapeText(reader->getRest(), buffer, BufferSize);
    bits.begin(buffer);
    telegram->m_kind = bits.get(KindBits);
    *size = SSensorTelegram::HeadSize;
    if (telegram->m_kind == SSensorTelegram::NamedText) {
        char *text = telegram->m_data;
        *(unsigned short *)text = bits.get(IdentifierBits);
        text += sizeof telegram->m_identifier;
        reader->skipField();
        strncpy(text, reader->getRest(), SSensorTelegram::TextSize);
        telegram->m_text[SSensorTelegram::TextSize - 1] = 0;
        swapSensorTelegram(telegram);
        *size += sizeof telegram->m_identifier;
        *size += strlen(text) + 1;
        return 1;
    } else if (telegram->m_kind == SSensorTelegram::PlainText) {
        reader->skipField();
        strncpy(telegram->m_data, reader->getRest(), SSensorTelegram::TextSize);
        telegram->m_data[SSensorTelegram::TextSize - 1] = 0;
        *size += strlen(telegram->m_data) + 1;
        return 1;
    } else {
        char *target = telegram->m_data;
        while (bits.hasMore() && *size <= SizeLimit) {
            *target++ = bits.get(CharacterBits);
            ++*size;
        }
        swapSensorTelegram(telegram);
    }
    return 1;
}

void CSensorTelegramText::encode(const SSensorTelegram *source, int size)
{
    enum { BufferSize = 508, KindBits = 7, CharacterBits = 8 };

    SSensorTelegram telegram;
    char buffer[BufferSize];
    CBitWriter bits;
    char text[BufferSize];
    if (!size) {
        size = getSensorTelegramSize(source, SSensorTelegram::MaximumSize);
        if (!size)
            return;
    }
    memcpy(&telegram, source, size);
    swapSensorTelegram(&telegram);
    SSensorTelegram *message = &telegram;
    int amount;
    bits.begin(buffer, BufferSize);
    bits.put(telegram.m_kind, KindBits);
    if (telegram.m_kind == SSensorTelegram::NamedText)
        amount = sizeof telegram.m_identifier;
    else if (telegram.m_kind != SSensorTelegram::PlainText)
        amount = size - SSensorTelegram::HeadSize;
    else
        amount = 0;
    const char *data = message->m_data;
    for (int i = 0; i < amount; i++)
        bits.put((unsigned char)data[i], CharacterBits);
    const char *coded = bits.finish();
    if (coded) {
        switch (message->m_kind) {
        default:
            snprintf(text, BufferSize, g_plainFormat, coded);
            escapeText(text);
            write(g_messageFormat, text);
            break;
        case SSensorTelegram::NamedText:
            write(g_messageTextFormat, coded, message->m_text);
            break;
        case SSensorTelegram::PlainText:
            write(g_messageTextFormat, coded, data);
            break;
        }
    }
}
