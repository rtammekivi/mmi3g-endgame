/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fcheck-new -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tableInfo __asm__("d_09cf6d2c");
extern const char msgLooking[] __asm__("s_095e074c");
extern const char msgNothing[] __asm__("s_095e07a0");
extern const char msgFound[] __asm__("s_095e07f0");
extern const char sourceFile[] __asm__("s_095e072c");
extern const char msgInsertSource[] __asm__("s_095e0844");
extern const char msgSetSource[] __asm__("s_095e0894");
extern const char msgNoSource[] __asm__("s_095e08f8");
extern const char msgInsertSink[] __asm__("s_095e0940");
extern const char msgSetSink[] __asm__("s_095e098c");
extern const char msgNoSink[] __asm__("s_095e09f0");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *operator new(unsigned size) __asm__("FUN_0807e738");

static inline void clear(unsigned char &value)
{
    value = 0;
}

struct CLogDevData {
    void clear()
    {
        ::clear(m_channels);
        ::clear(m_type);
    }
    unsigned char m_channels;
    unsigned char m_type;
};

struct CLogDevDataEntry {
    unsigned char m_key;
    CLogDevData *m_data;
};

class CLogDevDataMap {
public:
    int find(const unsigned char &key) const __asm__("FUN_0874bde8");
    CLogDevDataEntry &at(int index) __asm__("FUN_0874bc4c");
    int insert(const unsigned char &key, CLogDevData *const &data) __asm__("FUN_0874c0b8");

private:
    int m_0[7];
};

class CHBDCStaticFBlockList {
public:
    int counts(const char *name, unsigned char &sinks, unsigned char &sources) __asm__("FUN_08748ed0");
    int sourceData(const char *name, unsigned char source, unsigned char &type, unsigned char &channels) __asm__("FUN_08748e50");
    int sinkData(const char *name, unsigned char sink, unsigned char &type, unsigned char &channels) __asm__("FUN_08748dd0");
};

class CPAudi3GAllocateLogDevCtrl {
private:
    int searchName(const char *name) __asm__("FUN_0874c0f4");

    int m_0[11];
    CLogDevDataMap m_44;
    CLogDevDataMap m_72;
    int m_100[22];
    CHBDCStaticFBlockList *m_188;
};

int CPAudi3GAllocateLogDevCtrl::searchName(const char *name)
{
    CHBTrace trace(&tableInfo);
    trace.info(msgLooking, name);
    int found = 1;
    unsigned char sinks = 0;
    unsigned char sources = 0;
    unsigned char type;
    unsigned char channels;
    if (!m_188->counts(name, sinks, sources)) {
        trace.info(msgNothing);
        found = 0;
    } else {
        trace.info(msgFound, sources, sinks);
        for (unsigned short i = 0; i < sources; i++) {
            CLogDevData *data = 0;
            if (m_188->sourceData(name, i, type, channels)) {
                int index = m_72.find(i + 1);
                if (index != -1) {
                    data = m_72.at(index).m_data;
                } else {
                    CLogDevData *created = new CLogDevData;
                    if (created)
                        created->clear();
                    data = created;
                    if (!m_72.insert(i + 1, data)) {
                        hbAssertFailed(161, sourceFile);
                        trace.error(msgInsertSource);
                    }
                }
                data->m_type = type;
                data->m_channels = channels;
                trace.info(msgSetSource, i + 1, type, channels);
            } else {
                trace.warning(msgNoSource);
                found = 0;
            }
        }
        for (unsigned short i = 0; i < sinks; i++) {
            CLogDevData *data = 0;
            if (m_188->sinkData(name, i, type, channels)) {
                int index = m_44.find(i + 1);
                if (index != -1) {
                    data = m_44.at(index).m_data;
                } else {
                    CLogDevData *created = new CLogDevData;
                    if (created)
                        created->clear();
                    data = created;
                    if (!m_44.insert(i + 1, data)) {
                        hbAssertFailed(201, sourceFile);
                        trace.error(msgInsertSink);
                    }
                }
                data->m_type = type;
                data->m_channels = channels;
                trace.info(msgSetSink, i + 1, type, channels);
            } else {
                trace.warning(msgNoSink);
                found = 0;
            }
        }
    }
    return found;
}
