/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CGAGLBase14loadExtensionsEv=0x08d0de30 */
#include "CGAGLQnx.h"

typedef void (*GLExtension)();

GLExtension extensionFunction(const char *name) __asm__("FUN_09259a84");

extern volatile unsigned extensionsLoaded __asm__("d_09a5af84");
extern const char s_0982fdc4[] __asm__("s_0982fdc4");
extern const char s_0982fdd4[] __asm__("s_0982fdd4");
extern const char s_0982fde4[] __asm__("s_0982fde4");
extern const char s_0982fdf8[] __asm__("s_0982fdf8");
extern const char s_0982fe0c[] __asm__("s_0982fe0c");
extern const char s_0982fe1c[] __asm__("s_0982fe1c");
extern const char s_0982fe38[] __asm__("s_0982fe38");
extern const char s_0982fe50[] __asm__("s_0982fe50");
extern const char s_0982fe64[] __asm__("s_0982fe64");
extern const char s_0982fe78[] __asm__("s_0982fe78");
extern const char s_0982fe88[] __asm__("s_0982fe88");
extern const char s_0982fe98[] __asm__("s_0982fe98");
extern const char s_0982fea8[] __asm__("s_0982fea8");
extern const char s_0982feb8[] __asm__("s_0982feb8");
extern const char s_0982fed0[] __asm__("s_0982fed0");
extern const char s_0982fee8[] __asm__("s_0982fee8");
extern const char s_0982ff00[] __asm__("s_0982ff00");
extern const char s_0982ff18[] __asm__("s_0982ff18");
extern const char s_0982ff2c[] __asm__("s_0982ff2c");
extern const char s_0982ff40[] __asm__("s_0982ff40");
extern GLExtension glBindBufferOES __asm__("d_09a5af78");
extern GLExtension glBufferDataOES __asm__("d_09a5af74");
extern GLExtension glBufferSubDataOES __asm__("d_09a5af70");
extern GLExtension glDeleteBuffersOES __asm__("d_09a5af6c");
extern GLExtension glGenBuffersOES __asm__("d_09a5af68");
extern GLExtension glGetBufferParameterivOES __asm__("d_09a5af64");
extern GLExtension glSetVolumeClippingQNX __asm__("d_09a5af60");
extern GLExtension glGetTexGenfvOES __asm__("d_09a5af5c");
extern GLExtension glGetTexGenivOES __asm__("d_09a5af58");
extern GLExtension glTexGenfvOES __asm__("d_09a5af54");
extern GLExtension glTexGenivOES __asm__("d_09a5af50");
extern GLExtension glTexGenfOES __asm__("d_09a5af4c");
extern GLExtension glTexGeniOES __asm__("d_09a5af48");
extern GLExtension glCombinerParameterfvNV __asm__("d_09a5af44");
extern GLExtension glCombinerParameterfNV __asm__("d_09a5af40");
extern GLExtension glCombinerParameterivNV __asm__("d_09a5af3c");
extern GLExtension glCombinerParameteriNV __asm__("d_09a5af38");
extern GLExtension glCombinerInputNV __asm__("d_09a5af34");
extern GLExtension glCombinerOutputNV __asm__("d_09a5af30");
extern GLExtension glFinalCombinerInputNV __asm__("d_09a5af2c");

static inline unsigned exchangeIfEqual(unsigned expected, unsigned value, volatile unsigned *target)
{
    unsigned previous;
    __asm__ __volatile__(
        "mov	%1,r0;"
        "mov	%2,r5;"
        "mov	%3,r4;"
        "trapa	#0xff;"
        "mov	r0,%0;"
        : "=&r"(previous)
        : "r"(expected), "r"(value), "r"(target)
        : "r0", "r4", "r5", "cc", "memory");
    return previous;
}

void CGAGLBase::loadExtensions()
{
    if (exchangeIfEqual(0, 1, &extensionsLoaded) == 0) {
        glBindBufferOES = extensionFunction(s_0982fdc4);
        glBufferDataOES = extensionFunction(s_0982fdd4);
        glBufferSubDataOES = extensionFunction(s_0982fde4);
        glDeleteBuffersOES = extensionFunction(s_0982fdf8);
        glGenBuffersOES = extensionFunction(s_0982fe0c);
        glGetBufferParameterivOES = extensionFunction(s_0982fe1c);
        glSetVolumeClippingQNX = extensionFunction(s_0982fe38);
        glGetTexGenfvOES = extensionFunction(s_0982fe50);
        glGetTexGenivOES = extensionFunction(s_0982fe64);
        glTexGenfvOES = extensionFunction(s_0982fe78);
        glTexGenivOES = extensionFunction(s_0982fe88);
        glTexGenfOES = extensionFunction(s_0982fe98);
        glTexGeniOES = extensionFunction(s_0982fea8);
        glCombinerParameterfvNV = extensionFunction(s_0982feb8);
        glCombinerParameterfNV = extensionFunction(s_0982fed0);
        glCombinerParameterivNV = extensionFunction(s_0982fee8);
        glCombinerParameteriNV = extensionFunction(s_0982ff00);
        glCombinerInputNV = extensionFunction(s_0982ff18);
        glCombinerOutputNV = extensionFunction(s_0982ff2c);
        glFinalCombinerInputNV = extensionFunction(s_0982ff40);
    }
}
