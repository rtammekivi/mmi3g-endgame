/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZN7CHBListIiEC1Ei=0x080728b0 _ZN12CAudioVectorC1EP12AudioManager=0x0837e190 */
#include "CHBTrace.h"
#include "CHBList.h"

extern const CHBTraceInfo traceAudioVector __asm__("d_09cd9544");
extern const char msgConstructor[] __asm__("s_094e06a4");
extern const char fileAudioVector[] __asm__("s_094e05e8");
extern const unsigned audioChannelCount __asm__("d_094990e4");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CAudioTable {
public:
    static CAudioTable *instance() __asm__("FUN_0837da6c");
};

class AudioManager;

template <> CHBList<int>::CHBList(int capacity);

struct CAudioVectorEntry {
    int m_sink;
    int m_source;
    int m_8[6];
};

class CAudioVector {
public:
    CAudioVector(AudioManager *manager);

private:
    CAudioVectorEntry *m_entries;
    CHBList<int> m_vector;
    CHBList<int> m_static;
    int m_state;
    int m_foreground;
    int m_connection;
    int m_48;
    AudioManager *m_manager;
    CAudioTable *m_table;
};

CAudioVector::CAudioVector(AudioManager *manager)
    : m_vector(10), m_static(10), m_state(0), m_foreground(-1), m_connection(-1), m_48(0), m_manager(manager),
      m_table(0)
{
    CHBTrace trace(&traceAudioVector);
    trace.info(msgConstructor);
    m_entries = new CAudioVectorEntry[audioChannelCount];
    for (unsigned i = 0; i < audioChannelCount; i++) {
        m_entries[i].m_sink = 0;
        m_entries[i].m_source = 0;
    }
    m_table = CAudioTable::instance();
    if (!m_table)
        hbAssertFailed(71, fileAudioVector);
}
