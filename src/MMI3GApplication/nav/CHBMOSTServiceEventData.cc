/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CHBMOSTServiceEventDataC1Ev=0x08dda92c */

class CHBMOSTServiceEventData {
public:
    CHBMOSTServiceEventData();

private:
    enum { INVALID_INSTANCE = 0xff };

    unsigned char m_type;
    unsigned short m_fblockKey;
    unsigned char m_instanceId;
};

CHBMOSTServiceEventData::CHBMOSTServiceEventData()
    : m_type(0), m_fblockKey(0), m_instanceId(INVALID_INSTANCE)
{
}
