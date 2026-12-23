/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
class CHBTraceListener;

class CHBTraceListenerList {
public:
    void remove(CHBTraceListener *listener) __asm__("FUN_0805e054");
    void removeEntry(CHBTraceListener *const &listener) __asm__("FUN_08052d24");
};

void CHBTraceListenerList::remove(CHBTraceListener *listener)
{
    removeEntry(listener);
}
