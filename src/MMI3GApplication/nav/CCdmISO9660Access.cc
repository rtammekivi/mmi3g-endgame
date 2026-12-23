/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 strncmp=0x0804b0cc __sdivsi3_i4=0x08048e3c */
#include "cdmAccessLock.h"
#include "cdmDriver.h"
#include "cdmFileHandle.h"
#include "cdmLock.h"
#include "cdmMutex.h"
#include "cdmTools.h"
#include "cdmTrace.h"

enum EIsoDiscType {
    ISO_DISC_UNKNOWN,
    ISO_DISC_OTHER,
    ISO_DISC_PRIMARY
};

enum {
    ISO_SECTOR_SIZE = 0x800,
    ISO_FIRST_DESCRIPTOR = 16,
    ISO_LAST_DESCRIPTOR = 48,
    ISO_NO_ENTRY = -1
};

struct SIsoDirectoryEntry {
    int isDirectory() const { return (m_flags >> 1) & 1; }

    unsigned char m_length;
    unsigned char m_attributeLength;
    unsigned char m_block[8];
    unsigned char m_size[8];
    unsigned char m_date[7];
    unsigned char m_flags;
    unsigned char m_unitSize;
    unsigned char m_gapSize;
    unsigned char m_volume[4];
    unsigned char m_nameLength;
    char m_name[1];
};

struct SIsoSectorCache {
    unsigned char *getBuffer() { return (unsigned char *)(((unsigned int)m_buffer + 511) & ~511); }
    void clear() { m_sector = -1; }

    int m_sector;
    unsigned char m_buffer[0x200 + ISO_SECTOR_SIZE];
};

struct SIsoMedium {
    SCdmFileHandle m_root;
    int m_changes;
    int m_blockSize;
    char m_label[33];
    int m_rootBlock;
    int m_rootSize;
    SIsoSectorCache m_cache;
};

struct SIsoStatus {
    SCdmLock m_lock;
    int m_state;
    int m_14;
    int m_18;
};

