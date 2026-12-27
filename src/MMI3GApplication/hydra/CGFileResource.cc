/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN10CGResourceC2ERK9CHBStringy=0x080b3fc4 _ZN10CGResourceD2Ev=0x080b4008 _ZN14CGFileResourceC1EP27CGFileResourceAdministratorRK9CHBStringyS4_x=0x080b2210 _ZN14CGFileResourceD1Ev=0x080b228c _ZN14CGFileResourceD0Ev=0x080b22e4 _ZTV14CGFileResource=0x093dcd9c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN12CHBMutexPairD1Ev=0x080847ec strcmp=0x0804bcd4 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGFileResource.h"
#include "CGFileResourceAdministrator.h"
#include "CGFileResourceTask.h"
#include "CGHydraServer.h"
#include "CGTaskQueue.h"

enum { OpenLargeFile = 0x8000 };

extern "C" {
int open64(const char *path, int flags, ...) __asm__("FUN_0804b9a8");
int close(int handle) __asm__("FUN_0804d12c");
}

extern const CGnTraceContext traceCreate __asm__("d_093dd4d0");
extern const CGnTraceContext traceDestroy __asm__("d_093dd4dc");
extern const CGnTraceContext traceOpen __asm__("d_093dd4e8");
extern const CGnTraceContext traceCheck __asm__("d_093dd4f4");
extern const CGnTraceContext tracePending __asm__("d_093dd500");
extern const CGnTraceContext traceReadJob __asm__("d_093dd518");
extern const CGnTraceContext traceRead __asm__("d_093dd524");
extern const CGnTraceContext traceExecuteOpen __asm__("d_093dd530");
extern const CGnTraceContext traceExecuteCheck __asm__("d_093dd53c");
extern const CGnTraceContext traceExecuteClose __asm__("d_093dd548");
extern const CGnTraceContext traceCompleteClose __asm__("d_093dd554");

extern const char textIsNotNull[] __asm__("s_093dcef4");
extern const char textCanNotInstantiate[] __asm__("s_093dcf0c");
extern const char textCreate[] __asm__("s_093dcf30");
extern const char textDestroy[] __asm__("s_093dcf90");
extern const char textIsCreated[] __asm__("s_093dcfc4");
extern const char textNotInStateToOpen[] __asm__("s_093dd010");
extern const char textStatus[] __asm__("s_093dd028");
extern const char textCanNotCreateOpenTask[] __asm__("s_093dd030");
extern const char textCanNotAddTask[] __asm__("s_093dd05c");
extern const char textIsReady[] __asm__("s_093dd088");
extern const char textNotInStateToCheck[] __asm__("s_093dd0b0");
extern const char textCanNotCreateCheckTask[] __asm__("s_093dd0c8");
extern const char textPending[] __asm__("s_093dd10c");
extern const char textCanNotCreateCloseTask[] __asm__("s_093dd130");
extern const char textOpen[] __asm__("s_093dd2d0");
extern const char textCanNotOpenFile[] __asm__("s_093dd2e8");
extern const char textHandleMemberValid[] __asm__("s_093dd2fc");
extern const char textCanNotReadHeader[] __asm__("s_093dd30c");
extern const char textCanNotOpenDatabase[] __asm__("s_093dd320");
extern const char textCheck[] __asm__("s_093dd378");
extern const char textReopen[] __asm__("s_093dd390");
extern const char textCanNotReopenFile[] __asm__("s_093dd3ac");
extern const char textHandleValid[] __asm__("s_093dd3c0");
extern const char textCanNotRereadHeader[] __asm__("s_093dd3cc");
extern const char textBroken[] __asm__("s_093dd3e4");
extern const char textClose[] __asm__("s_093dd440");
extern const char textIsClosing[] __asm__("s_093dd478");
extern const char textNotInStateToClose[] __asm__("s_093dd4a0");

inline unsigned long long minimum(unsigned long long a, unsigned long long b)
{
    if (b < a)
        return b;
    return a;
}

static inline unsigned highWord(unsigned long long value)
{
    return value >> 32;
}

static inline unsigned lowWord(long long value)
{
    return value;
}

CGFileResource::CGFileResource(CGFileResourceAdministrator *administrator, const CHBString &name,
                               unsigned long long size, const CHBString &fileName, long long offset)
    : CGResource(name, size), m_administrator(administrator), m_fileName(fileName), m_offset(offset),
      m_mutex(1, 0), m_handle(-1), m_busy(0), m_state(CGFileResourceState::Created)
{
    CGnTraceNull trace;
}

CGFileResource::~CGFileResource()
{
    CGnTraceNull trace;
    m_handle = -1;
    m_busy = 0;
    m_state = CGFileResourceState::Destroyed;
}

