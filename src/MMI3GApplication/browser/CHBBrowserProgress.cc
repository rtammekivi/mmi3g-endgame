/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    int m_0[2];
};

class CHBMutexGuard {
public:
    CHBMutexGuard(CHBMutex *mutex) : m_mutex(mutex) { m_mutex->lock(); }
    ~CHBMutexGuard() { m_mutex->unlock(); }

private:
    CHBMutex *m_mutex;
};

class CBrowserTransferProgress {
public:
    int add(int transfer, int received, int total) __asm__("FUN_083a7a08");

    CHBMutex m_mutex;
    int m_transfer;
    int m_received;
    int m_total;
};

class CBrowserStateProgress {
public:
    CHBMutex m_mutex;
    int m_state;
    int m_argument;
    int m_detail;
};

class CBrowserLoadProgress {
public:
    int add(int load, int count);

    int m_0[2];
    CHBMutex m_mutex;
    int m_load;
    int m_count;
};

class CBrowserProgress {
public:
    int setState(int state, int argument, int detail) __asm__("FUN_083a7988");
    int addLoad(int load, int count) __asm__("FUN_083a7a74");

private:
    CBrowserTransferProgress m_transfer;
    CBrowserStateProgress m_state;
    int m_40[6];
    CBrowserLoadProgress m_load;
};

struct CBrowserScrollPosition {
    CHBMutex *m_mutex;
    int m_window;
    int m_left;
    int m_top;
};

class CBrowserProgressReader {
public:
    void takeTransfer(CBrowserTransferProgress *progress, int *transfer, int *received, int *total)
        __asm__("FUN_083a790c");
    int setPosition(CBrowserScrollPosition *position, int window, int left, int top) __asm__("FUN_083a7bf0");
    void takePosition(CBrowserScrollPosition *position, int *window, int *left, int *top) __asm__("FUN_083a7cec");
};

void CBrowserProgressReader::takeTransfer(CBrowserTransferProgress *progress, int *transfer, int *received, int *total)
{
    CHBMutexGuard guard(&progress->m_mutex);
    *transfer = progress->m_transfer;
    *received = progress->m_received;
    *total = progress->m_total;
    progress->m_transfer = -1;
    progress->m_received = 0;
    progress->m_total = 0;
}

int CBrowserProgress::setState(int state, int argument, int detail)
{
    int first = 0;
    CHBMutexGuard guard(&m_state.m_mutex);
    if (m_state.m_state == -1)
        first = 1;
    m_state.m_state = state;
    m_state.m_argument = argument;
    m_state.m_detail = detail;
    return first;
}

int CBrowserTransferProgress::add(int transfer, int received, int total)
{
    int first = 0;
    CHBMutexGuard guard(&m_mutex);
    if (m_transfer == -1) {
        m_received = 0;
        m_total = 0;
        first = 1;
    } else if (m_transfer != transfer) {
        m_received = 0;
        m_total = 0;
    }
    m_transfer = transfer;
    m_received += received;
    m_total += total;
    return first;
}

int CBrowserProgress::addLoad(int load, int count)
{
    CHBMutexGuard guard(&m_load.m_mutex);
    CBrowserLoadProgress *progress = &m_load;
    int first = 0;
    if (progress->m_load == -1)
        first = 1;
    else if (progress->m_load != load)
        progress->m_count = 0;
    progress->m_load = load;
    progress->m_count += count;
    return first;
}

int CBrowserProgressReader::setPosition(CBrowserScrollPosition *position, int window, int left, int top)
{
    int first = 0;
    CHBMutexGuard guard(position->m_mutex);
    if (position->m_left == -1 && position->m_top == -1)
        first = 1;
    position->m_window = window;
    position->m_left = left;
    position->m_top = top;
    return first;
}

void CBrowserProgressReader::takePosition(CBrowserScrollPosition *position, int *window, int *left, int *top)
{
    CHBMutexGuard guard(position->m_mutex);
    *window = position->m_window;
    *left = position->m_left;
    *top = position->m_top;
    position->m_left = -1;
    position->m_top = -1;
}