extern SIsoStatus isoStatus __asm__("d_09d1ccd0");
extern volatile int isIsoStatusReady __asm__("d_09a5bc38");
extern SCdmLock isoLabelLock __asm__("d_09d1ccec");
extern SCdmAccessLock isoReadLock __asm__("d_09d1ccfc");
extern char isIsoReadLockReady __asm__("d_09d1ccc8");
extern int isoDiscType __asm__("d_09a5bc3c");
extern SCdmMutex isoConfigMutex __asm__("d_09d1cd10");
extern int isIsoDriverReady __asm__("d_09a5bc40");
extern SCdmDriver *isoResult __asm__("d_09d1cd0c");
extern SCdmDriver isoDriver __asm__("d_09d1cd18");
extern SIsoMedium isoMedium __asm__("d_09d1cd68");
extern SCdmDriver *isoLowerDriver __asm__("d_09d1d7b4");
extern const char emptyText[] __asm__("s_0987a218");
extern const char iSO9660CDMERRJOBCANCELEDText[] __asm__("s_0987a21c");
extern const char iSO9660ReadSectorFailedText[] __asm__("s_0987a23c");
extern const char iSO9660CdmIso9660DriverText[] __asm__("s_0987a2c8");
extern const char iSO9660CdmIso9660DriverText2[] __asm__("s_0987a3e0");
extern const char iSO9660CouldNotReadVolumeText[] __asm__("s_0987a434");
extern const char cD001Text[] __asm__("s_0987a4c0");
extern const char iSO9660InvalidVolumeDescriptorOnText[] __asm__("s_0987a460");
extern const char iSO9660FoundVolumeDescriptorTypeText[] __asm__("s_0987a4c8");
extern const char iSO9660NoPrimaryVolumeDescriptorText[] __asm__("s_0987a494");
extern const char iSO9660PrimaryVolumeDescriptorFoundText[] __asm__("s_0987a50c");
extern const char iSO9660BlockSizeRootdirAtText[] __asm__("s_0987a544");
extern const char tooManyNonPrimaryVolumeText[] __asm__("s_0987a584");
extern const char iSO9660UnknownCDTypeVersuchErneuterText[] __asm__("s_0987a320");
extern const char iSO9660WrongCDTypeVersuchErneuterText[] __asm__("s_0987a358");
extern const char rootHandleNoMoreValidText[] __asm__("s_0987a390");
extern const char iSO9660AbbruchDerCDErkennungWegenText[] __asm__("s_0987a3ac");
extern const char iSO9660CDErkennungFehlgeschlagenCDTypeText[] __asm__("s_0987a62c");
extern const char iSO9660FunctionReturnsWrongCdTypeText[] __asm__("s_0987a664");
extern const char illegalParsText[] __asm__("s_0987a68c");
extern const char noExtensionsText[] __asm__("s_0987a714");
extern const char readSectorFailedText[] __asm__("s_0987a790");
extern const char couldNotReadDirentryText[] __asm__("s_0987a91c");
extern const char filesizeIsNegativeText[] __asm__("s_0987a9a4");
extern const char rootdirText[] __asm__("s_0987a9bc");
extern const char invalidTypeText[] __asm__("s_0987a9c8");
extern const char iteratorNULLText[] __asm__("s_0987aa48");
extern const char iSO9660DirectoryHandleIsInvalidText[] __asm__("s_0987aac4");
extern const char beyondEodText[] __asm__("s_0987aaec");
extern const char getNextEntryFileHandleText[] __asm__("s_0987aaf8");
extern const char invalidFileHandleText[] __asm__("s_0987ab1c");
extern const char noValidFileHandleText[] __asm__("s_0987aba0");
extern const char reducingReadLengthToFileText[] __asm__("s_0987ac24");
extern const char iSO9660PointerToDriverIsNULLText[] __asm__("s_0987acd8");
extern const char iSO9660rootHandleIsNoMoreText[] __asm__("s_0987acfc");
extern const char configIso9660CannotLockMutexText[] __asm__("s_0987ad2c");
extern const char cdmGetSingleFileCdText[] __asm__("s_0987ad50");
extern const char driverInitializedText[] __asm__("s_0987ade4");
extern const char configIso9660CannotUnlockMutexText[] __asm__("s_0987adf8");
extern "C" void *memset(void *target, int value, unsigned int size);
extern "C" void *memcpy(void *target, const void *source, unsigned int size);
extern "C" int strncmp(const char *first, const char *second, unsigned int size);

SIsoStatus *getIsoStatus() __asm__("FUN_08e92208");
const unsigned char *readIsoSector(SCdmDriver *driver, int sector) __asm__("FUN_08e92268");
void clearIsoDisc(SCdmDriver *driver, const char *reason) __asm__("FUN_08e92320");
SIsoMedium *getIsoMedium(SCdmDriver *driver) __asm__("FUN_08e923b4");
const SIsoDirectoryEntry *readIsoData(SCdmDriver *driver, int block, int size, int offset, const unsigned char **end)
    __asm__("FUN_08e926cc");
