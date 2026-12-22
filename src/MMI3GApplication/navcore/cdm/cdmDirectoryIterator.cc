/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 _ZN21TCdmDirectoryIteratorC1ERK21SCdmDirectoryIterator=0x08e8c540 _ZN21TCdmDirectoryIteratorD1Ev=0x08e8c560 _ZN14TCdmFileHandleC1ERK14SCdmFileHandle=0x08e8c598 _ZN14TCdmFileHandleD1Ev=0x08e8c5b8 _ZN23TCdmDirectoryPositionerC1Ev=0x08e8c914 _ZN23TCdmDirectoryPositionerC1ERK21SCdmDirectoryIterator=0x08e8c4b0 _ZN23TCdmDirectoryPositionerD1Ev=0x08e8c478 */
enum { CdmInvalidHandle = -21, NextEntry = 1, SearchEntry = 3 };

struct SCdmDriver;
struct SCdmDirectoryIterator;

struct SCdmFileHandle {
    const SCdmDriver *m_driver;
    int m_4[4];
};

struct SCdmDirectoryIterator {
    const SCdmDriver *m_driver;
    SCdmFileHandle m_directory;
    int m_position;
    int m_28[6];
};

struct SCdmDriver {
    int m_0[6];
    int (*m_getInfo)(const SCdmDriver *driver, const SCdmFileHandle *handle, void *device, char *name, int nameSize,
                     unsigned *size, void *position);
    int (*m_findEntry)(const SCdmDriver *driver, SCdmDirectoryIterator *iterator, const void *name, void *result,
                       int mode);
    int m_32;
    int (*m_openDirectory)(const SCdmDriver *driver, SCdmDirectoryIterator *iterator);
};

class TCdmFileHandle {
public:
    TCdmFileHandle(const SCdmFileHandle &handle);
    virtual ~TCdmFileHandle();
    int getFilename(char *name, int size) __asm__("FUN_08e8c5d0");

private:
    SCdmFileHandle m_handle;
};

class TCdmDirectoryIterator {
public:
    TCdmDirectoryIterator(const SCdmDirectoryIterator &iterator);
    virtual ~TCdmDirectoryIterator();
    void store(SCdmDirectoryIterator *iterator) __asm__("FUN_08e8c578");
    int getNextEntry(SCdmFileHandle *entry) __asm__("FUN_08e8c630");
    int searchFilename(const char *name, SCdmFileHandle *entry) __asm__("FUN_08e8cab8");
    int rewind() __asm__("FUN_08e8ca80");

private:
    SCdmDirectoryIterator m_iterator;
};

class TCdmDirectoryPositioner {
public:
    TCdmDirectoryPositioner();
    TCdmDirectoryPositioner(const SCdmDirectoryIterator &iterator);
    virtual ~TCdmDirectoryPositioner();
    void store(SCdmDirectoryIterator *iterator) __asm__("FUN_08e8c490");
    int rewind() __asm__("FUN_08e8c704");
    int init(const SCdmFileHandle *directory) __asm__("FUN_08e8c968");

private:
    SCdmDirectoryIterator m_iterator;
};

extern int g_cdmErrorLog __asm__("d_09a5bc04");
extern int g_cdmInitLog __asm__("d_09a5bbd4");
extern const char g_getFilename[] __asm__("s_098774e4");
extern const char g_nextWithoutDriver[] __asm__("s_09877560");
extern const char g_getNextEntry[] __asm__("s_09877590");
extern const char g_getFilenameFailed[] __asm__("s_098775e0");
extern const char g_initFailed[] __asm__("s_09877708");
extern const char g_searchWithoutDriver[] __asm__("s_09877728");
extern const char g_searchFilename[] __asm__("s_0987775c");

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
void printDebprotLine(const void *config, const char *format, ...) __asm__("FUN_08e832b0");
void beginCall(int disc, const char *function) __asm__("FUN_08e8c450");
void endCall(const char *function) __asm__("FUN_08e8c464");
int isCdmStarted() __asm__("FUN_08e90300");

