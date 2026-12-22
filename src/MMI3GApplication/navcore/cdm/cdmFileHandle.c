/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
typedef struct SCdmDriver SCdmDriver;

typedef struct {
    const SCdmDriver *m_driver;
    int m_4[4];
} SCdmFileHandle;

struct SCdmDriver {
    int m_0[6];
    int (*m_getInfo)(const SCdmDriver *driver, const SCdmFileHandle *handle, void *device, char *name, int nameSize,
                     unsigned *size, void *position);
};

extern const char g_getInfo[] __asm__("s_09877300");
extern const char g_getFilename[] __asm__("s_09877324");
extern const char g_getFilesize[] __asm__("s_09877344");

enum { CdmInvalidHandle = -21 };

int beginCdmCall(int disc, const char *function) __asm__("FUN_08e94f8c");
void endCdmCall(const char *function) __asm__("FUN_08e94fbc");

int getFileHandleInfo(const SCdmFileHandle *handle, void *device, char *name, int nameSize, unsigned *size,
                      void *position) __asm__("FUN_08e8c130");
int getFileHandleName(const SCdmFileHandle *handle, char *name, int nameSize) __asm__("FUN_08e8c1a8");
int getFileHandleSize(const SCdmFileHandle *handle, unsigned *size) __asm__("FUN_08e8c21c");

int getFileHandleInfo(const SCdmFileHandle *handle, void *device, char *name, int nameSize, unsigned *size,
                      void *position)
{
    int call;
    int result;
    if (!handle || !handle->m_driver)
        return CdmInvalidHandle;
    call = beginCdmCall(-1, g_getInfo);
    result = handle->m_driver->m_getInfo(handle->m_driver, handle, device, name, nameSize, size, position);
    if (call >= 0)
        endCdmCall(g_getInfo);
    return result;
}

int getFileHandleName(const SCdmFileHandle *handle, char *name, int nameSize)
{
    int call;
    int result = 0;
    if (!handle || !handle->m_driver)
        return CdmInvalidHandle;
    call = beginCdmCall(-1, g_getFilename);
    result = handle->m_driver->m_getInfo(handle->m_driver, handle, 0, name, nameSize, 0, 0);
    if (call >= 0)
        endCdmCall(g_getFilename);
    return result;
}

int getFileHandleSize(const SCdmFileHandle *handle, unsigned *size)
{
    int call;
    int result = 0;
    if (!handle || !handle->m_driver)
        return CdmInvalidHandle;
    call = beginCdmCall(-1, g_getFilesize);
    result = handle->m_driver->m_getInfo(handle->m_driver, handle, 0, 0, 0, size, 0);
    if (call >= 0)
        endCdmCall(g_getFilesize);
    return result;
}
