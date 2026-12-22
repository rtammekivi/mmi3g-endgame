/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"

class CDriveParams {
public:
    void setDrive(const int &drive) { m_drive = drive; }
    void setLocked(const int &locked) { m_locked = locked; }
    void setForced(const int &forced) { m_forced = forced; }

private:
    int m_drive;
    int m_locked;
    int m_forced;
};

struct CDriveRequest : public CHBRequestMessage {
    CDriveParams m_params;
};

class CSGDriveProxy : public CHBRequestProxy {
public:
    void lock(int drive, int locked, int forced) __asm__("FUN_0844cd40");

private:
    CDriveRequest *newRequest(int code) __asm__("FUN_0844ccb4");
};

void CSGDriveProxy::lock(int drive, int locked, int forced)
{
    CDriveRequest *request = newRequest(1);
    CDriveParams &params = request->m_params;
    params.setDrive(drive);
    params.setLocked(locked);
    params.setForced(forced);
    post(request);
}
