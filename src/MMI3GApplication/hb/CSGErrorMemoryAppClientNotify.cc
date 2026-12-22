/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

struct CErrorIdList {
    CErrorIdList &operator=(const CErrorIdList &other) __asm__("FUN_080d6bd4");
    int m_0[4];
};

struct CErrorStatusMessage {
    char m_0[56];
    CErrorIdList m_ids;
    int m_status;
};

int proxyConnected(CHBProxy *self, int request, const char *service) __asm__("FUN_08093188");
void proxySend(CHBProxy *self, CErrorStatusMessage *message) __asm__("FUN_08093164");
CErrorStatusMessage *newMessage(CHBProxy *self, int request) __asm__("FUN_0902dedc");

extern const char serviceName[] __asm__("s_0997cc18");

void notifyStatus(CHBProxy *self, const CErrorIdList &ids, const int &status) __asm__("FUN_0902e14c");

void notifyStatus(CHBProxy *self, const CErrorIdList &ids, const int &status)
{
    if (proxyConnected(self, 0, serviceName)) {
        CErrorStatusMessage *message = newMessage(self, 0);
        char *body = (char *)message + 56;
        *(CErrorIdList *)body = ids;
        *(int *)(body + 16) = status;
        proxySend(self, message);
    }
}
