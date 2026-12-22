/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CMessageWriterC1EPcj=0x08e9ce18 _ZN14CMessageWriterD1Ev=0x08e9cdc8 _ZN11CTextWriterC1EPcj=0x08e9cc34 _ZN11CTextWriterD1Ev=0x08e9cbd2 */
#pragma interface
#include "rgTrace.h"

class CTextWriter {
public:
    CTextWriter(char *data, unsigned int size);
    ~CTextWriter();

    void clear() __asm__("FUN_08e9cbf0");

    int m_0[4];
};

class CMessageWriter {
public:
    CMessageWriter(char *data, unsigned int size);
    ~CMessageWriter();

    unsigned int size() __asm__("FUN_082bc820");
    int addCount(unsigned short count) __asm__("FUN_08e9ced0");
    int addNumber(unsigned short number) __asm__("FUN_08e9cf14");
    int addSize(int size) __asm__("FUN_08e9cf9c");
    int addPartCount(int count) __asm__("FUN_08e9cf58");
    int addText(const CTextWriter &text) __asm__("FUN_08e9cfe0");
    int addDistance(int distance) __asm__("FUN_08e9d17c");
    int addSymbols(const void *symbols) __asm__("FUN_08e9d0d4");
    int setCount(unsigned int position, unsigned short count) __asm__("FUN_08e9ce88");
    int setSize(unsigned int position, unsigned int size) __asm__("FUN_08e9ce40");

    int m_0[3];
};

struct SListMessage {
    int m_0;
    int m_id;
    int m_8;
    unsigned int m_size;
    char m_data[2048];
};

class CManeuverItem {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual void prepare() = 0;

    int number() __asm__("FUN_082bc7e6");
    void write(CTextWriter &text) __asm__("FUN_082bd5e0");
    const void *distance() __asm__("FUN_082bc7f8");
    const void *symbols() __asm__("FUN_082bc80c");
};

class CManeuverItems {
public:
    CManeuverItem *at(unsigned int index) __asm__("FUN_082bc89c");

    char m_0[14180];
    unsigned int m_count;
};

class CManeuverOptions {
public:
    int has(int option) __asm__("FUN_082bca26");

    int m_options;
};

class CManeuverListSender {
public:
    void send() __asm__("FUN_082bca3c");

    int m_0;
    CManeuverItems m_items;
    char m_14188[328];
    CManeuverOptions m_options;
};

extern const char s_sent[] __asm__("s_09466ae0");

int distanceValue(const void *distance) __asm__("FUN_082bc7d4");
int sendMessage(int *result, const SListMessage *message) __asm__("FUN_082d1ed0");

void CManeuverListSender::send()
{
    unsigned int i;
    for (i = 0; i < m_items.m_count; i++)
        m_items.at(i)->prepare();
    SListMessage message;
    message.m_id = 235;
    message.m_0 = 0;
    message.m_8 = 0;
    CMessageWriter writer(message.m_data, sizeof(message.m_data));
    char textData[256];
    CTextWriter text(textData, sizeof(textData));
    unsigned int countPosition = writer.size();
    writer.addCount(m_items.m_count);
    unsigned int count = 0;
    for (i = 0; i < m_items.m_count; i++) {
        CManeuverItem *item = m_items.at(i);
        if (!writer.addNumber(item->number()))
            break;
        unsigned int sizePosition = writer.size();
        if (!writer.addSize(0))
            break;
        unsigned int start = writer.size();
        if (!writer.addPartCount(0))
            break;
        unsigned short partCount = 0;
        if (m_options.has(1)) {
            text.clear();
            item->write(text);
            if (!writer.addText(text))
                break;
            partCount = 1;
        }
        if (m_options.has(2)) {
            if (!writer.addDistance(distanceValue(item->distance())))
                break;
            partCount++;
        }
        if (m_options.has(4)) {
            if (!writer.addSymbols(item->symbols()))
                break;
            partCount++;
        }
        unsigned int end = writer.size();
        if (!writer.setCount(start, partCount))
            break;
        if (end > start && !writer.setSize(sizePosition, end - start))
            break;
        count++;
    }
    if (count != m_items.m_count)
        writer.setCount(countPosition, count);
    message.m_size = writer.size();
    rgTrace(&traceInfo, s_sent, message.m_size, count);
    int result;
    sendMessage(&result, &message);
}
