/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc _ZN12CNavTextListD2Ev=0x08e9e1e4 _ZN12CNavTextListD1Ev=0x08e9e51c _ZN12CNavTextListD0Ev=0x08e9e560 _ZTV12CNavTextList=0x0987eef4 _ZN12CNavTextItemC1EPKcj=0x08e9e108 _ZN12CNavTextItemD1Ev=0x08e9e140 _ZdlPv=0x0807e414 */
#pragma interface
#include "CMostBuffer.h"
#include "MOSTStream.h"

class CNavTextItem {
public:
    CNavTextItem();
    CNavTextItem(const char *data, unsigned int size);
    virtual ~CNavTextItem();

    const unsigned char *getData() const __asm__("FUN_08e9e1c2");
    unsigned int getSize() const __asm__("FUN_08e9e1d2");

private:
    unsigned int m_size;
    const char *m_data;
};

class CNavTextList {
public:
    enum { MAX_ITEMS = 40 };

    CNavTextList();
    virtual ~CNavTextList();

    void clear() __asm__("FUN_08e9e364");
    void add(const CNavTextItem &item) __asm__("FUN_08e9e5ac");
    unsigned int size() const __asm__("FUN_08e9e338");
    int isFull() const __asm__("FUN_08e9e3d4");
    unsigned int getMaximum() const __asm__("FUN_08e9e440");
    const CNavTextItem *at(unsigned int index) const __asm__("FUN_08e9e450");

private:
    CNavTextItem m_items[MAX_ITEMS];
    unsigned int m_count;
};

class CNavTextWriter {
public:
    CNavTextWriter();

    void clear() __asm__("FUN_08e9e37c");
    int get(unsigned int index, int *id, const char **text) __asm__("FUN_08e9e468");
    void append(unsigned int start) __asm__("FUN_08e9e5e8");
    int add(int id, const char *text) __asm__("FUN_08e9e688");
    unsigned int read(const unsigned char *data, unsigned int size) __asm__("FUN_08e9e76c");

private:
    int m_0;
    CMostBuffer m_buffer;
    CNavTextList m_items;
    unsigned int m_position;
};

extern "C" void *memset(void *target, int value, unsigned int size);
int isIndexValid(unsigned int index, unsigned int count) __asm__("FUN_08229f28");
int writeSignedShort(char *buffer, unsigned int size, unsigned int *position, int value) __asm__("FUN_08e9d47c");
int writeEncodedText(char *buffer, unsigned int size, unsigned int *position, const char *text) __asm__("FUN_08e9d9a8");
int readText(const unsigned char *buffer, unsigned int size, const unsigned char **position, const char **text) __asm__("FUN_08e9e020");

CNavTextList::~CNavTextList()
{
}

void CNavTextWriter::clear()
{
    memset(m_buffer.getData(), 0, m_buffer.getSize());
    m_position = 4;
    m_items.clear();
}

int CNavTextWriter::get(unsigned int index, int *id, const char **text)
{
    if (!isIndexValid(index, m_items.getMaximum()))
        return 0;
    const CNavTextItem *item = m_items.at(index);
    const unsigned char *data = item->getData();
    const unsigned char *position = data;
    unsigned int size = item->getSize();
    bool result = true;
    result = result && readEnum(data, size, &position, id);
    result = result && readText(data, item->getSize(), &position, text);
    return result;
}

void CNavTextWriter::append(unsigned int start)
{
    unsigned int position = 0;
    m_items.add(CNavTextItem(m_buffer.getData() + start, m_position - start));
    writeInt(m_buffer.getData(), m_buffer.getSize(), &position, m_items.size());
}

int CNavTextWriter::add(int id, const char *text)
{
    bool result = false;
    unsigned int start = m_position;
    if (m_items.isFull() != 1) {
        result = true;
        result = result && writeSignedShort(m_buffer.getData(), m_buffer.getSize(), &m_position, id);
        result = result && writeEncodedText(m_buffer.getData(), m_buffer.getSize(), &m_position, text);
        if (result)
            append(start);
        else
            m_position = start;
    }
    return result;
}

unsigned int CNavTextWriter::read(const unsigned char *data, unsigned int size)
{
    unsigned int result = 0;
    if (size <= m_buffer.getSize()) {
        unsigned int count = 0;
        const unsigned char *position = data;
        bool isRead = true;
        isRead = isRead && readInt(data, size, &position, &count);
        for (unsigned int i = 0; i < count; i++) {
            int id;
            const char *text;
            isRead = isRead && readEnum(data, size, &position, &id);
            isRead = isRead && readText(data, size, &position, &text);
            isRead = isRead && add(id, text);
        }
        result = position - data;
    }
    return result;
}
