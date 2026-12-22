/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"
#include "CHBString.h"

class CMmeParams {
public:
    void setSession(const long long &session) { m_session = session; }
    void setMedium(const long long &medium) { m_medium = medium; }
    void setMode(const int &mode) { m_mode = mode; }
    void setMediumName(const CHBString &name) { m_mediumName = name; }
    void setFile(const long long &file) { m_file = file; }
    void setFolder(const long long &folder) { m_folder = folder; }
    void setFolderName(const CHBString &name) { m_folderName = name; }
    void setName(const CHBString &name) { m_name = name; }
    void setSource(const long long &source) { m_source = source; }
    void setTarget(const long long &target) { m_target = target; }
    void setTargetName(const CHBString &name) { m_targetName = name; }

private:
    long long m_session;
    long long m_medium;
    int m_mode;
    char m_20[32];
    CHBString m_name;
    long long m_file;
    long long m_folder;
    CHBString m_folderName;
    CHBString m_mediumName;
    char m_80[8];
    long long m_source;
    long long m_target;
    CHBString m_targetName;
};

struct CMmeRequest : public CHBRequestMessage {
    CMmeParams m_params;
};

class CSGMmeProxy : public CHBRequestProxy {
public:
    void setMediumMode(const long long &medium, int mode, const long long &session) __asm__("FUN_08465c48");
    void setFolderName(const long long &folder, const CHBString &name) __asm__("FUN_08465d94");
    int query(const void *owner, const CHBString &name, const long long &file) __asm__("FUN_08465d18");
    void setMediumName(const long long &medium, const CHBString &name, int mode) __asm__("FUN_08465e28");
    int start(const void *owner, const long long &source, const long long &target, const CHBString &name) __asm__("FUN_08465f24");

private:
    CMmeRequest *newRequest(int code) __asm__("FUN_08465b80");
};

void CSGMmeProxy::setMediumMode(const long long &medium, int mode, const long long &session)
{
    CMmeRequest *request = newRequest(2);
    CMmeParams &params = request->m_params;
    params.setMedium(medium);
    params.setMode(mode);
    params.setSession(session);
    post(request);
}

void CSGMmeProxy::setFolderName(const long long &folder, const CHBString &name)
{
    CMmeRequest *request = newRequest(7);
    CMmeParams &params = request->m_params;
    params.setFolder(folder);
    params.setFolderName(name);
    post(request);
}

int CSGMmeProxy::query(const void *owner, const CHBString &name, const long long &file)
{
    attach(0x80000002, ++m_sequence, owner);
    CMmeRequest *request = newRequest(6);
    CMmeParams &params = request->m_params;
    params.setName(name);
    params.setFile(file);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

void CSGMmeProxy::setMediumName(const long long &medium, const CHBString &name, int mode)
{
    CMmeRequest *request = newRequest(9);
    CMmeParams &params = request->m_params;
    params.setMedium(medium);
    params.setMediumName(name);
    params.setMode(mode);
    post(request);
}

int CSGMmeProxy::start(const void *owner, const long long &source, const long long &target, const CHBString &name)
{
    attach(0x80000005, ++m_sequence, owner);
    CMmeRequest *request = newRequest(13);
    CMmeParams &params = request->m_params;
    params.setSource(source);
    params.setTarget(target);
    params.setTargetName(name);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
