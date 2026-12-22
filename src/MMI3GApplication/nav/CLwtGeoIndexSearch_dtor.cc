/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CLwtSearchD2Ev=0x08f284cc _ZN18CLwtGeoIndexSearchD1Ev=0x08f27d20 _ZTV18CLwtGeoIndexSearch=0x09922d24 */
#pragma interface

class CLwtSearch {
public:
    virtual ~CLwtSearch();

private:
    char m_state[68];
};

class ILwtResultReceiver {
public:
    virtual void notify0();
};

class CLwtGeoIndexSearch : public CLwtSearch, public ILwtResultReceiver {
public:
    virtual ~CLwtGeoIndexSearch();
    virtual void handle0();
    virtual void handle1();
    virtual void handle2();
    virtual void handle3();
    virtual void handle4();
    virtual void handle5();
    virtual void handle6();
    virtual void handle7();
};

CLwtGeoIndexSearch::~CLwtGeoIndexSearch()
{
}
