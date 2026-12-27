/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CMostArrayPropertyC2EP15CMostConnection=0x08c60388 _ZN17CMostNumberVectorC1Ev=0x08098974 _ZN17CMostStringVectorC1Ev=0x081b8ff4 _ZN15CMostFlagVectorC1Ev=0x081a9694 _ZN17CMostStreamVectorC1Ev=0x081b9014 _ZTV23CTMCStationListProperty=0x0940af90 _ZN23CTMCStationListPropertyC1Ev=0x081b9034 _ZTV23CTMCServiceListProperty=0x0940af1c _ZN23CTMCServiceListPropertyC1Ev=0x081b914c */
#include "CTMCTunerArrayProperties.h"

CTMCStationListProperty::CTMCStationListProperty()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x204;
    m_maxRows = 30;
    m_columns = 6;
    m_1ac = 1;
    m_opTypes = 0x9007;
    m_fieldRange.set(m_maxRows, 0);
    m_indexRange.set(m_maxRows, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}

CTMCServiceListProperty::CTMCServiceListProperty()
    : CMostArrayProperty(getMostConnection(getMostDevice()))
{
    m_10 = 1;
    m_e8 = 1;
    m_14 = 0;
    m_functionId = 0x203;
    m_maxRows = 4;
    m_columns = 4;
    m_1ac = 1;
    m_opTypes = 0x9007;
    m_fieldRange.set(m_maxRows, 0);
    m_indexRange.set(m_maxRows, 0);
    m_190.set(1, 0);
    m_19c.set(1, 0);
}
