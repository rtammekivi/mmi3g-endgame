/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN19CNavMessageHandlersC1Ev=0x08ea2b34 _ZN19CNavMessageHandlersD1Ev=0x08ea2b58 atexit=0x0804bfac __tcf_0=0x08ea2ba4 _ZZ18navMessageHandlersvE8handlers=0x09d22560 _ZGVZ18navMessageHandlersvE8handlers=0x09d22558 */

class CNavMessageHandlers {
public:
    CNavMessageHandlers();
    ~CNavMessageHandlers();

private:
    int m_handlers[8];
};

CNavMessageHandlers *navMessageHandlers() __asm__("FUN_08ea2bc0");

CNavMessageHandlers *navMessageHandlers()
{
    static CNavMessageHandlers handlers;
    return &handlers;
}
