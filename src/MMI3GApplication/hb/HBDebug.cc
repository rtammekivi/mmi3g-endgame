/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBMOSTStreamC1Ev=0x0807dd08 _ZN13CHBMOSTStreamD1Ev=0x0807d524 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBQueueAddressC1Eti=0x08073d1c sprintf=0x0804bf58 */
#include "CHBMOSTFilterList.h"
#include "CHBMOSTMessage.h"
#include "CHBTrace.h"

extern "C" int sprintf(char *buffer, const char *format, ...);

class CHBTracer {
public:
    const char *name() const __asm__("FUN_0807a4d8");
};

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
};

class CHBMutexLock {
public:
    CHBMutexLock(CHBMutex &mutex) : m_mutex(&mutex) { m_mutex->lock(); }
    ~CHBMutexLock() { m_mutex->unlock(); }

private:
    CHBMutex *m_mutex;
};

class CHBPersistence {
public:
    virtual ~CHBPersistence();
    virtual void read(const char *name, CHBMOSTStream &stream);
    virtual void write(const char *name, const CHBMOSTStream &stream);
};

class CHBQueueAddress {
public:
    CHBQueueAddress(unsigned short contextId, int queueId);
    ~CHBQueueAddress() {}
    const char *name() const __asm__("FUN_0806d610");

private:
    int m_0[2];
};

struct CHBTraceArgument;
struct CHBTraceResult;
class CHBTraceCommand {
public:
    void argument(const CHBTraceArgument &argument, unsigned &value) const __asm__("FUN_0807c07c");
    void setResult(const CHBTraceResult &result, const CHBString &value) __asm__("FUN_0807c2c4");
};

CHBTracer *hbTracerIfRunning() __asm__("FUN_0807a444");
CHBPersistence *hbPersistence() __asm__("FUN_08556824");
const char *hbContextName(unsigned short contextId, const char *fallback) __asm__("FUN_0806b324");
CHBMOSTOutputStream &operator<<(CHBMOSTOutputStream &stream, const CHBMOSTFilterList &filters) __asm__("FUN_0808b5ac");
CHBMOSTInputStream &operator>>(CHBMOSTInputStream &stream, CHBMOSTFilterList &filters) __asm__("FUN_0808b834");

void hbDebugFileName(char *buffer) __asm__("FUN_0808b09c");
void hbSaveMOSTFilters() __asm__("FUN_0808b5d8");
void hbLoadMOSTFilters() __asm__("FUN_0808b860");
void hbTraceMOSTMessage(const CHBMOSTMessage &message) __asm__("FUN_0808b954");
void hbDumpMOSTFilters() __asm__("FUN_0808bb38");
const char *hbAddMOSTFilter(unsigned short fblockKey, unsigned short functionId) __asm__("FUN_0808be2c");
int hbAddMOSTFilterCommand(int status) __asm__("FUN_0808bef8");
const char *hbRemoveMOSTFilter(unsigned short fblockKey, unsigned short functionId) __asm__("FUN_0808c044");
int hbRemoveMOSTFilterCommand(int status) __asm__("FUN_0808c110");

extern CHBMOSTFilterList mostFilters __asm__("d_09a6b728");
extern CHBMutex mostFilterMutex __asm__("d_09a6b740");
extern int mostFiltersLoaded __asm__("d_09a31894");
extern const CHBTraceInfo traceMOSTFilters __asm__("d_09a6b7ec");
extern const CHBTraceInfo traceMOSTMessages __asm__("d_09a6b7f8");
extern CHBTraceCommand addFilterCommand __asm__("d_09a6b7d0");
extern const CHBTraceArgument addFilterFBlockKey __asm__("d_09a6b7c0");
extern const CHBTraceArgument addFilterFunctionId __asm__("d_09a6b7b0");
extern const CHBTraceResult addFilterResult __asm__("d_09a6b7a8");
extern CHBTraceCommand removeFilterCommand __asm__("d_09a6b78c");
extern const CHBTraceArgument removeFilterFBlockKey __asm__("d_09a6b77c");
extern const CHBTraceArgument removeFilterFunctionId __asm__("d_09a6b76c");
extern const CHBTraceResult removeFilterResult __asm__("d_09a6b764");
extern const unsigned short anyFBlockKey __asm__("d_093d701c");
extern const unsigned filterFormat __asm__("d_093d7020");
extern const unsigned filterVersion __asm__("d_093d7024");
extern const char noName[] __asm__("s_093d7028");
extern const char fileNameFormat[] __asm__("s_093d702c");
extern const char unknownName[] __asm__("s_093d704c");
extern const char receivedFormat[] __asm__("s_093d7050");
extern const char textFormat[] __asm__("s_093d7078");
extern const char filterHeading[] __asm__("s_093d707c");
extern const char filterRow[] __asm__("s_093d708c");
extern const char noFilters[] __asm__("s_093d70b0");
extern const char alreadyPresent[] __asm__("s_093d70c4");
extern const char filterAdded[] __asm__("s_093d70d4");
extern const char badFBlockKey[] __asm__("s_093d70e4");
extern const char badFunctionId[] __asm__("s_093d7104");
extern const char filterErased[] __asm__("s_093d7124");
extern const char filterNotFound[] __asm__("s_093d7134");

static inline int isSelected(unsigned short functionId, unsigned short filter)
{
    return functionId == filter || filter == 0xfff;
}

static inline int isPending(int index, int i, int end)
{
    return index == -1 && end > i;
}

void hbDebugFileName(char *buffer)
{
    CHBTracer *tracer = hbTracerIfRunning();
    int valid = tracer != 0 && buffer != 0;
    if (valid)
        sprintf(buffer, fileNameFormat, tracer->name() ? tracer->name() : noName);
    else if (buffer)
        *buffer = 0;
}

