/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x080550a0 _ZN9CHBTracerC1EP20CHBTraceScopeManagerP23CHBTraceCommandRegistry=0x080510f8 */
void *operator new(unsigned size) throw();

class CHBTraceScopeManager;
class CHBTraceCommandRegistry;

CHBTraceScopeManager *hbTraceScopeManager() __asm__("FUN_0805d8f0");
CHBTraceCommandRegistry *hbTraceCommandRegistry() __asm__("FUN_08052c08");

class CHBTracer {
public:
    CHBTracer(CHBTraceScopeManager *scopes, CHBTraceCommandRegistry *commands);
    static CHBTracer *instance() __asm__("FUN_080511a0");

private:
    static CHBTracer *s_instance __asm__("d_0807f61c");
    int m_0[20];
};

CHBTracer *CHBTracer::instance()
{
    if (s_instance == 0) {
        CHBTraceScopeManager *scopes = hbTraceScopeManager();
        CHBTraceCommandRegistry *commands = hbTraceCommandRegistry();
        s_instance = new CHBTracer(scopes, commands);
    }
    return s_instance;
}
