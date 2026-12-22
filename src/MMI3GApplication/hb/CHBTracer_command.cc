/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CHBTraceRequest {
    unsigned char m_type;
    void *m_data;
};

class CHBTracer {
public:
    void handle(const CHBTraceRequest &request) __asm__("FUN_0807b3dc");
    void executeCommand(const CHBTraceRequest &request) __asm__("FUN_0807a848");
    void handleRequest(int type, void *data) __asm__("FUN_0807b1f8");
};

enum { REQUEST_COMMAND = 9 };

void CHBTracer::handle(const CHBTraceRequest &request)
{
    if (request.m_type == REQUEST_COMMAND)
        executeCommand(request);
    else
        handleRequest(request.m_type, request.m_data);
}
