/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CGtmDestinationD0Ev=0x08231d70 _ZTV15CGtmDestination=0x09425128 _ZdlPv=0x0807e414 */
#pragma interface

class CGtmDestination {
public:
    virtual ~CGtmDestination();

private:
    char m_location[36];
    int m_name;
    char m_position[12];
    int m_street;
    char m_link[16];
    int m_viewPoints;
};

CGtmDestination::~CGtmDestination()
{
    m_name = 0;
    m_street = 0;
    m_viewPoints = 0;
}