bool CGFileResource::create(CGFileResourceAdministrator *administrator, const CGFileResourceDescription &description,
                            CGFileResource *&resource)
{
    int line = 111;
    CGnTraceScope trace(&traceCreate);
    resource = new CGFileResource(administrator, description.m_name, description.m_size, description.m_fileName,
                                  description.m_offset);
    if (!resource) {
        GN_ASSERT(&traceCreate, GnError, line, textIsNotNull, (textCanNotInstantiate));
    } else {
        GN_TRACE(&traceCreate, GnInfo,
                 (textCreate, resource->m_name.c_str(), highWord(resource->m_size), lowWord(resource->m_size),
                  resource->m_fileName.c_str(), highWord(resource->m_offset), lowWord(resource->m_offset)));
        return true;
    }
    return false;
}

void CGFileResource::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnInfo, (textDestroy, m_name.c_str()));
    m_state = CGFileResourceState::Destroyed;
    delete this;
}

bool CGFileResource::open()
{
    CGnTraceScope trace(&traceOpen);
    lockMutex(&m_mutex);
    if (m_handle >= 0 || m_state != CGFileResourceState::Created || m_busy > 0) {
        if (!(m_handle < 0 && m_state == CGFileResourceState::Created && m_busy == 0))
            GN_ASSERT(&traceOpen, GnError, 153, textIsCreated, (textNotInStateToOpen));
    } else {
        CGFileResourceTask *task;
        if (!CGFileResourceTask::create(this, CGFileResourceAction::Open, task)) {
            GN_ASSERT(&traceOpen, GnError, 162, textStatus, (textCanNotCreateOpenTask));
        } else {
            if (!m_administrator->m_taskQueue->addTask(task)) {
                GN_ASSERT(&traceOpen, GnError, 171, textStatus, (textCanNotAddTask));
            } else {
                m_busy++;
                m_state = CGFileResourceState::Opening;
                unlockMutex(&m_mutex);
                return true;
            }
            task->destroy();
        }
    }
    unlockMutex(&m_mutex);
    return false;
}

void CGFileResource::check()
{
    CGnTraceScope trace(&traceCheck);
    lockMutex(&m_mutex);
    if (m_state != CGFileResourceState::Checking && m_state != CGFileResourceState::ClosePending) {
        if (!isReady()) {
            GN_ASSERT(&traceCheck, GnError, 213, textIsReady, (textNotInStateToCheck));
        } else {
            CGFileResourceTask *task;
            if (!CGFileResourceTask::create(this, CGFileResourceAction::Check, task)) {
                GN_ASSERT(&traceCheck, GnError, 222, textStatus, (textCanNotCreateCheckTask));
            } else {
                if (!m_administrator->m_taskQueue->addTask(task)) {
                    GN_ASSERT(&traceCheck, GnError, 231, textStatus, (textCanNotAddTask));
                } else {
                    m_state = CGFileResourceState::Checking;
                    m_busy++;
                    unlockMutex(&m_mutex);
                    return;
                }
                task->destroy();
            }
        }
    }
    unlockMutex(&m_mutex);
}

void CGFileResource::pending()
{
    CGnTraceScope trace(&tracePending);
    if (m_state == CGFileResourceState::ClosePending) {
        if (m_busy > 0) {
            GN_TRACE(&tracePending, GnInfo, (textPending, m_name.c_str(), m_busy));
        } else {
            CGFileResourceTask *task;
            if (!CGFileResourceTask::create(this, CGFileResourceAction::Close, task)) {
                GN_ASSERT(&tracePending, GnError, 778, textStatus, (textCanNotCreateCloseTask));
            } else {
                if (!m_administrator->m_taskQueue->addTask(task)) {
                    GN_ASSERT(&tracePending, GnError, 787, textStatus, (textCanNotAddTask));
                } else {
                    m_busy++;
                    m_state = CGFileResourceState::Closing;
                    return;
                }
                task->destroy();
            }
        }
    }
}

bool CGFileResource::read(int jobIdentifier, long long offset, unsigned length, void *buffer)
{
    CGnTraceScope trace(&traceReadJob);
    bool result = read(offset, length, buffer, false);
    CHeapManagement *heapManagement = m_administrator->m_server->m_heapManagement;
    if (result)
        heapManagement->finishJob(jobIdentifier, 0);
    else
        heapManagement->finishJob(jobIdentifier, 2);
    return result;
}

bool CGFileResource::read(long long offset, unsigned length, void *buffer)
{
    CGnTraceScope trace(&traceRead);
    return read(offset, length, buffer, false);
}

