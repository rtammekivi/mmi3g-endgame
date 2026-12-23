#ifndef CNAVMODULELAUNCHER_H
#define CNAVMODULELAUNCHER_H

struct STraceChannel;

extern STraceChannel launcherTrace __asm__("d_09a5b684");

void launcherLog(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");

struct SNavVersionInfo {
    int m_0[3];
};

struct SNavModuleInfo {
    int m_0[8];
};

class CNavModuleVersion {
public:
    ~CNavModuleVersion();
    const char *name() const __asm__("FUN_08f4ad08");
    const char *date() const __asm__("FUN_08f4ad18");
    const char *version() const __asm__("FUN_08f4bb00");

private:
    const SNavVersionInfo *m_info;
    const char *m_name;
    const char *m_date;
};

class CNavModule {
public:
    typedef int (*Entry)(int reason, int thread);

    ~CNavModule();
    Entry entry() const __asm__("FUN_08f4adb4");
    const char *name() const __asm__("FUN_08f4ad74");
    int startThread() __asm__("FUN_08f4bbf0");
    void useMainThread() __asm__("FUN_08f4bc14");

private:
    const SNavModuleInfo *m_info;
    CNavModuleVersion *m_version;
};

struct CNavModuleVersions {
    enum { MaxVersions = 45 };

    void trace() const __asm__("FUN_08f4b99c");

    unsigned int m_count;
    unsigned int m_moduleCount;
    CNavModuleVersion m_versions[MaxVersions];
};

class CNavModuleLauncher : public CNavModuleVersions {
public:
    enum { MaxModules = 30 };

    CNavModuleLauncher();
    ~CNavModuleLauncher();
    CNavModuleVersion *addVersion(const SNavVersionInfo *info) __asm__("FUN_08f4b7ac");
    CNavModule *addModule(const SNavModuleInfo *info) __asm__("FUN_08f4b7ec");
    void start() __asm__("FUN_08f4b850");

private:
    CNavModule m_modules[MaxModules];
};

#endif
