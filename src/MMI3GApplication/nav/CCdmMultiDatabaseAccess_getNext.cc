/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-if-conversion -fno-if-conversion2 */
#include "CCdmMultiDatabaseAccess.h"
#include "cdmTrace.h"

extern const char rewindDirectoryIteratorCalledWithText[] __asm__("s_09879f80");
extern const char driverInIteratorDoesnotCorrespondText[] __asm__("s_09879fb8");
extern const char iteratorOutOfRangeText[] __asm__("s_0987a0a0");

int CCdmMultiDatabaseAccess::getNext(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file)
{
    if (CDM_UNLIKELY(!driver || !iterator || !file)) {
        CDM_TRACE(cdmFatal, rewindDirectoryIteratorCalledWithText);
        return CDM_INVALID_HANDLE;
    }
    if (driver != iterator->m_driver) {
        CDM_TRACE(cdmError, driverInIteratorDoesnotCorrespondText);
        return CDM_INVALID_HANDLE;
    }
    int pos = iterator->m_position;
    if (pos < -1 || driver->m_data.m_entries < pos) {
        CDM_TRACE(cdmError, iteratorOutOfRangeText);
        return CDM_FAILED;
    }
    int last = driver->m_data.m_entries - 1;
    if (last < pos) {
        CDM_TRACE(cdmError, iteratorOutOfRangeText);
        return CDM_FAILED;
    }
    if (last == pos)
        return -102;
    if (m_files.getCount() == 0)
        return -102;
    if (last > pos) {
        iterator->m_position = pos + 1;
        clearCdmFileHandle(file, driver);
        file->m_medium = m_state.m_changes;
        file->m_entry = 2;
        file->m_first = iterator->m_position;
    }
    return 0;
}
