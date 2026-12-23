/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc */
#include "cdmSingleFileDriver.h"
#include "cdmFileHandle.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

long long getRemainder(long long value, unsigned int alignment) __asm__("FUN_08e9b784");

extern const char handleNULLText[] __asm__("s_0987e1d0");
extern const char getInfoOfHandleForText[] __asm__("s_0987e250");
extern const char invalidFileHandleText[] __asm__("s_0987e434");
extern const char getDriverPropertiesFailedText[] __asm__("s_0987e4bc");
extern const char misalignedParametersText[] __asm__("s_0987e550");

static inline SCdmSingleFile *getSingleFile(SCdmDriver *driver)
{
    return (SCdmSingleFile *)driver->m_data.m_extension;
}

int openSingleFileRoot(SCdmDriver *driver, SCdmFileHandle *root)
{
    if (!driver)
        return CDM_FAILED;
    SCdmSingleFile *file = getSingleFile(driver);
    if (!root) {
        CDM_TRACE(cdmFileFatal, handleNULLText, CDM_INVALID_HANDLE, 60);
        return CDM_INVALID_HANDLE;
    }
    SCdmDriverState state;
    file->m_getState(driver, &state);
    switch (state.m_state) {
    case 1:
    case 3:
        file->m_changeTicks = 0;
        clearCdmFileHandle(root, 0);
        return CDM_MEDIUM_CHANGED;
    case 0:
    case 2:
        if (!file->m_changeTicks) {
            file->m_changeTicks = getTicks();
        } else if (getTicks() - file->m_changeTicks > 1000 && getTicks() - file->m_changeTicks < 2000) {
            clearCdmFileHandle(root, driver);
            root->m_medium = file->m_getMedium(driver);
            return CDM_OK;
        }
        clearCdmFileHandle(root, 0);
        return CDM_MEDIUM_CHANGED;
    case 9:
    case 10:
        file->m_changeTicks = 0;
        clearCdmFileHandle(root, 0);
        return CDM_MEDIUM_CHANGED;
    default:
        file->m_changeTicks = 0;
        break;
    }
    clearCdmFileHandle(root, driver);
    root->m_medium = file->m_getMedium(driver);
    return CDM_OK;
}

int getSingleFileInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes)
{
    if (type)
        *type = CDM_HANDLE_INVALID;
    if (CDM_UNLIKELY(name && size))
        *name = 0;
    if (length)
        *length = 0;
    if (attributes)
        *attributes = 0;
    int kind = getSingleFileHandleType(driver, file);
    if (kind != CDM_HANDLE_FILE)
        return CDM_FAILED;
    if (type)
        *type = kind;
    if (length) {
        CDM_TRACE(cdmFileFatal, getInfoOfHandleForText, -1, 0xf3);
        return CDM_FAILED;
    }
    return CDM_OK;
}

int getSingleFileParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent)
{
    clearCdmFileHandle(parent, 0);
    return getSingleFileHandleType(driver, file) == CDM_HANDLE_FILE ? CDM_NO_ENTRY : CDM_FAILED;
}

long long getRemainder(long long value, unsigned int alignment)
{
    if (!alignment)
        return 0;
    return value & (alignment - 1);
}

int readSingleFile(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
{
    if (!driver)
        return CDM_FAILED;
    SCdmSingleFile *singleFile = getSingleFile(driver);
    if (!file || file->m_driver != driver) {
        CDM_TRACE(cdmFileFatal, invalidFileHandleText, CDM_INVALID_HANDLE, 0x13c);
        return CDM_INVALID_HANDLE;
    }
    const SCdmDriverProperties *properties = driver->m_getProperties(driver);
    if (!properties) {
        CDM_TRACE(cdmFileFatal, getDriverPropertiesFailedText, -1, 0x149);
        return CDM_FAILED;
    }
    int misalignment = 0;
    if (getRemainder(offset, properties->m_offsetAlignment))
        misalignment = 1;
    if (getRemainder(length, properties->m_lengthAlignment))
        misalignment |= 2;
    if (getRemainder((int)buffer, properties->m_bufferAlignment))
        misalignment |= 4;
    if (misalignment) {
        CDM_TRACE(cdmFileFatal, misalignedParametersText, CDM_INVALID_PARAMETER, 0x15d, offset, length, buffer, misalignment);
        return CDM_INVALID_PARAMETER;
    }
    return singleFile->m_read(driver, file->m_medium, offset, buffer, length);
}

void initSingleFileDriver(SCdmDriver *driver, SCdmSingleFile *file)
{
    if (!driver)
        return;
    memset(driver, 0, sizeof(*driver));
    if (!file)
        return;
    file->m_changeTicks = 0;
    driver->m_getProperties = file->m_getProperties;
    driver->m_update = file->m_update;
    driver->m_openRoot = openSingleFileRoot;
    driver->m_reset = (int (*)(SCdmDriver *))resetSingleFile;
    driver->m_getHandleType = getSingleFileHandleType;
    driver->m_getInfo = getSingleFileInfo;
    driver->m_getParent = getSingleFileParent;
    driver->m_rewind = rewindSingleFile;
    driver->m_getNext = getNextSingleFile;
    driver->m_read = readSingleFile;
    driver->m_eject = ejectSingleFile;
    driver->m_cancel = file->m_cancel;
    driver->m_getState = file->m_getState;
    driver->m_checkReadability = file->m_checkReadability;
    driver->m_data.m_extension = file;
}
