/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN14CTargetNumbersC1Ev=0x09389800 */
extern unsigned g_kdvPool __asm__("d_09a5bfa0");
extern int g_kdvTrace __asm__("d_09a5bfc4");
extern const char g_mutexInitError[] __asm__("s_09a1e31c");

unsigned createKdvPool() __asm__("FUN_08ed5c9c");
void initBlockPool(void *pool, char *buffer, unsigned size, int count) __asm__("FUN_093c9cb0");
int sysMutexInit(void *mutex) __asm__("FUN_08e88df8");
void kdvTrace(void *channel, const char *text) __asm__("FUN_08e832b0");

static inline unsigned getKdvPool()
{
    return g_kdvPool ? g_kdvPool : createKdvPool();
}

class CTargetNumbers {
public:
    CTargetNumbers();

private:
    enum { BufferOffset = 0x9f18, BufferSize = 0xf000, AmountOffset = 0x18f18 };

    int m_blocks[5];
    int m_mutex;
};

CTargetNumbers::CTargetNumbers()
{
    char *buffer = (char *)(getKdvPool() + BufferOffset);
    initBlockPool(m_blocks, buffer, BufferSize, *(int *)(getKdvPool() + AmountOffset));
    if (sysMutexInit(&m_mutex))
        kdvTrace(&g_kdvTrace, g_mutexInitError);
}