void hbSaveMOSTFilters()
{
    char name[512];
    CHBMOSTStream stream;
    stream << filterVersion << filterFormat << mostFilters;
    hbDebugFileName(name);
    hbPersistence()->write(name, stream);
}

void hbLoadMOSTFilters()
{
    if (!mostFiltersLoaded) {
        CHBMutexLock lock(mostFilterMutex);
        if (!mostFiltersLoaded) {
            char name[512];
            CHBMOSTStream stream;
            hbDebugFileName(name);
            hbPersistence()->read(name, stream);
            if (stream.size() > 8) {
                int version = -1;
                int format = -1;
                stream >> version >> format;
                if (version == 1 && format == 0)
                    stream >> mostFilters;
            }
            mostFiltersLoaded = 1;
        }
    }
}

void hbTraceMOSTMessage(const CHBMOSTMessage &message)
{
    CHBTrace trace(&traceMOSTMessages);
    if (trace.isEnabled(8)) {
        hbLoadMOSTFilters();
        if (mostFilters.count() > 0) {
            unsigned short fblockKey = message.m_data.m_header.fblockKey();
            unsigned short functionId = message.m_data.m_header.functionId();
            bool selected = false;
            {
                CHBMutexLock lock(mostFilterMutex);
                int i = mostFilters.lowerBound(fblockKey);
                int end = mostFilters.upperBound(fblockKey);
                for (; !selected && i < end; i++) {
                    if (isSelected(functionId, mostFilters.at(i).m_functionId))
                        selected = true;
                }
                if (!selected) {
                    i = mostFilters.lowerBound(anyFBlockKey);
                    end = mostFilters.count();
                    for (; !selected && i < end; i++) {
                        if (isSelected(functionId, mostFilters.at(i).m_functionId))
                            selected = true;
                    }
                }
            }
            if (selected) {
                CHBString text;
                const char *receiver = hbContextName(message.m_receiverId, unknownName);
                const char *context = hbContextName(message.m_contextId, unknownName);
                CHBQueueAddress sender(message.m_sender, message.m_sender >> 16);
                const char *name = sender.name();
                trace.info(receivedFormat, receiver, name ? name : unknownName, context);
                trace.info(textFormat, message.m_data.toString(text).c_str());
            }
        }
    }
}

void hbDumpMOSTFilters()
{
    CHBTrace trace(&traceMOSTFilters);
    hbLoadMOSTFilters();
    CHBMutexLock lock(mostFilterMutex);
    int count = mostFilters.count();
    if (count > 0) {
        trace.info(filterHeading);
        for (int i = 0; i < count; i++) {
            unsigned short fblockKey = mostFilters.at(i).m_fblockKey;
            unsigned short functionId = mostFilters.at(i).m_functionId;
            trace.info(filterRow, i, fblockKey, functionId);
        }
    } else {
        trace.info(noFilters);
    }
}

const char *hbAddMOSTFilter(unsigned short fblockKey, unsigned short functionId)
{
    const char *result;
    bool present = false;
    hbLoadMOSTFilters();
    CHBMutexLock lock(mostFilterMutex);
    int i = mostFilters.lowerBound(fblockKey);
    int end = mostFilters.upperBound(fblockKey);
    for (; !present && i < end; i++) {
        unsigned short filter = mostFilters.at(i).m_functionId;
        if (functionId == filter)
            present = true;
    }
    if (present) {
        result = alreadyPresent;
    } else {
        mostFilters.insert(fblockKey, functionId);
        hbSaveMOSTFilters();
        result = filterAdded;
    }
    return result;
}

int hbAddMOSTFilterCommand(int status)
{
    unsigned fblockKey = (unsigned)-1;
    unsigned functionId = (unsigned)-1;
    addFilterCommand.argument(addFilterFBlockKey, fblockKey);
    addFilterCommand.argument(addFilterFunctionId, functionId);
    if (fblockKey > 0xffff) {
        addFilterCommand.setResult(addFilterResult, badFBlockKey);
        status = -1;
    } else if (functionId > 0xfff) {
        addFilterCommand.setResult(addFilterResult, badFunctionId);
        status = -1;
    } else {
        addFilterCommand.setResult(addFilterResult, hbAddMOSTFilter(fblockKey, functionId));
    }
    return status;
}

const char *hbRemoveMOSTFilter(unsigned short fblockKey, unsigned short functionId)
{
    const char *result;
    hbLoadMOSTFilters();
    int index = -1;
    CHBMutexLock lock(mostFilterMutex);
    int i = mostFilters.lowerBound(fblockKey);
    int end = mostFilters.upperBound(fblockKey);
    for (; isPending(index, i, end); i++) {
        unsigned short filter = mostFilters.at(i).m_functionId;
        if (functionId == filter)
            index = i;
    }
    if (index != -1) {
        mostFilters.remove(index, index);
        hbSaveMOSTFilters();
        result = filterErased;
    } else {
        result = filterNotFound;
    }
    return result;
}

int hbRemoveMOSTFilterCommand(int status)
{
    unsigned fblockKey = (unsigned)-1;
    unsigned functionId = (unsigned)-1;
    removeFilterCommand.argument(removeFilterFBlockKey, fblockKey);
    removeFilterCommand.argument(removeFilterFunctionId, functionId);
    if (fblockKey > 0xffff) {
        removeFilterCommand.setResult(removeFilterResult, badFBlockKey);
        status = -1;
    } else if (functionId > 0xfff) {
        removeFilterCommand.setResult(removeFilterResult, badFunctionId);
        status = -1;
    } else {
        removeFilterCommand.setResult(removeFilterResult, hbRemoveMOSTFilter(fblockKey, functionId));
    }
    return status;
}
