/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void warning(const char *fmt, ...) __asm__("FUN_08079d18");
    void info(const char *fmt, ...) __asm__("FUN_08079ddc");
    bool isEnabled(int level) __asm__("FUN_080796b0");
    void debug(const char *fmt, ...) __asm__("FUN_08079b9c");

private:
    const CHBTraceInfo *m_info;
};

class CHBString {
public:
    ~CHBString();
    const char *c_str() const { return m_p + 17; }
    unsigned int length() const { return *(unsigned int *)(m_p + 12); }

private:
    char *m_p;
};

extern const CHBTraceInfo d_09d01064 __asm__("d_09d01064");
extern const char s_0969acd8[] __asm__("s_0969acd8");
extern const char s_0969ad00[] __asm__("s_0969ad00");
extern const char s_0969ad2c[] __asm__("s_0969ad2c");
extern const char s_0969ad5c[] __asm__("s_0969ad5c");
extern const char s_0969ad88[] __asm__("s_0969ad88");
extern const char s_0969adb0[] __asm__("s_0969adb0");

CHBString ddTrimString(const CHBString &s, unsigned int max) __asm__("FUN_088bd528");

class CDataDisplayPresCtrl {
public:
    void processSetStateLine(const CHBString &text, const int &kind, const int fromQueue) __asm__("FUN_088c14ec");
    void requestSetStateLine(const CHBString &text, const int &kind) __asm__("FUN_088c1b98");
    int titleLine() __asm__("FUN_088bc95c");

    char m_pad0[0x80];
    int m_powerState;
    const int &powerState() const { return m_powerState; }
};

void CDataDisplayPresCtrl::requestSetStateLine(const CHBString &text, const int &kind)
{
    CHBTrace trace(&d_09d01064);
    if (text.length() == 0)
        trace.warning(s_0969acd8);
    if (powerState() == 2) {
        if (kind == 1) {
            if (trace.isEnabled(64))
                trace.debug(s_0969ad00, text.c_str());
        } else if (kind == 2) {
            if (trace.isEnabled(64))
                trace.debug(s_0969ad2c, text.c_str());
        } else {
            trace.warning(s_0969ad5c);
        }
        CHBString trimmed = ddTrimString(text, 45);
        switch (titleLine()) {
        case 5:
            processSetStateLine(trimmed, kind, 0);
            break;
        case 14: {
            int complete = 2;
            processSetStateLine(trimmed, complete, 0);
            break;
        }
        default:
            trace.warning(s_0969ad88);
            return;
        }
    } else {
        trace.warning(s_0969adb0);
    }
}
