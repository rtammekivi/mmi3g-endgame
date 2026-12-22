/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceResponse __asm__("d_09cd993c");

struct CBrowserResponseData {
    enum { Unset, Invalid, Valid };

    int isValid(int state) const { return state == Valid; }

    int m_0[25];
    int m_userState;
    int m_passwordState;
    int m_inputState;
    int m_confirmState;
    int m_widthState;
    int m_heightState;
    int m_openState;
    int m_acceptState;
    int m_loadState;
    int m_askState;
    int m_accept;
    int m_open;
    int m_width;
    int m_height;
    CHBString m_input;
    CHBString m_user;
    CHBString m_password;
    int m_confirm;
    int m_load;
    int m_ask;
};

struct CBrowserResponseEvent {
    enum { Changed = 0x200, Invalidated = 0x201 };

    int m_0[6];
    int m_type;
    unsigned m_attribute;
};

class CBrowserResponseHandler {
public:
    virtual ~CBrowserResponseHandler();
    void update(CBrowserResponseEvent *event) __asm__("FUN_083ab770");

private:
    void leaveSecureConnection(int ask) __asm__("FUN_083aaf7c");
    void acceptCookie(const int &accept) __asm__("FUN_083ab000");
    void loadUnsecurePage(const int &load) __asm__("FUN_083ab084");
    void scriptPrompt(const CHBString &input, const int &confirm) __asm__("FUN_083ab108");
    void scriptConfirm(const int &confirm) __asm__("FUN_083ab1ac");
    void scriptAlert() __asm__("FUN_083ab244");
    void httpLogin(const CHBString &user, const CHBString &password, const int &confirm) __asm__("FUN_083ab2c0");
    void spell(const CHBString &input, const int &confirm) __asm__("FUN_083ab384");
    void openWindow(const int &open, const int &width, const int &height) __asm__("FUN_083ab6cc");

    int m_4[8];
    CBrowserResponseData *m_data;
};

static inline int both(int previous, int state)
{
    int valid = 0;
    if (previous) {
        if (state == 2)
            valid = 1;
    }
    return valid;
}

void CBrowserResponseHandler::update(CBrowserResponseEvent *event)
{
    CHBTrace trace(&traceResponse);
    unsigned attribute = event->m_attribute;
    int type = event->m_type;
    switch (type) {
    case 0x200:
    case 0x201:
        switch (attribute) {
        case 0x80000005:
            if (type == 0x200) {
                const int &open = m_data->m_open;
                int openValid = both(1, m_data->m_openState);
                const int &width = m_data->m_width;
                int widthValid = both(openValid, m_data->m_widthState);
                int state = m_data->m_heightState;
                const int &height = m_data->m_height;
                if (widthValid) {
                    if (state == 2)
                        openWindow(open, width, height);
                }
            }
            break;
        case 0x80000000:
            if (type == 0x200) {
                CBrowserResponseData *data = m_data;
                const CHBString &input = data->m_input;
                int inputValid = both(1, data->m_inputState);
                int state = data->m_acceptState;
                const int &accept = data->m_accept;
                if (inputValid) {
                    if (state == 2)
                        spell(input, accept);
                }
            }
            break;
        case 0x80000001:
            if (type == 0x200) {
                CBrowserResponseData *data = m_data;
                const CHBString &user = data->m_user;
                int userValid = both(1, data->m_userState);
                const CHBString &password = data->m_password;
                int passwordValid = both(userValid, data->m_passwordState);
                int state = data->m_acceptState;
                const int &accept = data->m_accept;
                if (passwordValid) {
                    if (state == 2)
                        httpLogin(user, password, accept);
                }
            }
            break;
        case 0x80000002:
            if (type == 0x200)
                scriptAlert();
            break;
        case 0x80000003:
            if (type == 0x200) {
                CBrowserResponseData *data = m_data;
                int state = data->m_confirmState;
                const int &confirm = data->m_confirm;
                if (state == 2)
                    scriptConfirm(confirm);
            }
            break;
        case 0x80000004:
            if (type == 0x200) {
                CBrowserResponseData *data = m_data;
                const CHBString &input = data->m_input;
                int inputValid = both(1, data->m_inputState);
                int state = data->m_confirmState;
                const int &confirm = data->m_confirm;
                if (inputValid) {
                    if (state == 2)
                        scriptPrompt(input, confirm);
                }
            }
            break;
        case 0x80000006:
            if (type == 0x200) {
                CBrowserResponseData *data = m_data;
                int state = data->m_loadState;
                const int &load = data->m_load;
                if (state == 2)
                    loadUnsecurePage(load);
            }
            break;
        case 0x80000007:
            if (type == 0x200) {
                CBrowserResponseData *data = m_data;
                int state = data->m_acceptState;
                const int &accept = data->m_accept;
                if (state == 2)
                    acceptCookie(accept);
            }
            break;
        case 0x80000008:
            if (type == 0x200) {
                CBrowserResponseData *data = m_data;
                int state = data->m_askState;
                const int &ask = data->m_ask;
                if (state == 2)
                    leaveSecureConnection(ask);
            }
            break;
        }
    }
}
