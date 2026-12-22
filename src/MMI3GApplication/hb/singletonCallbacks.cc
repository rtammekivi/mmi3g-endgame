/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */

struct SPeerSettings {
    int m_settings[3];
};

class CPeerSettingsOwner {
public:
    void setSettings(const SPeerSettings &settings) __asm__("FUN_08477224");

private:
    void notify(unsigned id) __asm__("FUN_084769a8");

    char m_owner[436];
    SPeerSettings m_settings;
};

void CPeerSettingsOwner::setSettings(const SPeerSettings &settings)
{
    m_settings = settings;
    notify(0xc0000013);
}

class CDownloadModeHolder {
public:
    void setMode(int mode) __asm__("FUN_086fef54");

private:
    int m_state[9];
    int m_mode;
};

void CDownloadModeHolder::setMode(int mode)
{
    m_mode = mode;
}

class CDeviceTimer {
public:
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_handle != 0; }

private:
    int m_timer[3];
    void *m_handle;
};

struct SDeviceOptions {
    int m_options[4];
    int m_hasTimeout;
};

class CDeviceRequest {
public:
    void stopTimeout() __asm__("FUN_08c6d77c");

private:
    int m_request[20];
    CDeviceTimer m_timeout;
    int m_state[10];
    SDeviceOptions *m_options;
};

void CDeviceRequest::stopTimeout()
{
    if (m_timeout.isRunning() && m_options->m_hasTimeout)
        m_timeout.stop();
}

struct CHBDeviceRequestId;

int replyError(const CHBDeviceRequestId &id, int error) __asm__("FUN_08c75870");
void replyDeviceError(const CHBDeviceRequestId &id, int error) __asm__("FUN_08c75954");

void replyDeviceError(const CHBDeviceRequestId &id, int error)
{
    replyError(id, error);
}

void closeDispatch(void *dispatch) __asm__("FUN_080496c4");

class CDeviceDispatcher {
public:
    void close() __asm__("FUN_08c76e1c");

private:
    int m_dispatcher[57];
    void *m_dispatch;
};

void CDeviceDispatcher::close()
{
    closeDispatch(m_dispatch);
}