const SCdmDriverProperties *getIsoDriverProperties(SCdmDriver *driver) __asm__("FUN_08e92830");
void updateIso(SCdmDriver *driver) __asm__("FUN_08e92858");
int openIsoRoot(SCdmDriver *driver, SCdmFileHandle *root) __asm__("FUN_08e92888");
int openIsoFile(SCdmDriver *driver, SCdmFileHandle *file) __asm__("FUN_08e92904");
int resetIsoRoot(SCdmDriver *driver) __asm__("FUN_08e92394");
int getIsoHandleType(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e929a8");
int getIsoInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes) __asm__("FUN_08e929f4");
int getIsoParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent) __asm__("FUN_08e92bf8");
int rewindIso(SCdmDriver *driver, SCdmDirectoryIterator *iterator) __asm__("FUN_08e92d4c");
int getNextIso(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file) __asm__("FUN_08e92d98");
int readIso(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
    __asm__("FUN_08e92f7c");
void ejectIso(SCdmDriver *driver, const SCdmFileHandle *root) __asm__("FUN_08e93108");
void cancelIso(SCdmDriver *driver) __asm__("FUN_08e931b4");
void getIsoState(SCdmDriver *driver, SCdmDriverState *state) __asm__("FUN_08e931d4");
int checkIsoReadability(SCdmDriver *driver) __asm__("FUN_08e93258");
SCdmDriver *getIsoDriver() __asm__("FUN_08e93278");
void dumpIsoDescriptor(const CNavTraceChannel &channel, const void *data, int size, int sector)
    __asm__("FUN_08e94ec8");
SCdmDriver *getSingleFileDriver() __asm__("FUN_08e9b9b0");
const char *getDiscStateName(int state) __asm__("FUN_08e991c0");
int searchCdmFile(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name, int mode)
    __asm__("FUN_08e9ba24");

static inline int getNextOffset(const SIsoDirectoryEntry *entry, const unsigned char *end)
{
    const unsigned char *data = (const unsigned char *)entry;
    int length = data[0];
    while (data[length] == 0 && data + length < end)
        length++;
    return length;
}

static inline int isMediumMissing(int state)
{
    return CDM_UNLIKELY(state == 1 || state == 9) || state == 10 || CDM_UNLIKELY(state == 11);
}

SIsoStatus *getIsoStatus()
{
    SIsoStatus *status = &isoStatus;
    if (!isIsoStatusReady) {
        int locked = lockCdm(&isoStatus.m_lock, emptyText);
        if (!isIsoStatusReady) {
            status->m_state = 0;
            status->m_14 = 0;
            status->m_18 = 0;
            isIsoStatusReady = 1;
        }
        if (locked >= 0)
            unlockCdm(&isoStatus.m_lock, emptyText);
    }
    return &isoStatus;
}


const unsigned char *readIsoSector(SCdmDriver *driver, int sector)
{
    long long offset = sector;
    offset *= ISO_SECTOR_SIZE;
    if (!driver)
        return 0;
    SIsoMedium *medium = (SIsoMedium *)driver->m_data.m_extension;
    unsigned char *buffer = medium->m_cache.getBuffer();
    if (sector == medium->m_cache.m_sector)
        return buffer;
    medium->m_cache.m_sector = 0;
    int result = readCdmSectors(&medium->m_root, offset, buffer, ISO_SECTOR_SIZE);
    if (result != 0) {
        if (result == CDM_JOB_CANCELED) {
            CDM_TRACE(cdmInfo, iSO9660CDMERRJOBCANCELEDText);
        } else {
            short error = result;
            if (error)
                CDM_TRACE(cdmFileFatal, iSO9660ReadSectorFailedText, error, 0xdf);
        }
        return 0;
    }
    medium->m_cache.m_sector = sector;
    return buffer;
}

void clearIsoDisc(SCdmDriver *driver, const char *reason)
{
    SIsoStatus *status = getIsoStatus();
    if (driver) {
        SIsoMedium *medium = (SIsoMedium *)driver->m_data.m_extension;
        CDM_TRACE(cdmInfo, iSO9660CdmIso9660DriverText, reason);
        clearCdmFileHandle(&medium->m_root, 0);
        medium->m_changes++;
        medium->m_blockSize = 0;
        medium->m_label[0] = 0;
        medium->m_rootBlock = 0;
        medium->m_rootSize = 0;
        status->m_state = 1;
        medium->m_cache.clear();
    }
}

static inline int readVolumeDescriptor(SCdmDriver *driver)
{
    if (!driver) {
        CDM_TRACE(cdmFatal, iSO9660CdmIso9660DriverText2);
        return ISO_DISC_UNKNOWN;
    }
    SIsoMedium *medium = (SIsoMedium *)driver->m_data.m_extension;
    int sector = ISO_FIRST_DESCRIPTOR;
    do {
        const unsigned char *descriptor = readIsoSector(driver, sector);
        if (!descriptor) {
            CDM_TRACE(cdmInfo, iSO9660CouldNotReadVolumeText);
            return ISO_DISC_UNKNOWN;
        }
        dumpIsoDescriptor(cdmInfo, descriptor, 0x100, sector);
        unsigned char type = descriptor[0];
        if (strncmp((const char *)descriptor + 1, cD001Text, 5) != 0) {
            CDM_TRACE(cdmInfo, iSO9660InvalidVolumeDescriptorOnText, sector);
            return ISO_DISC_OTHER;
        }
        CDM_TRACE(cdmInfo, iSO9660FoundVolumeDescriptorTypeText, type, descriptor[6], sector);
        if (type == 0xff) {
            CDM_TRACE(cdmInfo, iSO9660NoPrimaryVolumeDescriptorText);
            return ISO_DISC_OTHER;
        }
        if (type == 1) {
            int locked = lockCdm(&isoLabelLock, emptyText);
            memcpy(medium->m_label, descriptor + 40, 32);
            medium->m_label[32] = 0;
            medium->m_blockSize = readBothEndian16(descriptor + 0x80);
            medium->m_rootBlock = readBothEndian32(descriptor + 0x9e);
            medium->m_rootSize = readBothEndian32(descriptor + 0xa6);
            medium->m_changes++;
            if (locked >= 0)
                unlockCdm(&isoLabelLock, emptyText);
            CDM_TRACE(cdmInfo, iSO9660PrimaryVolumeDescriptorFoundText, medium->m_label);
            CDM_TRACE(cdmInfo, iSO9660BlockSizeRootdirAtText, medium->m_blockSize, medium->m_rootBlock, medium->m_rootSize);
            return ISO_DISC_PRIMARY;
        }
        sector++;
    } while (sector <= ISO_LAST_DESCRIPTOR);
    CDM_TRACE(cdmFileFatal, tooManyNonPrimaryVolumeText, -1, 0x192);
    return ISO_DISC_OTHER;
}

SIsoMedium *getIsoMedium(SCdmDriver *driver)
{
    SIsoStatus *status = getIsoStatus();
    if (!driver || !driver->m_data.m_lower)
        return 0;
    SIsoMedium *medium = (SIsoMedium *)driver->m_data.m_extension;
    if (getCdmHandleType(&medium->m_root) == CDM_HANDLE_FILE) {
        switch (isoDiscType) {
        case ISO_DISC_OTHER:
            return 0;
        case ISO_DISC_PRIMARY:
            return medium;
        case ISO_DISC_UNKNOWN:
            CDM_TRACE(cdmInfo, iSO9660UnknownCDTypeVersuchErneuterText);
            break;
        default:
            CDM_TRACE(cdmInfo, iSO9660WrongCDTypeVersuchErneuterText);
            break;
        }
    }
    if (medium->m_root.m_driver)
        clearIsoDisc(driver, rootHandleNoMoreValidText);
    if (driver->m_data.m_lower->m_openRoot(driver->m_data.m_lower, &medium->m_root) != 0) {
        medium->m_root.m_driver = 0;
        return 0;
    }
    SCdmDriverState state;
    driver->m_data.m_lower->m_getState(driver->m_data.m_lower, &state);
    if (isMediumMissing(state.m_state)) {
        CDM_TRACE(cdmInfo, iSO9660AbbruchDerCDErkennungWegenText, getDiscStateName(state.m_state));
        return 0;
    }
    int discType = readVolumeDescriptor(driver);
    isoDiscType = discType;
    switch (discType) {
    case ISO_DISC_UNKNOWN:
        CDM_TRACE(cdmInfo, iSO9660CDErkennungFehlgeschlagenCDTypeText);
        medium = 0;
        break;
    case ISO_DISC_OTHER: {
        int locked = lockCdm(&status->m_lock, 0);
        status->m_state = 5;
        if (locked >= 0)
            unlockCdm(&status->m_lock, 0);
        medium = 0;
        break;
    }
    case ISO_DISC_PRIMARY: {
        int locked = lockCdm(&status->m_lock, emptyText);
        status->m_state = 4;
        if (locked >= 0)
            unlockCdm(&status->m_lock, emptyText);
        break;
    }
    default:
        CDM_TRACE(cdmError, iSO9660FunctionReturnsWrongCdTypeText);
        medium = 0;
        break;
    }
    return medium;
}

const SIsoDirectoryEntry *readIsoData(SCdmDriver *driver, int block, int size, int offset, const unsigned char **end)
{
    if (!isIsoReadLockReady) {
        initCdmAccessLock(&isoReadLock);
        isIsoReadLockReady = 1;
    }
    acquireCdmAccessLock(&isoReadLock, emptyText);
    if (CDM_UNLIKELY(offset < 0 || size <= 0 || offset >= size)) {
        CDM_TRACE(cdmFileFatal, illegalParsText, -22, 0x22b, block, size, offset);
        releaseCdmAccessLock(&isoReadLock, emptyText);
        return 0;
    }
    SIsoMedium *medium = getIsoMedium(driver);
    if (!medium) {
        CDM_TRACE(cdmFileFatal, noExtensionsText, -1, 0x233);
        releaseCdmAccessLock(&isoReadLock, emptyText);
        return 0;
    }
    while (offset >= medium->m_blockSize) {
        offset -= medium->m_blockSize;
        block++;
    }
    int blocks = ISO_SECTOR_SIZE / medium->m_blockSize;
    int sector = block / blocks;
    const unsigned char *data = readIsoSector(driver, sector);
    if (!data) {
        CDM_TRACE(cdmFileFatal, readSectorFailedText, -1, 0x24a, sector);
        releaseCdmAccessLock(&isoReadLock, emptyText);
        return 0;
    }
    if (end)
        *end = data + ISO_SECTOR_SIZE;
    data += medium->m_blockSize * (block - sector * blocks);
    data += offset;
    releaseCdmAccessLock(&isoReadLock, emptyText);
    return (const SIsoDirectoryEntry *)data;
}

int getIsoInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes)
{
    if (type)
        *type = 0;
    if (CDM_UNLIKELY(name && size))
        *name = 0;
    if (length)
        *length = 0;
    if (attributes)
        *attributes = 0;
    int handleType = getIsoHandleType(driver, file);
    if (type)
        *type = handleType;
    switch (handleType) {
    case CDM_HANDLE_INVALID:
        return CDM_FAILED;
    case CDM_HANDLE_FILE: {
        const SIsoDirectoryEntry *entry = readIsoData(driver, file->m_first, file->m_second, file->m_entry, 0);
        if (!entry) {
            CDM_TRACE(cdmFileFatal, couldNotReadDirentryText, -1, 0x328);
            return CDM_FAILED;
        }
        if (name)
            copyCdmText(name, entry->m_name, size, entry->m_nameLength);
        if (length) {
            *length = readBothEndian32(entry->m_size);
            if (*length < 0) {
                CDM_TRACE(cdmError, filesizeIsNegativeText);
                return CDM_INVALID_PARAMETER;
            }
        }
        return 0;
    }
    case CDM_HANDLE_DIRECTORY: {
        if (CDM_UNLIKELY(!name || !driver))
            return 0;
        SCdmFileHandle parent;
        int result = driver->m_getParent(driver, file, &parent);
        if (result != 0) {
            if (result == CDM_NO_ENTRY)
                return copyCdmName(name, size, rootdirText, -1);
            return result;
        }
        int offset = 0;
        for (;;) {
            const unsigned char *end;
            const SIsoDirectoryEntry *entry = readIsoData(driver, parent.m_first, parent.m_second, offset, &end);
            if (!entry)
                break;
            int block = readBothEndian32(entry->m_block);
            int blockSize = readBothEndian32(entry->m_size);
            if (block == file->m_first && blockSize == file->m_second) {
                parent.m_entry = offset;
                return getCdmFileName(&parent, name, size);
            }
            offset += getNextOffset(entry, end);
        }
        CDM_TRACE(cdmFileFatal, couldNotReadDirentryText, -1, 0x374);
        return CDM_FAILED;
    }
    default:
        CDM_TRACE(cdmFileFatal, invalidTypeText, -20, 0x39b, handleType);
        return CDM_INTERNAL_ERROR;
    }
}

int getIsoParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent)
{
    if (CDM_UNLIKELY(!file || !parent))
        return CDM_INVALID_HANDLE;
    clearCdmFileHandle(parent, 0);
    int handleType = getIsoHandleType(driver, file);
    switch (handleType) {
    case CDM_HANDLE_INVALID:
        return CDM_FAILED;
    case CDM_HANDLE_FILE:
        *parent = *file;
        parent->m_entry = ISO_NO_ENTRY;
        return 0;
    case CDM_HANDLE_DIRECTORY: {
        int offset = 0;
        const unsigned char *end;
        const SIsoDirectoryEntry *entry;
        for (;;) {
            entry = readIsoData(driver, file->m_first, file->m_second, offset, &end);
            if (!entry)
                break;
            if (entry->m_name[0] == 1 && entry->isDirectory()) {
                int block = readBothEndian32(entry->m_block);
                int size = readBothEndian32(entry->m_size);
                if (block == file->m_first && size == file->m_second)
                    return CDM_NO_ENTRY;
                *parent = *file;
                parent->m_first = block;
                parent->m_entry = ISO_NO_ENTRY;
                parent->m_second = size;
                return 0;
            }
            offset += getNextOffset(entry, end);
        }
        CDM_TRACE(cdmFileFatal, couldNotReadDirentryText, -1, 0x3cd);
        return CDM_FAILED;
    }
    default:
        CDM_TRACE(cdmFileFatal, invalidTypeText, -20, 0x3fe, handleType);
        return CDM_INTERNAL_ERROR;
    }
}

