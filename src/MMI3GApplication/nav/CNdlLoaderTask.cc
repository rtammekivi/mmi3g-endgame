/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel *ndlLoadTrace __asm__("d_09a32a7c");
extern const CNavTraceChannel ndlWarningTrace __asm__("d_09bf0010");
extern const char s_loaderTask[] __asm__("s_0942652c");
extern const char s_registerWaiter[] __asm__("s_09426554");
extern const char s_registerInterface[] __asm__("s_09426568");
extern const char s_noIterator[] __asm__("s_09426008");

class CNdlTaskWaiter {
public:
    void init() __asm__("FUN_08237f84");
    int registerWaiter() __asm__("FUN_080b7ffc");
};

class CNdlTaskLoader {
public:
    void start() __asm__("FUN_08234674");
};

int getTaskId() __asm__("FUN_08e87ff0");
int getSystemId() __asm__("FUN_08e87fc8");
int registerXacInterface() __asm__("FUN_0827ce48");
CNdlTaskLoader *getNdlLoader() __asm__("FUN_08234938");

class CNdlLoaderTask {
public:
    void init() __asm__("FUN_0823830c");

private:
    volatile int m_state;
    volatile int m_value;
    int m_taskId;
    CNdlTaskWaiter m_waiter;
};

void CNdlLoaderTask::init()
{
    m_state = 0;
    m_value = 0;
    m_taskId = getTaskId();
    m_waiter.init();
    navTrace(ndlTrace, s_loaderTask, this, m_taskId, getSystemId());
    navTrace(ndlTrace, s_registerWaiter);
    m_waiter.registerWaiter();
    registerXacInterface();
    navTrace(*ndlLoadTrace, s_registerInterface);
    getNdlLoader()->start();
}

class CNdlFileId {
public:
    int init() __asm__("FUN_08e8bf1c");

private:
    int m_values[5];
};

class CNdlFileIterator {
public:
    int init(int mode) __asm__("FUN_08e8bfcc");
    int getNext(CNdlFileId *file) __asm__("FUN_08e8c9e4");

private:
    int m_values[13];
};

class CNdlFileTable {
public:
    void updateSizes() __asm__("FUN_0823700c");
};

extern CNdlFileTable mapFiles __asm__("d_09bde6a4");
extern CNdlFileTable indexFiles __asm__("d_09bde22c");

class CNdlFileScanner {
public:
    bool scan() __asm__("FUN_08236ab4");
    int addFiles(CNdlFileIterator *iterator) __asm__("FUN_082368f0");
};

bool CNdlFileScanner::scan()
{
    CNdlFileIterator iterator;
    if (iterator.init(1)) {
        navTrace(ndlWarningTrace, s_noIterator);
        return false;
    }
    addFiles(&iterator);
    CNdlFileId file;
    if (!file.init() && !iterator.getNext(&file))
        addFiles(&iterator);
    mapFiles.updateSizes();
    indexFiles.updateSizes();
    return true;
}
