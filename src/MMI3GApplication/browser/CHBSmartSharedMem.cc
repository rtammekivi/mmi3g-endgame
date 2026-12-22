/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBRefCountedD2Ev=0x08082fcc _ZN15CHBSharedMemoryC1EPKcj=0x08c7b480 _ZN15CHBSharedMemoryD1Ev=0x08c7b53c _ZN17CHBSmartSharedMemC1EPKci=0x083c7584 _ZN17CHBSmartSharedMemD0Ev=0x083c750c _ZN17CHBSmartSharedMemD1Ev=0x083c7498 _ZN20CHBSmartSharedMemRefC1EP17CHBSmartSharedMem=0x083c67d4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV17CHBSmartSharedMem=0x094f4eb0 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#include "CHBSmartSharedMem.h"
#include "CHBTrace.h"

extern const char s_file[] __asm__("s_094f4ef0");
extern const char s_reconnect[] __asm__("s_094f4ec4");
extern const char s_openError[] __asm__("s_094f4f08");
extern const char s_objectError[] __asm__("s_094f4f34");

extern const CHBTraceInfo traceCreate __asm__("d_09cd9c4c");

extern "C" void atomic_add_value(volatile unsigned *value, unsigned amount) __asm__("FUN_0804992c");
extern "C" unsigned atomic_sub_value(volatile unsigned *value, unsigned amount) __asm__("FUN_0804aac8");

static inline int decrement(volatile unsigned *value)
{
    return atomic_sub_value(value, 1) != 1;
}
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CHBSmartSharedMem::CHBSmartSharedMem(const char *name, int size) : m_memory(0), m_useCount(0), m_data(0)
{
    CHBTrace trace(&traceCreate);
    m_memory = new CHBSharedMemory(name, size + sizeof(unsigned));
    if (m_memory) {
        if (!m_memory->map(0, 0, 1))
            trace.info(s_reconnect);
        if (m_memory->isMapped() != 1) {
            hbAssertFailed(86, s_file);
            trace.error(s_openError, name);
        } else {
            m_useCount = (unsigned *)m_memory->address();
            atomic_add_value(m_useCount, 1);
            m_data = (char *)(m_useCount + 1);
        }
    } else {
        hbAssertFailed(79, s_file);
        trace.info(s_objectError);
    }
}

CHBSmartSharedMem::~CHBSmartSharedMem()
{
    if (m_useCount && !decrement(m_useCount))
        m_memory->remove();
    delete m_memory;
    m_memory = 0;
    m_useCount = 0;
    m_data = 0;
}

CHBSmartSharedMemRef CHBSmartSharedMem::create(const char *name, int size)
{
    CHBSmartSharedMem *memory = new CHBSmartSharedMem(name, size);
    if (!memory->data()) {
        hbAssertFailed(62, s_file);
        delete memory;
        memory = 0;
    }
    return CHBSmartSharedMemRef(memory);
}

int CHBSmartSharedMem::size()
{
    return m_memory->mappedSize() - sizeof(unsigned);
}