int getNextIso(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file)
{
    if (!iterator) {
        CDM_TRACE(cdmFileFatal, iteratorNULLText, -21, 0x41d);
        return CDM_INVALID_HANDLE;
    }
    if (getIsoHandleType(driver, &iterator->m_directory) != CDM_HANDLE_DIRECTORY) {
        CDM_TRACE(cdmInfo, iSO9660DirectoryHandleIsInvalidText);
        return CDM_MEDIUM_CHANGED;
    }
    if (iterator->m_position < 0) {
        iterator->m_position = 0;
        for (;;) {
            const unsigned char *end;
            const SIsoDirectoryEntry *entry = readIsoData(driver, iterator->m_directory.m_first,
                iterator->m_directory.m_second, iterator->m_position, &end);
            if (!entry) {
                iterator->m_position = iterator->m_directory.m_second;
                CDM_TRACE(cdmFileFatal, couldNotReadDirentryText, -1, 0x43f);
                return CDM_FAILED;
            }
            if ((unsigned char)entry->m_name[0] > 1)
                break;
            iterator->m_position += getNextOffset(entry, end);
        }
    } else {
        if (iterator->m_position >= iterator->m_directory.m_second) {
            CDM_TRACE(cdmError, beyondEodText);
            return CDM_FAILED;
        }
        const unsigned char *end;
        const SIsoDirectoryEntry *entry = readIsoData(driver, iterator->m_directory.m_first,
            iterator->m_directory.m_second, iterator->m_position, &end);
        if (!entry) {
            iterator->m_position = iterator->m_directory.m_second;
            CDM_TRACE(cdmFileFatal, couldNotReadDirentryText, -1, 0x46b);
            return CDM_FAILED;
        }
        const unsigned char *data = (const unsigned char *)entry;
        int length = data[0];
        while (data[length] == 0 && data + length < end)
            length++;
        iterator->m_position += length;
    }
    if (iterator->m_position >= iterator->m_directory.m_second)
        return CDM_NO_ENTRY;
    const SIsoDirectoryEntry *entry = readIsoData(driver, iterator->m_directory.m_first,
        iterator->m_directory.m_second, iterator->m_position, 0);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, couldNotReadDirentryText, -1, 0x486);
        return CDM_FAILED;
    }
    if (file) {
        *file = iterator->m_directory;
        if (entry->isDirectory()) {
            file->m_entry = ISO_NO_ENTRY;
            file->m_first = readBothEndian32(entry->m_block);
            file->m_second = readBothEndian32(entry->m_size);
        } else {
            file->m_entry = iterator->m_position;
        }
    } else {
        CDM_TRACE(cdmError, getNextEntryFileHandleText);
    }
    return 0;
}

