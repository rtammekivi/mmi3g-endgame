/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBThreadListD1Ev=0x08082274 _ZN13CHBThreadInfoC1ERKS_=0x080823a8 _Znwj=0x0807e738 _ZdlPv=0x0807e414 strcmp=0x0804bcd4 __udivdi3_i4=0x0804c428 __udivsi3_i4=0x0804a33c */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" int strcmp(const char *a, const char *b);
void *operator new(__SIZE_TYPE__ size);
void operator delete(void *memory);

extern const CHBTraceInfo coreTrace __asm__("d_09a6b0a8");
extern const char newline[] __asm__("s_093d4174");
extern const char lineFormat[] __asm__("s_093d4178");
extern const char unknownThread[] __asm__("s_093d417c");
extern const char threadTableHead[] __asm__("s_093d3ff0");
extern const char threadTableLine[] __asm__("s_093d40d8");
extern const char threadTableTail[] __asm__("s_093d4100");
extern const char threadDescription[] __asm__("s_093d4150");
extern const char memoryUsage[] __asm__("s_093d4180");
extern const char ramName[] __asm__("s_093d3fec");

struct CHBThreadStatus {
    unsigned short m_id;
    int m_state;
    int m_priority;
    int m_policy;
    unsigned long long m_runningTime;
    int m_24;
    char m_name[1];
};

struct CHBThreadTable {
    int m_0;
    int m_count;
};

class CHBThreadList {
public:
    CHBThreadList(const CHBThreadList &other);
    ~CHBThreadList();
    const CHBThreadStatus &at(int i) const __asm__("FUN_08082314");
    int count() const { return m_table ? m_table->m_count : 0; }

private:
    int m_0[24];
    CHBThreadTable *m_table;
};

struct CHBThreadInfo {
    CHBThreadInfo(const CHBThreadInfo &other);

    int m_0[2];
    int m_thread;
    int m_process;
    int m_16[2];
    const char *m_processName;
    char m_name[68];
};

struct CHBDispatcherStatus {
    void *operator new[](__SIZE_TYPE__ size) { return ::operator new(size); }
    void operator delete[](void *memory) { ::operator delete(memory); }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    unsigned short m_thread;
};

struct CHBThreadRegistry {
    int m_0[2];
    unsigned m_threads;
    int m_12[5];
    void *m_entries;
};

class CHBSystemMemory {
public:
    int free() const __asm__("FUN_0806a244");
    int total() const __asm__("FUN_0806a270");

private:
    int m_used;
};

struct CHBHeapSize {
    CHBHeapSize(const CHBHeapSize &other);

    int free() const __asm__("FUN_0806a244");
    int total() const __asm__("FUN_0806a270");

    int m_size;
};

class CHBTraceArg;

class CHBTraceRecorder {
public:
    void begin(unsigned short index) __asm__("FUN_0807c068");
    void setResult(const CHBTraceArg &arg, const CHBString &value) __asm__("FUN_0807c2c4");
    void setResult(const CHBTraceArg &arg, int value) __asm__("FUN_0807c330");
};

extern CHBTraceRecorder dispatcherRecorder __asm__("d_09a6b054");
extern const CHBTraceArg dispatcherName __asm__("d_09a6b04c");
extern const CHBTraceArg dispatcherSecond __asm__("d_09a6b044");
extern const CHBTraceArg dispatcherFirst __asm__("d_09a6b034");
extern const CHBTraceArg dispatcherFourth __asm__("d_09a6b03c");
extern const CHBTraceArg dispatcherThird __asm__("d_09a6b02c");
extern CHBTraceRecorder memoryRecorder __asm__("d_09a6b010");
extern const CHBTraceArg memorySample __asm__("d_09a6b008");
extern const CHBTraceArg memoryFree __asm__("d_09a6b000");
extern const CHBTraceArg memoryUsed __asm__("d_09a6aff8");
extern const CHBTraceArg memoryPercent __asm__("d_09a6afd8");
extern int memorySamples __asm__("d_09a3126c");

struct SystemPageEntry {
    unsigned short m_offset;
    unsigned short m_size;
};

struct SystemPage {
    int m_0[3];
    SystemPageEntry m_addressSpaces;
    int m_16[8];
    SystemPageEntry m_strings;
};

struct AddressSpaceInfo {
    int m_start;
    int m_4;
    int m_end;
    int m_12;
    unsigned short m_owner;
    unsigned short m_name;
    int m_20[3];
};

extern const SystemPage *systemPage __asm__("d_09a610f4");

