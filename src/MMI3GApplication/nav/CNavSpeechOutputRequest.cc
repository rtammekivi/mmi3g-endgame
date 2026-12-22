/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */

struct SNavSpeechOutputRequest {
    int m_request[3];
};

class CNavSpeechOutputParser {
public:
    void parse(const SNavSpeechOutputRequest &request, const char *data) __asm__("FUN_081f1768");
};

class CNavSpeechOutputQueue {
public:
    void handleRequest(const SNavSpeechOutputRequest &request, const char *data) __asm__("FUN_081f06cc");

private:
    char m_queue[248];
    SNavSpeechOutputRequest m_request;
    CNavSpeechOutputParser m_parser;
};

void CNavSpeechOutputQueue::handleRequest(const SNavSpeechOutputRequest &request, const char *data)
{
    m_request = request;
    m_parser.parse(request, data);
}
