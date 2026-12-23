/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
class CHBTraceRequest;

class CHBTracer {
public:
    void handle(const CHBTraceRequest &request) __asm__("FUN_080521d4");
};

CHBTracer *hbTracer() __asm__("FUN_08051204");

class CHBTraceRequestHandler {
public:
    virtual void handle(const CHBTraceRequest &request) __asm__("FUN_08049010");
};

void CHBTraceRequestHandler::handle(const CHBTraceRequest &request)
{
    hbTracer()->handle(request);
}
