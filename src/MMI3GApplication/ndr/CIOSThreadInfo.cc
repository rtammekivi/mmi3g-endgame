/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN14CIOSThreadInfoC1EiP10CIOSObjectPKci=0x08f59a2c memcpy=0x08049910 */
extern "C" void *memcpy(void *target, const void *source, unsigned size);

class CIOSObject;

class CIOSThreadInfo {
public:
    CIOSThreadInfo(int id, CIOSObject *object, const char *name, int loops);

private:
    int m_id;
    CIOSObject *m_object;
    char m_name[32];
    int m_loops;
};

CIOSThreadInfo::CIOSThreadInfo(int id, CIOSObject *object, const char *name, int loops)
{
    m_id = id;
    m_object = object;
    m_loops = loops;
    memcpy(m_name, name, sizeof m_name);
}