int readIso(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
{
    SIsoMedium *medium = getIsoMedium(driver);
    if (!medium) {
        CDM_TRACE(cdmFileFatal, noExtensionsText, -1, 0x4b6);
        return CDM_FAILED;
    }
    if (!file) {
        CDM_TRACE(cdmFileFatal, invalidFileHandleText, -1, 0x4bc);
        return CDM_FAILED;
    }
    if (getIsoHandleType(driver, file) != CDM_HANDLE_FILE) {
        CDM_TRACE(cdmFileFatal, noValidFileHandleText, -1, 0x4c2);
        return CDM_FAILED;
    }
    const SIsoDirectoryEntry *entry = readIsoData(driver, file->m_first, file->m_second, file->m_entry, 0);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, couldNotReadDirentryText, -1, 0x4c9);
        return CDM_FAILED;
    }
    int block = readBothEndian32(entry->m_block);
    int size = readBothEndian32(entry->m_size);
    long long start = block;
    start *= medium->m_blockSize;
    if (offset + length >= size + ISO_SECTOR_SIZE) {
        CDM_TRACE(cdmFileFatal, reducingReadLengthToFileText, -1, 0x4de, offset, length, size);
        length = size;
    }
    return readCdmSectors(&medium->m_root, start + offset, buffer, length);
}

