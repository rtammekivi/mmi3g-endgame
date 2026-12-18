/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CHBTraceArgListD1Ev=0x08061d04 _ZdlPv=0x0806a364 _ZN15CHBTraceCommandC1EPFivEPKcS3_=0x080696c8 _ZN15CHBTraceCommandD1Ev=0x08069708 _ZN23CHBTraceCommandRegistryC1Ev=0x08069534 _Znwj=0x0806a470 _ZN14CHBTraceStreamC1Ev=0x0806ccf8 _ZN14CHBTraceStreamD1Ev=0x0806cd2c _ZN15CHBTraceMessageC1Eiij=0x0806cd6c _ZN15CHBTraceMessageD1Ev=0x0806cd50 */
#include "CHBString.h"
#include "CHBTraceStream.h"

void *operator new(unsigned size) throw();
int hbListCheckIndex(const void *list, int index, int line) __asm__("FUN_0806b664");

enum { TRACE_WARNING = 32 };
enum { MAX_RESULT_LENGTH = 252 };
enum { MAX_RESULT_SIZE = 400 };
enum { MSG_COMMAND_RESULT = 31 };

class CHBTraceCommand;
class CHBTraceArg;

class CHBTracer {
public:
    void print(int level, int flags, const char *fmt, ...) __asm__("FUN_08068e90");
    void send(CHBTraceMessage *msg) __asm__("FUN_08068c04");
};

CHBTracer *hbTracer();

class CHBTraceArgList {
public:
    CHBTraceArgList();
    ~CHBTraceArgList();
    void append(const CHBTraceArg *const &arg) __asm__("FUN_08062044");
    const CHBTraceArg *&operator[](int index) __asm__("FUN_08061ea0");

private:
    int m_count;
    int m_capacity;
    const CHBTraceArg **m_data;
    const CHBTraceArg *m_default;
};

class CHBTraceCommandList {
public:
    void append(const CHBTraceCommand *const &cmd) __asm__("FUN_08062044");
    void remove(const CHBTraceCommand *const &cmd) __asm__("FUN_080695c8");
    int indexOf(const CHBTraceCommand *const &cmd) __asm__("FUN_08061ca8");
    void remove(int first, int last) __asm__("FUN_08061e00");

private:
    int m_count;
    int m_capacity;
    const CHBTraceCommand **m_data;
    const CHBTraceCommand *m_default;
};

class CHBTraceCommandRegistry {
public:
    CHBTraceCommandRegistry();
    void add(CHBTraceCommand *cmd) __asm__("FUN_080695a0");
    void remove(CHBTraceCommand *cmd) __asm__("FUN_08069600");

private:
    CHBTraceCommandList m_commands;
    int m_16;
    int m_20;
};

extern CHBTraceCommandRegistry *s_registry __asm__("d_08074e68");
extern CHBTraceCommand s_nullCommand __asm__("d_08076274");
extern unsigned short s_resultSequence;

CHBTraceCommandRegistry *hbTraceCommandRegistry() __asm__("FUN_08069560");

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
    void addResult(CHBTraceArg *arg);
    void setResult(const CHBTraceArg &arg, CHBString &value);
    void setResult(const CHBTraceArg &arg, const char *text, unsigned short size);
    unsigned char resultCount() const;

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