bool CGFileResource::executeOpen(CGFileResourceTask *task)
{
    CGnTraceScope trace(&traceExecuteOpen);
    GN_TRACE(&traceExecuteOpen, GnInfo, (textOpen, m_name.c_str()));
    m_handle = open64(m_fileName.c_str(), OpenLargeFile);
    if (m_handle < 0) {
        GN_ASSERT(&traceExecuteOpen, GnError, 469, textHandleMemberValid, (textCanNotOpenFile));
    } else {
        lockMutex(&m_mutex);
        m_state = CGFileResourceState::Ready;
        unlockMutex(&m_mutex);
        if (!read(0, minimum(m_size, sizeof(m_header)), m_header, true)) {
            GN_ASSERT(&traceExecuteOpen, GnError, 482, textStatus, (textCanNotReadHeader));
        } else if (!m_administrator->open(this)) {
            GN_ASSERT(&traceExecuteOpen, GnError, 491, textStatus, (textCanNotOpenDatabase));
        } else {
            lockMutex(&m_mutex);
            m_busy--;
            pending();
            unlockMutex(&m_mutex);
            return false;
        }
        close(m_handle);
        m_handle = -1;
    }
    lockMutex(&m_mutex);
    m_busy--;
    m_state = CGFileResourceState::ClosePending;
    pending();
    unlockMutex(&m_mutex);
    return false;
}

void CGFileResource::completeOpen(CGFileResourceTask *task)
{
    CGnTraceScope trace(&traceExecuteOpen);
}

bool CGFileResource::executeCheck(CGFileResourceTask *task)
{
    CGnTraceScope trace(&traceExecuteCheck);
    char header[256];
    lockMutex(&m_mutex);
    if (m_state == CGFileResourceState::Checking) {
        unlockMutex(&m_mutex);
        GN_TRACE(&traceExecuteCheck, GnInfo, (textCheck, m_name.c_str()));
        if (!read(0, minimum(m_size, sizeof(header)), header, true)) {
            GN_ASSERT(&traceExecuteCheck, GnError, 567, textStatus, (textCanNotReadHeader));
        } else {
            lockMutex(&m_mutex);
            m_state = CGFileResourceState::Ready;
            m_busy--;
            pending();
            unlockMutex(&m_mutex);
            return false;
        }
        GN_TRACE(&traceExecuteCheck, GnInfo, (textReopen, m_name.c_str()));
        int handle = open64(m_fileName.c_str(), OpenLargeFile);
        if (handle < 0) {
            GN_ASSERT(&traceExecuteCheck, GnError, 598, textHandleValid, (textCanNotReopenFile));
        } else {
            lockMutex(&m_mutex);
            int oldHandle = m_handle;
            m_handle = handle;
            m_state = CGFileResourceState::Ready;
            unlockMutex(&m_mutex);
            if (oldHandle >= 0)
                close(oldHandle);
            if (!read(0, minimum(m_size, sizeof(header)), header, true)) {
                GN_ASSERT(&traceExecuteCheck, GnError, 627, textStatus, (textCanNotRereadHeader));
            } else {
                lockMutex(&m_mutex);
                m_busy--;
                pending();
                unlockMutex(&m_mutex);
                return false;
            }
        }
        GN_TRACE(&traceExecuteCheck, GnInfo, (textBroken, m_name.c_str()));
        lockMutex(&m_mutex);
        m_state = CGFileResourceState::ClosePending;
        m_busy--;
        pending();
        unlockMutex(&m_mutex);
        return false;
    }
    m_busy--;
    pending();
    unlockMutex(&m_mutex);
    return false;
}

void CGFileResource::completeCheck(CGFileResourceTask *task)
{
    CGnTraceNull trace;
}

bool CGFileResource::executeClose(CGFileResourceTask *task)
{
    CGnTraceScope trace(&traceExecuteClose);
    GN_TRACE(&traceExecuteClose, GnInfo, (textClose, m_name.c_str()));
    if (m_handle >= 0)
        ::close(m_handle);
    m_handle = -1;
    m_administrator->close(this);
    return true;
}

void CGFileResource::completeClose(CGFileResourceTask *task)
{
    CGnTraceScope trace(&traceCompleteClose);
    lockMutex(&m_mutex);
    if (m_state != CGFileResourceState::Closing) {
        GN_ASSERT(&traceCompleteClose, GnError, 716, textIsClosing, (textNotInStateToClose));
    } else {
        unlockMutex(&m_mutex);
        m_administrator->destroy(this);
        return;
    }
    unlockMutex(&m_mutex);
}

bool CGFileResource::matches(const CGFileResourceDescription &description)
{
    CGnTraceNull trace;
    bool result = false;
    lockMutex(&m_mutex);
    if (m_state != CGFileResourceState::ClosePending && m_state != CGFileResourceState::Closing
        && m_state != CGFileResourceState::Destroyed) {
        if (description.m_name == m_name && description.m_size == m_size && description.m_fileName == m_fileName
            && description.m_offset == m_offset)
            result = true;
    }
    unlockMutex(&m_mutex);
    return result;
}
