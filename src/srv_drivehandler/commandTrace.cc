/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN15CHBFormatStringC1EPKcz=0x080494e8 _ZN15CHBFormatStringD1Ev=0x0804931c */
#include "CHBString.h"

const char *commandName(int type) __asm__("FUN_080519c8");
int traceUserEvent(int event, const char *text) __asm__("FUN_08056178");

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

void traceCommand(Command *c) __asm__("FUN_08051dc4");
void traceCommand(Command *c)
{
    unsigned short event = c->m_info->m_kind + 0x300;
    CHBFormatString s("[%s] %s", commandName(c->m_type), c->m_text);
    traceUserEvent(event, s.c_str());
}
