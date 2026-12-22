/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHBThreadContextC1ERKS_=0x08075a5c _ZN16CHBThreadContextD1Ev=0x08075a90 */
inline void *operator new(__SIZE_TYPE__, void *place) throw()
{
    return place;
}

class CHBThreadContext {
public:
    CHBThreadContext(const CHBThreadContext &other);
    ~CHBThreadContext();

private:
    int m_0[39];
};

void constructContexts(CHBThreadContext *first, int count, const CHBThreadContext &value) __asm__("FUN_0806932c");
void destroyContexts(CHBThreadContext *first, int count) __asm__("FUN_080694a0");

void constructContexts(CHBThreadContext *first, int count, const CHBThreadContext &value)
{
    if (first) {
        CHBThreadContext *end = first + count;
        for (; first != end; first++)
            new (first) CHBThreadContext(value);
    }
}

void destroyContexts(CHBThreadContext *first, int count)
{
    if (first) {
        CHBThreadContext *context = first + count;
        while (first != context) {
            context--;
            context->~CHBThreadContext();
        }
    }
}
