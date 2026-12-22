/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SLwtQueue {
    int m_queue[4];
    int m_handle;
};

void lwtTrace(void *trace, const char *format, ...) __asm__("FUN_08f0c568");
void registerCommand(const char *name, void (*handler)()) __asm__("FUN_08e85280");
void handleLwtCommand() __asm__("FUN_08f0773c");

extern char lwtTraceInfo[] __asm__("d_09d5e734");
extern int lwtCommandCount __asm__("d_09d5e6b0");
extern const char formatInputQueue[] __asm__("s_0991dd68");
extern const char lwtCommandName[] __asm__("s_0991dd8c");

class CLwtManager {
public:
    void init(SLwtQueue *input, SLwtQueue *output) __asm__("FUN_08f07808");

private:
    char m_manager[53872];
    SLwtQueue *m_input;
    int m_state;
    SLwtQueue *m_output;
};

void CLwtManager::init(SLwtQueue *input, SLwtQueue *output)
{
    m_input = input;
    m_output = output;
    lwtTrace(lwtTraceInfo, formatInputQueue, input->m_handle);
    lwtCommandCount = 0;
    registerCommand(lwtCommandName, handleLwtCommand);
}
