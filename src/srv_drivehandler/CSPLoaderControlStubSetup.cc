/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN11CHBStubBaseC2EPKci=0x080718cc _ZTV20CSPLoaderControlStub=0x08079428 _ZN20CSPLoaderControlStubC2Ev=0x08062980 */
class CHBStubBase {
public:
    CHBStubBase(const char *name, int capacity);
    virtual ~CHBStubBase();

private:
    char m_4[104];
};

class CSPLoaderControlStub : public CHBStubBase {
public:
    CSPLoaderControlStub();
    virtual ~CSPLoaderControlStub();
    void setState(int attribute, int state) { m_states[attribute] = state; }

private:
    char m_108[268];
    char m_376[380];
    int m_connection;
    int m_states[3];
};

CSPLoaderControlStub::CSPLoaderControlStub() : CHBStubBase("SPLoaderControl", 13)
{
    m_states[0] = 0;
    m_states[1] = 0;
    m_states[2] = 0;
}
