/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

class CHBMessageStream {
public:
    CHBMessageStream();
    ~CHBMessageStream();

private:
    int m_0[6];
};

struct CArrayWindow {
    int m_0[2];
    unsigned short m_tag;
    unsigned short m_size;
};

struct CArrayWindowEntry {
    int m_key;
    CArrayWindow *m_window;
};

class CArrayWindowMap {
public:
    int count() const { return m_count; }
    CArrayWindowEntry &at(int index) __asm__("FUN_08096c14");

private:
    int m_count;
    int m_4[14];
};

class CArrayWindowProperty {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void sendWindow(CArrayWindow *window);
    virtual void sendWindowStatus(CArrayWindow *window, unsigned short tag, unsigned char position);

    void sendWindows() __asm__("FUN_0923e618");
    int updateWindow(CArrayWindow *window) __asm__("FUN_0923ec44");

private:
    int selectWindow(CArrayWindow *window) __asm__("FUN_0923ead0");
    int indexOf(unsigned short tag) __asm__("FUN_080a19b0");
    unsigned short tagAt(int index) __asm__("FUN_080a18a0");

    char m_4[476];
    unsigned short m_tag;
    unsigned char m_position;
    char m_483[65];
    CArrayWindowMap m_windows;
    int m_608;
};

extern const CHBTraceInfo traceWindow __asm__("d_09d835f0");
extern const char sArrayWindowStatusIsSendTag0xXPos[] __asm__("s_099ef51c");

void CArrayWindowProperty::sendWindows()
{
    for (int i = 0; i < m_windows.count(); i++) {
        CArrayWindow *window = m_windows.at(i).m_window;
        if (window) {
            if (indexOf(window->m_tag) == -1 && !m_608)
                window->m_tag = tagAt(0);
            sendWindow(window);
        }
    }
}

int CArrayWindowProperty::updateWindow(CArrayWindow *window)
{
    CHBTrace trace(&traceWindow);
    int sent = 0;
    if (selectWindow(window)) {
        CHBMessageStream stream;
        trace.info(sArrayWindowStatusIsSendTag0xXPos, m_tag, m_position);
        sendWindowStatus(window, m_tag, m_position);
        sent = 1;
    }
    return sent;
}
