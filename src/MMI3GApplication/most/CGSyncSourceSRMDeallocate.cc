/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo sourceInfo __asm__("d_09cf6d18");
extern const char deallocatedUsedText[] __asm__("d_095e0410");
extern const char freedUsedText[] __asm__("d_095e0458");
extern const char unexpectedText[] __asm__("d_095e049c");
extern const char reallocText[] __asm__("d_095e04e4");
extern const char obsoleteText[] __asm__("d_095e0524");
extern const char notFoundText[] __asm__("d_095e0558");
extern const char sourceFile[] __asm__("d_095e03fc");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
long long sourceKey(unsigned char block, int instance, int address, unsigned char source) __asm__("FUN_0903396c");

class CSyncJob;

class CSyncJobList {
public:
    void append(CSyncJob *const &job) __asm__("FUN_0807bf28");

private:
    int m_0[5];
};

class CChannelList {
public:
    void resize(int count, const unsigned char &value) __asm__("FUN_08066840");

private:
    int m_0[4];
};

class CSyncAllocator;

CSyncAllocator *allocatorOf(void *device) __asm__("FUN_0874b3d8");

class CSyncAllocatorClient {
public:
    virtual void onAllocated();
};

int allocateSource(CSyncAllocator *allocator, CSyncAllocatorClient *client, unsigned char source, int operation) __asm__("FUN_0903a25c");

struct CSyncSource {
    short m_0;
    unsigned char m_2;
    CSyncJobList m_4;
    short m_24;
    unsigned short m_26;
    CSyncJob *m_28;
    CSyncJob *m_32;
    void *m_36;
    CChannelList m_40;
    int m_56;
};

struct CSyncSourceEntry {
    long long m_key;
    CSyncSource *m_source;
};

class CSyncSourceMap {
public:
    int indexOf(const long long &key) const __asm__("FUN_0874b5bc");
    CSyncSourceEntry &at(int index) __asm__("FUN_0874b424");
};

class CSyncSourceBase {
public:
    virtual ~CSyncSourceBase();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void deallocated(CSyncJob *job, int error);

private:
    int m_4[14];
};

class CGSyncSourceSRM : public CSyncSourceBase, public CSyncAllocatorClient {
public:
    void handleExtDeAllocRes(int address, unsigned block, int instance, unsigned char source, int success) __asm__("FUN_0874b60c");

private:
    int m_64[4];
    CSyncSourceMap m_80;
};

void CGSyncSourceSRM::handleExtDeAllocRes(int address, unsigned block, int instance, unsigned char source, int success)
{
    CHBTrace trace(&sourceInfo);
    int index = m_80.indexOf(sourceKey(block, instance, address, source));
    if (index != -1) {
        CSyncSource *entry = m_80.at(index).m_source;
        if (!entry->m_32)
            hbAssertFailed(57, sourceFile);
        if (entry->m_28)
            hbAssertFailed(58, sourceFile);
        CSyncJob *job = entry->m_32;
        if (job) {
            entry->m_32 = 0;
            entry->m_56 = 0;
            if (success) {
                entry->m_4.append((CSyncJob *)job);
                if (!entry->m_26)
                    entry->m_40.resize(0, 0);
                else
                    trace.info(deallocatedUsedText);
                deallocated(job, 0);
            } else {
                if (!entry->m_26)
                    entry->m_40.resize(0, 0);
                else
                    trace.info(freedUsedText);
                deallocated(job, 2);
            }
        } else {
            trace.warning(unexpectedText, address, source);
        }
        if (entry->m_28) {
            int count = entry->m_26;
            if (count) {
                trace.info(reallocText, count);
                if (allocatorOf(entry->m_36))
                    allocateSource(allocatorOf(entry->m_36), this, entry->m_2, 2);
            } else {
                trace.info(obsoleteText);
                entry->m_28 = 0;
            }
        }
    } else {
        trace.info(notFoundText, address, source);
    }
}
