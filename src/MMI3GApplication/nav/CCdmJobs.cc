/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: strncpy=0x0804b1ac */
#pragma interface "CCdmJobs.h"
#include "CCdmJobs.h"
#include "CCdmMultiDatabaseAccess.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

void reportState(int state, const char *text) __asm__("FUN_08e9031c");

extern const CNavTraceChannel cdmWarning __asm__("d_09a5bbf4");

extern const char detachDBText[] __asm__("s_0987ed88");
extern const char executeReadAlignedStartDestText[] __asm__("s_0987edd0");
extern const char executeReadJobReturnsOKText[] __asm__("s_0987ee14");
extern const char executeReadJobReturnsWithText[] __asm__("s_0987ee38");

inline int hasFile(const CCdmDetachJob *job, const CCdmDatabaseFiles::SFile &file, int count)
{
    for (int i = 0; i < count; i++) {
        const CCdmDetachJob::SFile &detached = job->m_files[i];
        if (detached.m_size == file.m_size && detached.m_region == file.m_region)
            return 1;
    }
    return 0;
}

int CCdmDetachJob::execute()
{
    int result = CDM_OK;
    CCdmDatabaseFiles *files = getMultiDatabaseAccess()->getFiles();
    m_count = files->m_count;
    for (int i = 0; i < m_count; i++) {
        m_files[i].m_file = files->m_files[i].m_file;
        m_files[i].m_size = files->m_files[i].m_size;
        m_files[i].m_region = files->m_files[i].m_region;
        strncpy(m_files[i].m_name, files->m_files[i].m_name, NAME_SIZE);
    }
    m_isDetached = result == CDM_OK;
    files->closeFiles();
    reportState(1, detachDBText);
    return result;
}

int CCdmReadJob::init(ECdmUser user, const SCdmFileHandle *file, int start, void *buffer, int length)
{
    if (CDM_UNLIKELY(!file || !buffer))
        return CDM_INVALID_HANDLE;
    m_user = user;
    m_file.set(file);
    m_start = start;
    m_buffer = buffer;
    m_length = length;
    m_isPrepared = 1;
    return CDM_OK;
}

int CCdmReadJob::execute()
{
    int result;
    m_state = STATE_ACTIVE;
    if (!m_buffer || m_start < 0) {
        result = CDM_INVALID_PARAMETER;
    } else {
        CDM_TRACE(cdmInfo, executeReadAlignedStartDestText, getTicks(), m_start, m_buffer, m_length, m_user);
        result = m_file.read(m_start, m_buffer, m_length);
        if (result == 0) {
            CDM_TRACE(cdmInfo, executeReadJobReturnsOKText, getTicks());
            m_state = STATE_DONE;
        }
    }
    if (result != 0) {
        CDM_TRACE(cdmInfo, executeReadJobReturnsWithText, getTicks(), result);
        m_state = STATE_FAILED;
    }
    m_result = result;
    return result;
}
