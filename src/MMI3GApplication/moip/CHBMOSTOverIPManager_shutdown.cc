/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CShutdownRequestD1Ev=0x08df5820 _ZN16CShutdownRequestC1ERK14CShutdownState=0x08df57e4 */
class CHBLogger {
public:
    void log(int level, const char *text) __asm__("FUN_08df1e54");

private:
    int m_0[4];
};

struct CShutdownState {
    CShutdownState(int state) : m_state(state) {}

    int m_state;
    int m_detail;
};

class CShutdownRequest {
public:
    CShutdownRequest(const CShutdownState &state);
    ~CShutdownRequest();

private:
    int m_0[21];
};

void sendShutdownRequest(CShutdownRequest &request) __asm__("FUN_081867d4");

enum {
    SHUTDOWN_QUERY = 1,
    SHUTDOWN_CANCEL = 3,
    SHUTDOWN_EXECUTE = 5
};

enum { LOG_LEVEL_TRACE = 3 };

class CShutdownControl {
public:
    void requestShutdownCancel() __asm__("FUN_081867f4");
    void requestShutdownExecute() __asm__("FUN_08186844");
    void requestShutdownQuery() __asm__("FUN_08186894");

private:
    char m_0[208];
    CHBLogger m_logger;
};

inline void requestShutdown(CShutdownState state)
{
    CShutdownRequest request(state);
    sendShutdownRequest(request);
}

extern const char textCancel[] __asm__("s_09403390");
extern const char textExecute[] __asm__("s_094033b0");
extern const char textQuery[] __asm__("s_094033d0");

void CShutdownControl::requestShutdownCancel()
{
    m_logger.log(LOG_LEVEL_TRACE, textCancel);
    requestShutdown(SHUTDOWN_CANCEL);
}

void CShutdownControl::requestShutdownExecute()
{
    m_logger.log(LOG_LEVEL_TRACE, textExecute);
    requestShutdown(SHUTDOWN_EXECUTE);
}

void CShutdownControl::requestShutdownQuery()
{
    m_logger.log(LOG_LEVEL_TRACE, textQuery);
    requestShutdown(SHUTDOWN_QUERY);
}
