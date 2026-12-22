/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN18CMostArrayPropertyD2Ev=0x08c603d4 _ZdlPv=0x0807e414 _ZN16CMostFieldVectorD2Ev=0x0805f374 _ZN16CMostFieldVectorD1Ev=0x0805f374 _ZTV23CTMCStationListProperty=0x0940af90 _ZTV23CTMCServiceListProperty=0x0940af1c _ZN23CTMCStationListPropertyD1Ev=0x081b9624 _ZN23CTMCServiceListPropertyD1Ev=0x081b996c _ZN23CTMCStationListPropertyD0Ev=0x081b9438 _ZN23CTMCServiceListPropertyD0Ev=0x081b9808 */
#include "CTMCTunerArrayProperties.h"

CTMCStationListProperty::~CTMCStationListProperty()
{
    int i;
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column0.at(i);
        m_column0.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column1.at(i);
        m_column1.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column2.at(i);
        m_column2.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column3.at(i);
        m_column3.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column4.at(i);
        m_column4.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column5.at(i);
        m_column5.remove(i, i);
        delete field;
    }
    getMostDevice()->release(m_connection);
}

CTMCServiceListProperty::~CTMCServiceListProperty()
{
    int i;
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column0.at(i);
        m_column0.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column1.at(i);
        m_column1.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column2.at(i);
        m_column2.remove(i, i);
        delete field;
    }
    for (i = m_rows - 1; i >= 0; i--) {
        CMostField *field = m_column3.at(i);
        m_column3.remove(i, i);
        delete field;
    }
    getMostDevice()->release(m_connection);
}
