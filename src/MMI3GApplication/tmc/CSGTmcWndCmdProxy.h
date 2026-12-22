#ifndef CSGTMCWNDCMDPROXY_H
#define CSGTMCWNDCMDPROXY_H

#include "CHBString.h"

struct CSGTmcRegion {
    int m_0[4];
};

struct CSGTmcWndCmdArguments {
    int m_id;
    CHBString m_name;
    int m_first;
    int m_last;
    int m_10[18];
    CSGTmcRegion m_region;
};

struct CSGTmcWndCmdMessage {
    enum { ShowMessages = 1, SetRegion = 5 };

    CSGTmcWndCmdArguments &arguments() { return m_arguments; }

    int m_0[14];
    CSGTmcWndCmdArguments m_arguments;
};

class CSGTmcWndCmdProxy {
public:
    void showMessages(const CHBString &name, int first, int last) __asm__("FUN_08d5f1b4");
    void setRegion(const CSGTmcRegion &region) __asm__("FUN_08d5f210");

private:
    CSGTmcWndCmdMessage *createMessage(int type) const __asm__("FUN_08d5f12c");
    void post(CSGTmcWndCmdMessage *message) __asm__("FUN_08093164");
};

#endif