int hbThreadId() __asm__("FUN_08083014");
CHBThreadList hbThreadList() __asm__("FUN_0806b250");
CHBThreadInfo hbThreadInfo(int threadId) __asm__("FUN_0806b27c");
const char *hbThreadName(unsigned threadId, const char *fallback) __asm__("FUN_0806b324");
const char *&hbApplicationName() __asm__("FUN_0804d424");
CHBThreadRegistry *hbThreadRegistry() __asm__("FUN_0806a110");
CHBHeapSize hbHeapUsed() __asm__("FUN_0807e478");
unsigned hbDispatcherStatuses(CHBDispatcherStatus *status, unsigned capacity) __asm__("FUN_08075f40");
void hbProxyStatus(CHBString &text) __asm__("FUN_08071350");

int CHBHeapSize::total() const
{
    int size = 0;
    const SystemPage *page = systemPage;
    const char *strings = (const char *)page + page->m_strings.m_offset;
    const AddressSpaceInfo *info = (const AddressSpaceInfo *)((const char *)page + page->m_addressSpaces.m_offset);
    for (int count = page->m_addressSpaces.m_size / sizeof(*info); count; count--) {
        if (!strcmp(strings + info->m_name, ramName))
            size += info->m_end - info->m_start + 1;
        info++;
    }
    return size ? size : -1;
}

void hbThreadTimes(CHBString &text) __asm__("FUN_0806a2f4");
void hbThreadTimes(CHBString &text)
{
    CHBThreadList list = hbThreadList();
    int count = list.count();
    text.append(threadTableHead);
    for (int i = 0; i < count; i++) {
        CHBString line;
        int state = list.at(i).m_state;
        int policy = list.at(i).m_policy;
        int id = list.at(i).m_id;
        int priority = list.at(i).m_priority;
        int milliseconds = list.at(i).m_runningTime / 1000000;
        const char *name = list.at(i).m_name;
        line.format(threadTableLine, state, policy, id, priority, milliseconds, name);
        text.append(line);
    }
    text.append(threadTableTail);
}

CHBString hbDescribeThread(CHBString &process) __asm__("FUN_0806a424");
CHBString hbDescribeThread(CHBString &process)
{
    CHBString text;
    CHBThreadInfo info = hbThreadInfo(hbThreadId());
    const char *name = hbApplicationName();
    text.format(threadDescription, name, info.m_name, info.m_thread, info.m_processName, info.m_process);
    process = info.m_processName;
    return text;
}

int hbReportThreadTimes(int) __asm__("FUN_0806a49c");
int hbReportThreadTimes(int)
{
    CHBTrace trace(&coreTrace);
    CHBString text;
    hbThreadTimes(text);
    CHBStringIterator end = text.find(newline);
    while (end != text.end()) {
        trace.info(lineFormat, text.left(end).c_str());
        ++end;
        text = text.mid(end);
        end = text.find(newline);
    }
    return 0;
}

int hbReportProxies(int) __asm__("FUN_0806a5d0");
int hbReportProxies(int)
{
    CHBTrace trace(&coreTrace);
    CHBString text;
    hbProxyStatus(text);
    CHBStringIterator end = text.find(newline);
    while (end != text.end()) {
        trace.info(lineFormat, text.left(end).c_str());
        ++end;
        text = text.mid(end);
        end = text.find(newline);
    }
    return 0;
}

int hbReportDispatchers(int) __asm__("FUN_0806a704");
int hbReportDispatchers(int)
{
    int index = 0;
    CHBThreadRegistry *registry = hbThreadRegistry();
    if (registry && registry->m_entries) {
        CHBDispatcherStatus *status = 0;
        unsigned count = registry->m_threads;
        if (count) {
            status = new CHBDispatcherStatus[count];
            count = hbDispatcherStatuses(status, count);
        }
        for (unsigned i = 0; i < count; i++) {
            CHBString name(hbThreadName(status[i].m_thread, unknownThread));
            dispatcherRecorder.begin(index++);
            dispatcherRecorder.setResult(dispatcherName, name);
            dispatcherRecorder.setResult(dispatcherSecond, status[i].m_4);
            dispatcherRecorder.setResult(dispatcherFirst, status[i].m_0);
            dispatcherRecorder.setResult(dispatcherFourth, status[i].m_12);
            dispatcherRecorder.setResult(dispatcherThird, status[i].m_8);
        }
        delete[] status;
    }
    return 0;
}

int hbReportMemory(int) __asm__("FUN_0806a820");
int hbReportMemory(int)
{
    CHBTrace trace(&coreTrace);
    CHBHeapSize size = hbHeapUsed();
    unsigned free = size.free();
    unsigned total = size.total() ? size.total() : 0x8000000;
    unsigned used = total - free;
    unsigned percent = used / 1024 * 100 / (total / 1024);
    memoryRecorder.setResult(memorySample, memorySamples++);
    memoryRecorder.setResult(memoryFree, free);
    memoryRecorder.setResult(memoryUsed, used);
    memoryRecorder.setResult(memoryPercent, percent);
    trace.info(memoryUsage, total / 1024, free / 1024, percent);
    return 0;
}
