/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN13CGMmeJobEventC1E9EJobEventRK8CHBJobId10EJobResulty=0x083e97f4 _ZN13CGMmeJobEventC1ERKS_=0x083e9820 _ZTV13CGMmeJobEvent=0x094ff9a0 memcpy=0x08049910 */
#include "CGMmeJobEvent.h"

extern const char sEventUnknown[] __asm__("s_094ff9b0");
extern const char sEventDeleteFolder[] __asm__("s_094ff9c0");
extern const char sEventDeleteMultipleFiles[] __asm__("s_094ff9d8");
extern const char sEventDeleteFileDeleted[] __asm__("s_094ff9f8");
extern const char sEventDeleteFileFailed[] __asm__("s_094ffa18");
extern const char sEventMmeDead[] __asm__("s_094ffa38");
extern const char sResultUnknown[] __asm__("s_094ffa4c");
extern const char sResultOkContinue[] __asm__("s_094ffa5c");
extern const char sResultOkComplete[] __asm__("s_094ffa74");
extern const char sResultErrorContinue[] __asm__("s_094ffa8c");
extern const char sResultErrorComplete[] __asm__("s_094ffaa8");
extern const char sResultErrorUnrecoverable[] __asm__("s_094ffac4");
extern const char sResultErrorFolderNotEmpty[] __asm__("s_094ffae4");
extern const char sResultErrorFolderDoesNotExist[] __asm__("s_094ffb08");
extern const char sResultAborted[] __asm__("s_094ffb30");

CGMmeJobEvent::CGMmeJobEvent(EJobEvent type, const CHBJobId &id, EJobResult result, unsigned long long fileId)
    : m_type(type), m_id(id), m_result(result)
{
    *(unsigned long long *)m_data.m_fileId = fileId;
}

CGMmeJobEvent::CGMmeJobEvent(const CGMmeJobEvent &other)
    : m_type(other.m_type), m_id(other.m_id), m_result(other.m_result)
{
    m_data = other.m_data;
}

const char *CGMmeJobEvent::typeName() const
{
    switch (m_type) {
    case JOB_EVENT_DELETE_FOLDER:
        return sEventDeleteFolder;
    case JOB_EVENT_DELETE_MULTIPLE_FILES:
        return sEventDeleteMultipleFiles;
    case JOB_EVENT_DELETE_FILE_DELETED:
        return sEventDeleteFileDeleted;
    case JOB_EVENT_DELETE_FILE_FAILED:
        return sEventDeleteFileFailed;
    case JOB_EVENT_MME_DEAD:
        return sEventMmeDead;
    }
    return sEventUnknown;
}

const char *CGMmeJobEvent::resultName() const
{
    switch (m_result) {
    case JOB_RESULT_OK_CONTINUE:
        return sResultOkContinue;
    case JOB_RESULT_OK_COMPLETE:
        return sResultOkComplete;
    case JOB_RESULT_ERROR_CONTINUE:
        return sResultErrorContinue;
    case JOB_RESULT_ERROR_COMPLETE:
        return sResultErrorComplete;
    case JOB_RESULT_ERROR_UNRECOVERABLE:
        return sResultErrorUnrecoverable;
    case JOB_RESULT_ERROR_FOLDER_NOT_EMPTY:
        return sResultErrorFolderNotEmpty;
    case JOB_RESULT_ERROR_FOLDER_DOES_NOT_EXIST:
        return sResultErrorFolderDoesNotExist;
    case JOB_RESULT_ABORTED:
        return sResultAborted;
    }
    return sResultUnknown;
}

CHBJobId CGMmeJobEvent::jobId() const
{
    return m_id;
}
