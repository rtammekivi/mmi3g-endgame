/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc _ZN15CCdmTraceValuesC1Ev=0x08e94b40 _ZN14CCdmTraceEntryC2Ei=0x08e94ad8 _ZN15CCdmTraceRecordC1EPKc=0x08e94d20 _ZTV15CCdmTraceRecord=0x09924668 _ZN15CTmcTraceStreamC1EPvPcj=0x08269228 _ZN12CCdmTraceEndC1Eiii=0x08f3431c _ZN12CCdmTraceEndD1Ev=0x08e94c34 */
#pragma interface
#include "cdmTraceRecord.h"

class CTmcTraceStream {
public:
    CTmcTraceStream(void *context, char *buffer, unsigned int size);
    void write(const CCdmTraceEntry *record) __asm__("FUN_08f339e8");

private:
    int m_0[3];
};

class CCdmTraceEnd : public CCdmTraceEntry {
public:
    CCdmTraceEnd(int first, int second, int third);
    virtual ~CCdmTraceEnd();

    int isDone() const __asm__("FUN_08e94c20");

private:
    int m_32[5];
};

extern "C" void *memset(void *target, int value, unsigned int size);
int navTraceEnabled(void *context) __asm__("FUN_08e8319c");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");

inline CCdmTraceRecord::SValues::SValues()
{
    memset(m_values, 0, sizeof(m_values));
}

void SCdmTraceValue::set(const unsigned int value)
{
    m_type = INTEGER;
    m_value = 0;
    *(unsigned int *)&m_value = value;
}

void CCdmTraceValues::init(SCdmTraceValue *values, unsigned int size)
{
    m_values = values;
    m_capacity = size / sizeof(SCdmTraceValue);
    m_count = 0;
    m_16 = 0;
}

int CCdmTraceValues::append(const SCdmTraceValue *value)
{
    if (m_count == m_capacity)
        return 0;
    m_values[m_count++].assign(value);
    return 1;
}

void CCdmTraceRecord::send(void *context, int first, int second)
{
    if (context && navTraceEnabled(context)) {
        char buffer[256];
        CTmcTraceStream stream(context, buffer, sizeof(buffer));
        stream.write(this);
        CCdmTraceEnd end(first, second, 0);
        while (!end.isDone()) {
            stream.write(&end);
            navSleep(1);
        }
    }
}

CCdmTraceRecord::CCdmTraceRecord(const char *name)
    : CCdmTraceEntry(8), m_32(0), m_name(name)
{
    m_values.init(m_storage.m_values, sizeof(m_storage.m_values));
}
