/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Iout/var/06 -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN13CGOpenGLEntryC1ERK9CHBStringRK13CGOpenGLValue=0x08d0d4f0 _ZN13CGOpenGLEntryD1Ev=0x08d0d518 _ZN13CGOpenGLTableC1Ev=0x08d0d668 _ZN13CGOpenGLValueC1Ei=0x08d0d4ca _ZN13CGOpenGLValueC1Ev=0x08d0d4b8 _ZN21CGOpenGLConfiguration3setERK9CHBStringRK13CGOpenGLValue=0x08d0db4c _ZN21CGOpenGLConfigurationC1Ev=0x08d0dbf4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK21CGOpenGLConfiguration5valueERK9CHBString=0x08d0d7cc */
#include "CHBString.h"

class CHBMutex;

extern "C" {
int pthread_mutex_lock(CHBMutex *mutex);
int pthread_mutex_unlock(CHBMutex *mutex);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum { GL_RGB = 0x1907 };

struct CGOpenGLValue {
    CGOpenGLValue() __asm__("FUN_08d0d4b8");
    CGOpenGLValue(int value) __asm__("FUN_08d0d4ca");

    int m_value;
};

struct CGOpenGLEntry {
    CGOpenGLEntry(const CHBString &name, const CGOpenGLValue &value) __asm__("FUN_08d0d4f0");
    ~CGOpenGLEntry() __asm__("FUN_08d0d518");

    CHBString m_name;
    CGOpenGLValue m_value;
};

class CGOpenGLTable {
public:
    CGOpenGLTable() __asm__("FUN_08d0d668");
    ~CGOpenGLTable();
    int find(const CGOpenGLEntry &entry) const __asm__("FUN_08d0d760");
    const CGOpenGLEntry &operator[](int index) const __asm__("FUN_08d0d680");
    int insertSorted(const CGOpenGLEntry &entry) __asm__("FUN_08d0da5c");
    void replace(const CHBString &name, const CGOpenGLValue &value) __asm__("FUN_08d0dae8");
};

class CGOpenGLConfiguration {
public:
    CGOpenGLConfiguration();
    void set(const CHBString &name, const CGOpenGLValue &value);
    const CGOpenGLValue &value(const CHBString &name) const;

private:
    void add(const CHBString &name, const CGOpenGLValue &value) { m_values.insertSorted(CGOpenGLEntry(name, value)); }

    CGOpenGLTable m_values;
};

class CGConfigurationLock {
public:
    CGConfigurationLock(CHBMutex *mutex) : m_mutex(mutex) { pthread_mutex_lock(m_mutex); }
    ~CGConfigurationLock() { pthread_mutex_unlock(m_mutex); }

private:
    CHBMutex *m_mutex;
};

extern CHBMutex configurationMutex __asm__("d_09d0caa4");
extern const CGOpenGLValue defaultValue __asm__("d_09d0caa0");
extern const char s_0982fd44[] __asm__("s_0982fd44");
extern const char s_0982fd60[] __asm__("s_0982fd60");
extern const char s_0982fd78[] __asm__("s_0982fd78");
extern const char s_0982fd8c[] __asm__("s_0982fd8c");
extern const char s_0982fd9c[] __asm__("s_0982fd9c");

CGOpenGLConfiguration::CGOpenGLConfiguration()
{
    add(s_0982fd60, GL_RGB);
    add(s_0982fd78, 0);
    add(s_0982fd8c, 0);
    add(s_0982fd9c, 0);
}

void CGOpenGLConfiguration::set(const CHBString &name, const CGOpenGLValue &value)
{
    CGConfigurationLock lock(&configurationMutex);
    int index = m_values.find(CGOpenGLEntry(name, CGOpenGLValue()));
    if (index < 0)
        hbAssertFailed(69, s_0982fd44);
    else
        m_values.replace(name, value);
}

const CGOpenGLValue &CGOpenGLConfiguration::value(const CHBString &name) const
{
    CGConfigurationLock lock(&configurationMutex);
    int index = m_values.find(CGOpenGLEntry(name, CGOpenGLValue()));
    if (index >= 0)
        return m_values[index].m_value;
    hbAssertFailed(85, s_0982fd44);
    return defaultValue;
}
