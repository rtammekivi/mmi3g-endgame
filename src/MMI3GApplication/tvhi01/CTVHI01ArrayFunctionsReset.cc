/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CTVHI01Functions.h"

void CTVEpgListFunction::reset()
{
    CMostArrayProperty::reset();
    int i;
    for (i = 0; i < m_rows; i++)
        m_column0.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column1.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column2.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column3.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column4.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column5.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column6.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column7.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column8.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column9.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column10.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column11.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column12.at(i)->reset();
}

void CTVProgramListFunction::reset()
{
    CMostArrayProperty::reset();
    int i;
    for (i = 0; i < m_rows; i++)
        m_column0.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column1.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column2.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column3.at(i)->reset();
}

void CTVArray207::reset()
{
    CMostArrayProperty::reset();
    int i;
    for (i = 0; i < m_rows; i++)
        m_column0.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column1.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column2.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column3.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column4.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column5.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column6.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column7.at(i)->reset();
    for (i = 0; i < m_rows; i++)
        m_column8.at(i)->reset();
}
