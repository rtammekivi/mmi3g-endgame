/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListIP18CPersistencyClientEixEi=0x0805f3e4 */
#include "CPersistencyRegistration.h"

struct CPersistencyClient {
    int m_registered;
    int m_4[2];
    CPOSIXMessageId m_messageId;
};

extern CHBMutex clientMutex __asm__("d_09cdf4b8");
extern CHBList<CPersistencyClient *> clients __asm__("d_09cdf4c0");
extern const char *generalDirectory __asm__("d_09a379a8");
extern const char *profileDirectory __asm__("d_09a3799c");
extern const char *readDirectory __asm__("d_09a379a4");
extern const char *writeDirectory __asm__("d_09a379a0");
extern const char sReplyFailed[] __asm__("s_0954aa6c");
extern const char sDoubleRegistration[] __asm__("s_0954aaac");
int findPersistencyClient(const CHBString &roleName) __asm__("FUN_08517f60");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");

enum { DIRECTORY = 040000, READ_ONLY = DIRECTORY | 0555, READ_WRITE = DIRECTORY | 0777 };

void CPersistencyRM::createDirectories(const CHBString &roleName)
{
    CPOSIXNode *root = m_device.createDirectory(roleName.c_str(), 0, READ_ONLY);
    if (root) {
        CPOSIXNode *directory = m_device.createDirectory(generalDirectory, root, READ_ONLY);
        m_device.createDirectory(readDirectory, directory, READ_WRITE);
        m_device.createDirectory(writeDirectory, directory, READ_WRITE);
        directory = m_device.createDirectory(profileDirectory, root, READ_ONLY);
        m_device.createDirectory(readDirectory, directory, READ_WRITE);
        m_device.createDirectory(writeDirectory, directory, READ_WRITE);
    }
}

void CPersistencyRM::replyRegistration(const CHBString &roleName, int registered)
{
    int index = findPersistencyClient(roleName);
    if (index >= 0) {
        if (registered == 1) {
            clientMutex.lock();
            if (!clients[index]->m_registered) {
                createDirectories(roleName);
                clients[index]->m_registered = registered;
            }
            if (m_device.reply(clients[index]->m_messageId, 0))
                hbSyslog(0, 2, sReplyFailed);
            clientMutex.unlock();
        } else {
            clientMutex.lock();
            hbSyslog(0, 3, sDoubleRegistration, roleName.c_str());
            m_device.reply(clients[index]->m_messageId, 14);
            clientMutex.unlock();
        }
    }
}