int getNextEntry(SCdmDirectoryIterator *iterator, SCdmFileHandle *entry) __asm__("FUN_08e8c6a0");
int rewindDirectory(SCdmDirectoryIterator *iterator) __asm__("FUN_08e8c73c");
int getNextFilename(SCdmDirectoryIterator *iterator, char *name, int size) __asm__("FUN_08e8c790");
int initDirectoryIterator(SCdmDirectoryIterator *iterator, const SCdmFileHandle *directory) __asm__("FUN_08e8c9e4");
int searchFilename(SCdmDirectoryIterator *iterator, const char *name, SCdmFileHandle *entry) __asm__("FUN_08e8cb34");

int TCdmFileHandle::getFilename(char *name, int size)
{
    if (!m_handle.m_driver)
        return CdmInvalidHandle;
    beginCall(-1, g_getFilename);
    int result = m_handle.m_driver->m_getInfo(m_handle.m_driver, &m_handle, 0, name, size, 0, 0);
    endCall(g_getFilename);
    return result;
}

int TCdmDirectoryIterator::getNextEntry(SCdmFileHandle *entry)
{
    if (!m_iterator.m_driver) {
        printDebprotLine(&g_cdmErrorLog, g_nextWithoutDriver);
        return CdmInvalidHandle;
    }
    beginCall(-1, g_getNextEntry);
    int result = m_iterator.m_driver->m_findEntry(m_iterator.m_driver, &m_iterator, entry,
                                                  (void *)m_iterator.m_position, NextEntry);
    endCall(g_getNextEntry);
    return result;
}

int getNextEntry(SCdmDirectoryIterator *iterator, SCdmFileHandle *entry)
{
    int result = CdmInvalidHandle;
    int isValid = iterator && entry;
    if (isValid) {
        TCdmDirectoryIterator directory(*iterator);
        result = directory.getNextEntry(entry);
        directory.store(iterator);
    }
    return result;
}

int rewindDirectory(SCdmDirectoryIterator *iterator)
{
    int result = CdmInvalidHandle;
    if (iterator) {
        TCdmDirectoryPositioner directory(*iterator);
        result = directory.rewind();
        directory.store(iterator);
    }
    return result;
}

int getNextFilename(SCdmDirectoryIterator *iterator, char *name, int size)
{
    int result = CdmInvalidHandle;
    int isValid = iterator && name;
    if (isValid) {
        TCdmDirectoryIterator directory(*iterator);
        SCdmFileHandle entry;
        result = directory.getNextEntry(&entry);
        if (!result) {
            TCdmFileHandle file(entry);
            result = file.getFilename(name, size);
            if (result)
                printDebprotLine(&g_cdmErrorLog, g_getFilenameFailed);
        }
        directory.store(iterator);
    }
    return result;
}

int TCdmDirectoryPositioner::init(const SCdmFileHandle *directory)
{
    memset(&m_iterator, 0, sizeof(m_iterator));
    memcpy(&m_iterator.m_directory, directory, sizeof(*directory));
    m_iterator.m_position = 0;
    m_iterator.m_driver = directory->m_driver;
    if (!m_iterator.m_driver) {
        if (isCdmStarted())
            printDebprotLine(&g_cdmInitLog, g_initFailed);
        return CdmInvalidHandle;
    }
    return m_iterator.m_driver->m_openDirectory(m_iterator.m_driver, &m_iterator);
}

int initDirectoryIterator(SCdmDirectoryIterator *iterator, const SCdmFileHandle *directory)
{
    int result = CdmInvalidHandle;
    int isValid = iterator && directory;
    if (isValid) {
        TCdmDirectoryPositioner positioner;
        result = positioner.init(directory);
        positioner.store(iterator);
    }
    return result;
}

int TCdmDirectoryIterator::searchFilename(const char *name, SCdmFileHandle *entry)
{
    rewind();
    if (!m_iterator.m_driver) {
        printDebprotLine(&g_cdmErrorLog, g_searchWithoutDriver);
        return CdmInvalidHandle;
    }
    beginCall(-1, g_searchFilename);
    int result = m_iterator.m_driver->m_findEntry(m_iterator.m_driver, &m_iterator, name, entry, SearchEntry);
    endCall(g_searchFilename);
    return result;
}

int searchFilename(SCdmDirectoryIterator *iterator, const char *name, SCdmFileHandle *entry)
{
    int result = CdmInvalidHandle;
    int isValid = iterator && name;
    if (isValid) {
        TCdmDirectoryIterator directory(*iterator);
        result = directory.searchFilename(name, entry);
        directory.store(iterator);
    }
    return result;
}
