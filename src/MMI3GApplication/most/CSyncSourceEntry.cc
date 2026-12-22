/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CSyncSourceEntryC1Ev=0x090347d0 */

class CSyncSource;

struct CSyncSourceEntry {
    CSyncSourceEntry();

    unsigned long long m_key;
    CSyncSource *m_source;
};

CSyncSourceEntry::CSyncSourceEntry()
    : m_key(0), m_source(0)
{
}
