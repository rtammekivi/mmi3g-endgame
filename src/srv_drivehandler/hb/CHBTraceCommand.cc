/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08050088 _ZN9CHBStringC1ERKS_=0x08050474 _ZN9CHBStringD1Ev=0x0804fd4c _ZN15CHBTraceArgListD1Ev=0x0804b204 _ZdlPv=0x08054dcc _ZN11CHBTraceArgC1EP15CHBTraceCommandPKci=0x08052520 _ZN15CHBTraceCommandC1EPFivEPKcS3_=0x08052e24 _ZN15CHBTraceCommandD1Ev=0x08052f4c _ZN15CHBTraceArgListC1Ev=0x08052f0c _ZN23CHBTraceCommandRegistryC1Ev=0x08052bdc _Znwj=0x080550a0 _ZN14CHBTraceStreamC1Ev=0x08050cc4 _ZN14CHBTraceStreamD1Ev=0x08050cf8 _ZN15CHBTraceMessageC1Eiij=0x08050d38 _ZN15CHBTraceMessageD1Ev=0x08050d1c */
#include "CHBString.h"
#include "CHBTraceStream.h"

void *operator new(unsigned size) throw();
int hbListCheckIndex(const void *list, int index, int line) __asm__("FUN_0805b008");

enum { TRACE_WARNING = 32 };
enum { MAX_RESULT_LENGTH = 252 };
enum { MAX_RESULT_SIZE = 400 };
enum { MSG_COMMAND_RESULT = 31 };

class CHBTraceCommand;
class CHBTraceArg;

class CHBTracer {
public:
    void print(int level, int flags, const char *fmt, ...) __asm__("FUN_08051420");
    void send(CHBTraceMessage *msg) __asm__("FUN_08050f64");
};

CHBTracer *hbTracer() __asm__("FUN_08051204");

class CHBTraceArgList {
public:
    CHBTraceArgList();
    ~CHBTraceArgList();
    void append(const CHBTraceArg *const &arg) __asm__("FUN_0804ba38");
    const CHBTraceArg *&operator[](int index) __asm__("FUN_0804b394");

private:
    int m_count;
    int m_capacity;
    const CHBTraceArg **m_data;
    const CHBTraceArg *m_default;
};

class CHBTraceCommandList {
public:
    void append(const CHBTraceCommand *const &cmd) __asm__("FUN_0804ba38");
    void remove(const CHBTraceCommand *const &cmd) __asm__("FUN_08052d24");
    int indexOf(const CHBTraceCommand *const &cmd) __asm__("FUN_08052c48");
    void remove(int first, int last) __asm__("FUN_0804f8cc");

private:
    int m_count;
    int m_capacity;
    const CHBTraceCommand **m_data;
    const CHBTraceCommand *m_default;
};

class CHBTraceCommandRegistry {
public:
    CHBTraceCommandRegistry();
    void add(CHBTraceCommand *cmd) __asm__("FUN_08052cfc");
    void remove(CHBTraceCommand *cmd) __asm__("FUN_08052d5c");

private:
    CHBTraceCommandList m_commands;
    int m_16;
    int m_20;
};

extern CHBTraceCommandRegistry *s_registry __asm__("d_0807f620");
extern CHBTraceCommand s_nullCommand __asm__("d_0808068c");
extern unsigned short s_resultSequence __asm__("d_0807f624");

CHBTraceCommandRegistry *hbTraceCommandRegistry() __asm__("FUN_08052c08");

class CHBTraceArg {
public:
    CHBTraceArg(CHBTraceCommand *cmd, const char *name, int type);

private:
    const char *m_name;
    char m_type;
};

typedef int (*CommandHandler)();

class CHBTraceCommand {
public:
    CHBTraceCommand(CommandHandler handler, const char *name, const char *help);
    ~CHBTraceCommand();
    void addResult(CHBTraceArg *arg) __asm__("FUN_080533e4");
    void setResult(const CHBTraceArg &arg, CHBString &value) __asm__("FUN_0805309c");
    void setResult(const CHBTraceArg &arg, const char *text, unsigned short size) __asm__("FUN_08052fb0");
    unsigned char resultCount() const __asm__("FUN_08052ef2");

private:
    CommandHandler m_handler;
    const char *m_name;
    const char *m_help;
    CHBTraceArgList *m_args;
    CHBTraceArgList *m_results;
    short m_20;
    unsigned short m_22;
    short m_24;
};

extern const char msgResultTooLong[] __asm__("s_08076ec0");

CHBTraceArg::CHBTraceArg(CHBTraceCommand *cmd, const char *name, int type) : m_name(name), m_type(type)
{
    cmd->addResult(this);
}

CHBTraceCommand::CHBTraceCommand(CommandHandler handler, const char *name, const char *help)
    : m_handler(handler), m_name(name), m_help(help), m_args(0), m_results(0), m_20(0), m_22(0), m_24(0)
{
    hbTraceCommandRegistry()->add(this);
}

CHBTraceCommand::~CHBTraceCommand()
{
    hbTraceCommandRegistry()->remove(this);
    m_handler = 0;
    delete m_args;
    m_args = 0;
    delete m_results;
    m_results = 0;
}

void CHBTraceCommand::setResult(const CHBTraceArg &arg, CHBString &value)
{
    if ((unsigned)value.length() > MAX_RESULT_LENGTH) {
        value.truncate(MAX_RESULT_LENGTH);
        hbTracer()->print(TRACE_WARNING, 0, msgResultTooLong);
    }
    setResult(arg, value.c_str(), value.length() + 1);
}

CHBTraceCommandRegistry *hbTraceCommandRegistry()
{
    if (s_registry == 0)
        s_registry = new CHBTraceCommandRegistry;
    return s_registry;
}

void CHBTraceCommandRegistry::add(CHBTraceCommand *cmd)
{
    if (cmd != &s_nullCommand)
        m_commands.append(cmd);
}

void CHBTraceCommandRegistry::remove(CHBTraceCommand *cmd)
{
    if (cmd != &s_nullCommand)
        m_commands.remove(cmd);
}

void CHBTraceCommand::setResult(const CHBTraceArg &arg, const char *text, unsigned short size)
{
    int valid = m_results != 0 && text != 0;
    if (valid) {
        for (unsigned char i = 0; i < resultCount(); i++) {
            if (&arg == (*m_results)[i]) {
                CHBTraceMessage msg(MSG_COMMAND_RESULT, i, 0);
                msg.m_stream.writeShort(m_22);
                msg.m_stream.writeShort(s_resultSequence);
                msg.m_stream.writeData(text, size > MAX_RESULT_SIZE ? MAX_RESULT_SIZE : size);
                unsigned short length = msg.m_stream.m_size + 4;
                msg.m_header[2] = length;
                msg.m_header[3] = length >> 8;
                hbTracer()->send(&msg);
                return;
            }
        }
    }
}

void CHBTraceCommand::addResult(CHBTraceArg *arg)
{
    if (m_results == 0)
        m_results = new CHBTraceArgList;
    m_results->append(arg);
}

const CHBTraceArg *&CHBTraceArgList::operator[](int index)
{
    if (hbListCheckIndex(this, index, 851))
        return m_data[index];
    return m_default;
}

void CHBTraceCommandList::remove(const CHBTraceCommand *const &cmd)
{
    int index = indexOf(cmd);
    if (index >= 0)
        remove(index, index);
}
