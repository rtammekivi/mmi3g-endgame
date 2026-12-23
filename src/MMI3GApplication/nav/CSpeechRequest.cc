/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc _ZN14CSpeechRequestC1Ev=0x082ba9c8 _ZN14CSpeechMessageC1Ev=0x082ba998 strlen=0x0804cc08 */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" unsigned int strlen(const char *s);

struct SLanguageDriver;
class CSpeechServer;
class CMessageBox;

class CSpeechRequest {
public:
    CSpeechRequest();

    int begin() __asm__("FUN_082baa14");
    int finish(int id) __asm__("FUN_082bab28");

    int m_id;
    char m_text[256];
    int m_260;
};

class CSpeechMessage {
public:
    CSpeechMessage();

    char m_data[544];
};

extern int requestCounter __asm__("d_09a32ecc");
extern int lastRequest __asm__("d_09a32ec8");

SLanguageDriver *zfs_get_active_language() __asm__("FUN_082abd10");
int isTraced(STraceChannel *channel) __asm__("FUN_08e8319c");
CSpeechServer *speechServer() __asm__("FUN_082d1540");
int describePhonemes(CSpeechServer *server, CSpeechMessage *message, const char *text, int length) __asm__("FUN_082d158c");
int describeText(CSpeechServer *server, CSpeechMessage *message, const char *text, int length) __asm__("FUN_082d1600");
CMessageBox *messageBox() __asm__("FUN_08f358f8");
int showMessage(CMessageBox *box, const CSpeechMessage *message, STraceChannel *channel) __asm__("FUN_08f35964");

void tracePhonemes(const char *text) __asm__("FUN_082bac78");
void traceText(const char *text) __asm__("FUN_082bacf8");

CSpeechRequest::CSpeechRequest()
{
    m_id = 0;
    memset(m_text, 0, 255);
    m_260 = 0;
    m_text[0] = 0;
    if (!requestCounter)
        requestCounter = 1;
}

int CSpeechRequest::begin()
{
    int active = m_id;
    int id = 0;
    if (active == 0 && zfs_get_active_language()) {
        m_id = ++lastRequest;
        id = m_id;
        m_text[0] = 0;
    }
    return id;
}

int CSpeechRequest::finish(int id)
{
    if (id != m_id)
        return -1;
    m_id = 0;
    m_text[0] = 0;
    return 0;
}

void tracePhonemes(const char *text)
{
    if (isTraced(&traceInfo)) {
        CSpeechMessage message;
        CSpeechServer *server = speechServer();
        if (!describePhonemes(server, &message, text, strlen(text)))
            showMessage(messageBox(), &message, &traceInfo);
    }
}

void traceText(const char *text)
{
    if (isTraced(&traceInfo)) {
        CSpeechMessage message;
        CSpeechServer *server = speechServer();
        if (!describeText(server, &message, text, strlen(text)))
            showMessage(messageBox(), &message, &traceInfo);
    }
}
