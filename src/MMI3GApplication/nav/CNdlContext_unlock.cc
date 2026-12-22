/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
void unlockDatabase(const char *file, int line) __asm__("FUN_08ea3c40");
void subtractValue(volatile int *value, int amount) __asm__("FUN_0804bb68");

class CNdlFileLocks {
public:
    int getCount() __asm__("FUN_08236e3c");
    void release() __asm__("FUN_08236df0");

private:
    int m_values[4];
};

class CNdlTableLock {
public:
    int isActive() const { return m_value != 0; }
    void release() __asm__("FUN_08cc4954");

private:
    int m_value;
};

class CNdlContext {
public:
    int isValid() __asm__("FUN_0823422c");

    int m_thread;
    int m_lockCount;
    int m_flags;
    CNdlFileLocks m_files;
    CNdlTableLock m_table;
    int m_type;
    int m_value;
    int m_time;
};

class CNdlManager {
public:
    void unlock(const char *file, int line, CNdlContext *context) __asm__("FUN_082343f0");
    CNdlContext *getContext() __asm__("FUN_082343d4");

private:
    int m_values[274];
    volatile int m_fileCount;
    volatile int m_lockCount;
};

void CNdlManager::unlock(const char *file, int line, CNdlContext *context)
{
    if (!context)
        context = getContext();
    if (context && context->isValid()) {
        if (context->m_lockCount > 0) {
            subtractValue(&m_lockCount, 1);
            context->m_lockCount--;
            if (context->m_lockCount > 0)
                return;
        }
        unlockDatabase(file, line);
        int count = context->m_files.getCount();
        if (count) {
            subtractValue(&m_fileCount, count);
            context->m_files.release();
        }
        if (context->m_table.isActive()) {
            subtractValue(&m_fileCount, 1);
            context->m_table.release();
        }
        context->m_type = -1;
        context->m_time = -1;
    } else {
        unlockDatabase(file, line);
    }
}
