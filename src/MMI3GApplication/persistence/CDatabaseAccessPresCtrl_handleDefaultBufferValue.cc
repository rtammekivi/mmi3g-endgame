/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .rodata=0x096bba1c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 strlen=0x0804cc08 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CPersistencePresCtrl.h"

extern "C" unsigned strlen(const char *s);

struct SDefaultText {
    int m_nameSpace;
    int m_key;
    const char *m_text;
};

struct SDefaultFill {
    int m_nameSpace;
    int m_key;
    char m_value;
    unsigned short m_count;
};

extern const CHBTraceInfo tiHandleDefaultBufferValue __asm__("d_09d03254");

static inline void warnDefault(CHBTrace &trace, const char *text, const int &nameSpace, const long long &key)
{
    trace.warning(text, nameSpace, key);
}

int CDatabaseAccessPresCtrl::handleDefaultBufferValue(const int &nameSpace, const long long &key)
{
    CHBTrace trace(&tiHandleDefaultBufferValue);
    if (nameSpace > 4)
        return 0;
    SDefaultText texts[] = {
        {0, 0x2018d, ""},
        {0, 0x20222, "en_GB"},
        {0, 0x203b2, ""},
        {0, 0x20438, "en_GB"},
        {0, 0x2044a, ""},
        {0, 0x2053b, ""},
        {0, 0x20639, "en_GB"},
        {0, 0x2063a, "en_GB"},
        {0, 0x2063b, "en_GB"}
    };
    int count = sizeof(texts) / sizeof(texts[0]);
    const SDefaultFill fills[] = {
        {4, 0x9000, 0, 160},
        {4, 0x9001, 0, 210},
        {4, 0x9002, 0, 85}
    };
    CPersistenceData data;
    for (signed char i = 0; i < count; i++) {
        if (texts[i].m_nameSpace == nameSpace && texts[i].m_key == key) {
            unsigned length = strlen(texts[i].m_text);
            if (length)
                data.insert(0, length, texts[i].m_text);
            else
                data.append(0);
            writeBuffer(nameSpace, texts[i].m_key, data);
            m_stub->responseReadBuffer(nameSpace, key, data, 0);
            warnDefault(trace, "CDatabaseAccessPresCtrl::handleDefaultBufferValue nameSpace(%x) key(%llx) found",
                        nameSpace, key);
            return 1;
        }
    }
    count = sizeof(fills) / sizeof(fills[0]);
    for (signed char i = 0; i < count; i++) {
        if (fills[i].m_nameSpace == nameSpace && fills[i].m_key == key) {
            for (unsigned short j = 0; j < fills[i].m_count; j++)
                data.append(fills[i].m_value);
            writeBuffer(nameSpace, fills[i].m_key, data);
            m_stub->responseReadBuffer(nameSpace, key, data, 0);
            warnDefault(trace, "CDatabaseAccessPresCtrl::handleDefaultBufferValue nameSpace(%x) key(%llx) found",
                        nameSpace, key);
            return 1;
        }
    }
    warnDefault(trace, "CDatabaseAccessPresCtrl::handleDefaultBufferValue nameSpace(%x) key(%llx) not found",
                nameSpace, key);
    return 0;
}
