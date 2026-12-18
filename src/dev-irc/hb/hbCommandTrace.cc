/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CHBFormatStringC1EPKcz=0x08067ed8 _ZN15CHBFormatStringD1Ev=0x08067e7c str08072a5c=0x08072a5c str08072a60=0x08072a60 str08072a64=0x08072a64 str08072a68=0x08072a68 str08072a6c=0x08072a6c str08072a70=0x08072a70 _ZN9P08069b7caSEPv=0x08069b7c */
#include "CHBString.h"

extern const char str08072a5c[], str08072a60[], str08072a64[], str08072a68[], str08072a6c[], str08072a70[];
const char *commandName(int type) __asm__("FUN_08069134");
const char *commandName(int type)
{
    switch (type) {
    case 8:
        return str08072a5c;
    case 2:
        return str08072a60;
    case 4:
        return str08072a64;
    case 32:
        return str08072a68;
    case 64:
        return str08072a6c;
    default:
        return str08072a70;
    }
}

int traceUserEvent(int event, const char *text) __asm__("FUN_0806ab40");

struct CommandInfo {
    char m_0[6];
    unsigned char m_kind;
};

struct Command {
    unsigned char m_type;
    const char *m_text;
    int m_8;
    int m_12;
    int m_16;
    CommandInfo *m_info;
};

void traceCommand(Command *c) __asm__("FUN_080692f0");
void traceCommand(Command *c)
{
    unsigned short event = c->m_info->m_kind + 0x300;
    CHBFormatString s("[%s] %s", commandName(c->m_type), c->m_text);
    traceUserEvent(event, s.c_str());
}

void release08069908(void *p) __asm__("FUN_08069908");
void addref080698f0(void *p) __asm__("FUN_080698f0");
struct P08069b7c {
    void *m;
    P08069b7c &operator=(void *p);
};
P08069b7c &P08069b7c::operator=(void *p)
{
    if (m != p) {
        if (m)
            release08069908(m);
        m = p;
        if (p)
            addref080698f0(p);
    }
    return *this;
}