void ejectIso(SCdmDriver *driver, const SCdmFileHandle *root)
{
    if (!driver || !driver->m_data.m_lower) {
        CDM_TRACE(cdmFatal, iSO9660PointerToDriverIsNULLText);
        return;
    }
    if (root) {
        SIsoMedium *medium = getIsoMedium(driver);
        if (!medium) {
            CDM_TRACE(cdmFileFatal, noExtensionsText, -1, 0x504);
            return;
        }
        if (medium->m_changes != root->m_medium) {
            CDM_TRACE(cdmInfo, iSO9660rootHandleIsNoMoreText);
            return;
        }
        driver->m_data.m_lower->m_eject(driver->m_data.m_lower, &medium->m_root);
    } else {
        driver->m_data.m_lower->m_eject(driver->m_data.m_lower, 0);
    }
}

void getIsoState(SCdmDriver *driver, SCdmDriverState *state)
{
    SIsoStatus *status = getIsoStatus();
    if (CDM_UNLIKELY(!state || !driver))
        return;
    if (!driver->m_data.m_lower)
        return;
    driver->m_data.m_lower->m_getState(driver->m_data.m_lower, state);
    if (isMediumMissing(state->m_state))
        return;
    if (status->m_state == 5)
        state->m_state = status->m_state;
    else if (CDM_UNLIKELY(state->m_state == 0 || state->m_state == 2) && status->m_state == 4)
        state->m_state = status->m_state;
}

SCdmDriver *getIsoDriver()
{
    if (createCdmMutex(&isoConfigMutex) != 0 || acquireCdmMutex(&isoConfigMutex) != 0) {
        CDM_TRACE(cdmError, configIso9660CannotLockMutexText);
        return 0;
    }
    if (!isIsoDriverReady) {
        SCdmDriver *lower = getSingleFileDriver();
        isoLowerDriver = lower;
        if (!lower) {
            CDM_TRACE(cdmFileFatal, cdmGetSingleFileCdText, -1, 0x5bd);
            isoResult = 0;
        } else {
            SIsoMedium *medium = &isoMedium;
            memset(&isoDriver, 0, sizeof(isoDriver));
            isoDriver.m_getProperties = getIsoDriverProperties;
            isoDriver.m_update = updateIso;
            isoDriver.m_openRoot = openIsoRoot;
            isoDriver.m_openFile = openIsoFile;
            isoDriver.m_getHandleType = getIsoHandleType;
            isoDriver.m_getInfo = getIsoInfo;
            isoDriver.m_getParent = getIsoParent;
            isoDriver.m_rewind = rewindIso;
            isoDriver.m_getNext = getNextIso;
            isoDriver.m_read = readIso;
            isoDriver.m_eject = ejectIso;
            isoDriver.m_cancel = cancelIso;
            isoDriver.m_getState = getIsoState;
            isoDriver.m_checkReadability = checkIsoReadability;
            isoDriver.m_reset = resetIsoRoot;
            isoDriver.m_search = searchCdmFile;
            isoDriver.m_data.m_extension = medium;
            isoDriver.m_data.m_lower = lower;
            medium->m_changes = 0;
            clearIsoDisc(&isoDriver, driverInitializedText);
            isoResult = &isoDriver;
            isIsoDriverReady = 1;
        }
    }
    if (releaseCdmMutex(&isoConfigMutex) != 0)
        CDM_TRACE(cdmFatal, configIso9660CannotUnlockMutexText);
    return isoResult;
}
