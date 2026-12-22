/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CMostFblock;

class CMostFunction {
public:
    void setFblock(CMostFblock *fblock) __asm__("FUN_08186e9c");
    unsigned short functionId() const __asm__("FUN_08186e88");
};

class CMostFunctionMap {
public:
    int find(const unsigned short &functionId) const __asm__("FUN_081abe88");
    int remove(const unsigned short &functionId) __asm__("FUN_081abf60");
    void insert(const unsigned short &functionId, CMostFunction *const &function) __asm__("FUN_081ac20c");
};

class CMostFblock {
protected:
    char m_0[32];
    CMostFunctionMap m_functions;
    char m_33[59];
};

class CResourceRequestFunction : public CMostFunction {
    char m_0[592];
};

class CResourceReleaseFunction : public CMostFunction {
    char m_0[476];
};

class CResourceJobStateFunction : public CMostFunction {
    char m_0[496];
};

class CResourceReleaseAllFunction : public CMostFunction {
    char m_0[456];
};

class CResourceNotificationFunction : public CMostFunction {
};

class CResourcePrioManagerFblock : public CMostFblock {
public:
    void registerFunctions() __asm__("FUN_0853ec18");

private:
    CResourceRequestFunction m_request;
    CResourceReleaseFunction m_release;
    CResourceJobStateFunction m_jobState;
    CResourceReleaseAllFunction m_releaseAll;
    CResourceNotificationFunction m_notification;
};

void CResourcePrioManagerFblock::registerFunctions()
{
    m_request.setFblock(this);
    m_release.setFblock(this);
    m_jobState.setFblock(this);
    m_releaseAll.setFblock(this);
    m_notification.setFblock(this);
    unsigned short id = 0;
    id = m_request.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_request);
    id = m_release.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_release);
    id = m_jobState.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_jobState);
    id = m_releaseAll.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_releaseAll);
    id = m_notification.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_notification);
}
