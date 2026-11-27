/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBTraceArgListD1Ev=0x0805f374 _ZdlPv=0x0807e414 _ZN11CHBTraceArgC1EP15CHBTraceCommandPKci=0x0807b6ec _ZN15CHBTraceCommandC1EPFivEPKcS3_=0x0807c028 _ZN15CHBTraceCommandD1Ev=0x0807c174 _ZN15CHBTraceArgListC1Ev=0x0807c134 _ZN23CHBTraceCommandRegistryC1Ev=0x0807bde0 _Znwj=0x0807e738 _ZN14CHBTraceStreamC1Ev=0x08079f10 _ZN14CHBTraceStreamD1Ev=0x08079f44 _ZN15CHBTraceMessageC1Eiij=0x08079f84 _ZN15CHBTraceMessageD1Ev=0x08079f68 */
#include "CHBString.h"
#include "CHBTraceStream.h"

void *operator new(unsigned size) throw();
int hbListCheckIndex(const void *list, int index, int line) __asm__("FUN_080849dc");

enum { TRACE_WARNING = 32 };
enum { MAX_RESULT_LENGTH = 252 };
enum { MAX_RESULT_SIZE = 400 };
enum { MSG_COMMAND_RESULT = 31 };

class CHBTraceCommand;
class CHBTraceArg;

class CHBTracer {
public:
    void print(int level, int flags, const char *fmt, ...) __asm__("FUN_0807a65c");
    void send(CHBTraceMessage *msg) __asm__("FUN_0807a1b0");
};

CHBTracer *hbTracer() __asm__("FUN_0807a430");

class CHBTraceArgList {
public:
    CHBTraceArgList();
    ~CHBTraceArgList();
    void append(const CHBTraceArg *const &arg) __asm__("FUN_0805f580");
    const CHBTraceArg *&operator[](int index) __asm__("FUN_0805f3e4");

private:
    int m_count;
    int m_capacity;
    const CHBTraceArg **m_data;
    const CHBTraceArg *m_default;
};

class CHBTraceCommandList {
public:
    void append(const CHBTraceCommand *const &cmd) __asm__("FUN_0805f580");
    void remove(const CHBTraceCommand *const &cmd) __asm__("FUN_0807bf28");
    int indexOf(const CHBTraceCommand *const &cmd) __asm__("FUN_0807be4c");
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_count;
    int m_capacity;
    const CHBTraceCommand **m_data;
    const CHBTraceCommand *m_default;
};

class CHBTraceCommandRegistry {
public:
    CHBTraceCommandRegistry();
    void add(CHBTraceCommand *cmd) __asm__("FUN_0807bf00");
    void remove(CHBTraceCommand *cmd) __asm__("FUN_0807bf60");

private:
    CHBTraceCommandList m_commands;
    int m_16;
    int m_20;
};

extern CHBTraceCommandRegistry *s_registry __asm__("d_09a313a8");
extern CHBTraceCommand s_nullCommand __asm__("d_09a6b538");
extern unsigned short s_resultSequence __asm__("d_09a313ac");

CHBTraceCommandRegistry *hbTraceCommandRegistry() __asm__("FUN_0807be0c");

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
    void addResult(CHBTraceArg *arg) __asm__("FUN_0807c60c");
    void setResult(const CHBTraceArg &arg, CHBString &value) __asm__("FUN_0807c2c4");
    void setResult(const CHBTraceArg &arg, const char *text, unsigned short size) __asm__("FUN_0807c1d8");
    unsigned char resultCount() const __asm__("FUN_0807c11a");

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

extern const char msgResultTooLong[] __asm__("s_093d57b0");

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
