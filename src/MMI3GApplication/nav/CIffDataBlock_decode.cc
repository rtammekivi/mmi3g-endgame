/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "CSensorPhalanx.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);

extern const char g_illegalSize[] __asm__("s_09a1c1e0");
extern const char g_illegalHead[] __asm__("s_09a1c218");
extern const char g_illegalChecksum[] __asm__("s_09a1c24c");
extern const char g_blockSize[] __asm__("s_09a1c280");
extern const char g_alignment[] __asm__("s_09a1c2c8");
extern const char g_illegalLength[] __asm__("s_09a1c2f4");
extern const char g_addAlignment[] __asm__("s_09a1c334");

struct SIffField {
    unsigned short m_kind;
    unsigned short m_length;
    char m_data[4];
};

struct SIffBlockHead {
    int m_checksum;
    int m_4;
    int m_headSize;
    int m_fieldAmount;
    unsigned m_size;
};

int getDataChecksum(const void *data, unsigned size, int isSwapped) __asm__("FUN_093814a8");

class CIffDataBlock {
public:
    int decode(const SIffBlockHead *head, unsigned size) __asm__("FUN_093815bc");
    int next() __asm__("FUN_093816ac");
    int add(unsigned short kind, unsigned short length, const void *data) __asm__("FUN_0938178c");

private:
    enum { FieldHeadSize = 4 };

    int isValid() const __asm__("FUN_09381334");
    int finishField(const SIffField *field) __asm__("FUN_09381690");

    int m_0;
    const SIffBlockHead *m_decodedHead;
    SIffBlockHead *m_head;
    const char *m_decodedData;
    char *m_data;
    unsigned m_capacity;
    int m_position;
    unsigned m_size;
    int m_isComplete;
    int m_isValid;
    int m_index;
    const SIffField *m_field;
};

int CIffDataBlock::decode(const SIffBlockHead *head, unsigned size)
{
    m_isValid = 0;
    if (size < sizeof *head) {
        sensorPhalanx()->trace(TRACE_WARNING, g_illegalSize);
        return 0;
    }
    if (!head)
        return 0;
    m_decodedData = (const char *)head;
    m_data = 0;
    m_capacity = size;
    m_size = size;
    m_decodedHead = head;
    m_position = head->m_headSize;
    m_head = 0;
    m_isComplete = 0;
    m_isValid = 1;
    m_index = 0;
    m_field = 0;
    if (head->m_size < sizeof *head || head->m_size > size) {
        m_isValid = 0;
        sensorPhalanx()->trace(TRACE_WARNING, g_illegalHead);
        return 0;
    }
    if (getDataChecksum(&head->m_4, head->m_size - sizeof head->m_checksum, 0) != m_decodedHead->m_checksum) {
        m_isValid = 0;
        sensorPhalanx()->trace(TRACE_WARNING, g_illegalChecksum);
        return 0;
    }
    sensorPhalanx()->trace(TRACE_INFO, g_blockSize, m_decodedHead->m_fieldAmount, m_decodedHead->m_size);
    return 1;
}

int CIffDataBlock::next()
{
    const char *data = m_decodedData;
    m_field = 0;
    if (!data)
        return 0;
    if (!isValid())
        return 0;
    if (m_index >= m_decodedHead->m_fieldAmount)
        return 0;
    const char *position = data + m_position;
    unsigned offset = (unsigned)position & 1;
    if (offset) {
        sensorPhalanx()->trace(TRACE_WARNING, g_alignment);
        position += 2 - offset;
    }
    m_field = (const SIffField *)position;
    unsigned available = m_capacity - m_position;
    int start = m_position;
    unsigned length = m_field->m_length;
    if (available < length + FieldHeadSize) {
        m_isValid = 0;
        return 0;
    }
    if (!length) {
        sensorPhalanx()->trace(TRACE_IMPORTANT, g_illegalLength, m_index, m_decodedHead->m_fieldAmount, m_field->m_kind,
                               m_field->m_length);
        m_isValid = 0;
        return 0;
    }
    m_position = start + finishField(m_field);
    m_index++;
    return 1;
}

int CIffDataBlock::add(unsigned short kind, unsigned short length, const void *data)
{
    if (!m_data)
        return 0;
    if (m_capacity - m_size < (unsigned)length + FieldHeadSize) {
        m_isComplete = 0;
        return 0;
    }
    char *position = m_data + m_size;
    unsigned offset = (unsigned)position & 1;
    if (offset) {
        sensorPhalanx()->trace(TRACE_WARNING, g_addAlignment);
        position += 2 - offset;
    }
    SIffField *field = (SIffField *)position;
    field->m_kind = kind;
    field->m_length = length;
    memcpy(field->m_data, data, length);
    m_size += finishField(field);
    m_head->m_fieldAmount++;
    m_head->m_size = m_size;
    return 1;
}
