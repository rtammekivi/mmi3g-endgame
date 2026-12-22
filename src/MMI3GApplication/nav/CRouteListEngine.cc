/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class IRouteList {
public:
    virtual void v0();
    virtual void v1();
    virtual void release();

    void close() __asm__("FUN_08207370");
};

class CRouteListEngine {
public:
    static CRouteListEngine *getInstance() __asm__("FUN_08222f7c");

    void stop() __asm__("FUN_08222db8");
    int isRunning() __asm__("FUN_081fd5b4");
    void finish() __asm__("FUN_08222d94");
    void clear() __asm__("FUN_08222f08");

private:
    int m_values[6];
    IRouteList *m_list;
};

extern CRouteListEngine *routeListEngine __asm__("d_09a32a28");
extern const char s_unknown[] __asm__("s_09422c18");
extern const char s_startWait[] __asm__("s_09422c20");
extern const char s_endWait[] __asm__("s_09422c78");

const char *getThreadName() __asm__("FUN_08e88010");
int getThreadId() __asm__("FUN_08e87fc8");
int waitForDelay(int milliseconds) __asm__("FUN_08e880d8");
void logText(const char *format, ...) __asm__("FUN_08e830f0");

void CRouteListEngine::stop()
{
    if (isRunning())
        finish();
    else if (m_list)
        m_list->close();
    clear();
    if (m_list)
        m_list->release();
}

inline const char *getCurrentThreadName()
{
    const char *name = s_unknown;
    if (getThreadName())
        name = getThreadName();
    return name;
}

CRouteListEngine *CRouteListEngine::getInstance()
{
    if (!routeListEngine) {
        const char *name = getCurrentThreadName();
        logText(s_startWait, name, getThreadId());
        while (!routeListEngine)
            waitForDelay(10);
        logText(s_endWait, name, getThreadId());
    }
    return routeListEngine;
}
