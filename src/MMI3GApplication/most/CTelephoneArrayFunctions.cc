/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN18CMostArrayFunctionC2Ev=0x08c7231c _ZTV18CTelephoneArray605=0x0997ad04 _ZN18CTelephoneArray605C1Ev=0x0901d2ac _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN17CMostNumberColumnC1Ev=0x08098974 _ZTV18CTelephoneArray254=0x09978acc _ZN18CTelephoneArray254C1Ev=0x0901d954 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZTV18CTelephoneArray117=0x09978680 _ZN18CTelephoneArray117C1Ev=0x0901dc34 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV18CTelephoneArray107=0x0997825c _ZN18CTelephoneArray107C1Ev=0x0901df50 _ZTV18CTelephoneArray558=0x0997a808 _ZN18CTelephoneArray558C1Ev=0x0901e26c _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN15CMostFlagColumnC1Ev=0x081a9694 _ZTV18CTelephoneArray462=0x099798bc _ZN18CTelephoneArray462C1Ev=0x0901e40c _ZN18CTelephoneArray25411setDurationEii=0x09019c64 _ZN18CTelephoneArray46211setInsertedEii=0x0901a07c _ZN18CTelephoneArray5589setMemberEii=0x09019fb0 */
#include "CTelephoneArrayFunctions.h"

CTelephoneArray605::CTelephoneArray605()
    : m_item1(0, ulongRange),
      m_item2(0, ulongRange),
      m_item3(0, ulongRange),
      m_item4(0, ulongRange),
      m_item5(0, ulongRange),
      m_item6(0, ulongRange),
      m_item7(0, ulongRange),
      m_item8(0, ulongRange),
      m_item9(0, ulongRange),
      m_item10(0, ulongRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x605;
    m_e0 = 1;
    m_fieldCount = 10;
    m_column.append(&m_item1);
    m_column.append(&m_item2);
    m_column.append(&m_item3);
    m_column.append(&m_item4);
    m_column.append(&m_item5);
    m_column.append(&m_item6);
    m_column.append(&m_item7);
    m_column.append(&m_item8);
    m_column.append(&m_item9);
    m_column.append(&m_item10);
    m_opTypes = 0x9002;
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_status.append(&m_item6);
    m_status.append(&m_item7);
    m_status.append(&m_item8);
    m_status.append(&m_item9);
    m_status.append(&m_item10);
    m_statusMask.resize(m_fieldCount, 0);
}

CTelephoneArray254::CTelephoneArray254()
    : m_item1(0, tagRange),
      m_item2(0, tagRange),
      m_item3(0, tagRange),
      m_item4(0, tagRange),
      m_item5(0, tagRange),
      m_item6(0, tagRange),
      m_item7(0, tagRange),
      m_item8(0, tagRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x254;
    m_e0 = 1;
    m_fieldCount = 8;
    m_column.append(&m_item1);
    m_column.append(&m_item2);
    m_column.append(&m_item3);
    m_column.append(&m_item4);
    m_column.append(&m_item5);
    m_column.append(&m_item6);
    m_column.append(&m_item7);
    m_column.append(&m_item8);
    m_opTypes = 0x9002;
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_status.append(&m_item6);
    m_status.append(&m_item7);
    m_status.append(&m_item8);
    m_statusMask.resize(m_fieldCount, 0);
}

int CTelephoneArray254::setDuration(int index, int seconds)
{
    int changed = 0;
    if (index < m_fieldCount) {
        if (m_column.slot(index)->vf44(seconds)) {
            if (!m_statusMask.isSet(index)) {
                m_statusMask.set(index);
                changed = 1;
            }
        }
    }
    return changed;
}

CTelephoneArray117::CTelephoneArray117()
    : m_item1(0, byteRange),
      m_item2(0, byteRange),
      m_item3(0, byteRange),
      m_item4(0, byteRange),
      m_item5(0, byteRange),
      m_item6(0, byteRange),
      m_item7(0, byteRange),
      m_item8(0, byteRange),
      m_item9(0, byteRange),
      m_item10(0, byteRange),
      m_item11(0, byteRange),
      m_item12(0, byteRange),
      m_item13(0, byteRange),
      m_item14(0, byteRange),
      m_item15(0, byteRange),
      m_item16(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x117;
    m_e0 = 1;
    m_fieldCount = 16;
    m_column.append(&m_item1);
    m_column.append(&m_item2);
    m_column.append(&m_item3);
    m_column.append(&m_item4);
    m_column.append(&m_item5);
    m_column.append(&m_item6);
    m_column.append(&m_item7);
    m_column.append(&m_item8);
    m_column.append(&m_item9);
    m_column.append(&m_item10);
    m_column.append(&m_item11);
    m_column.append(&m_item12);
    m_column.append(&m_item13);
    m_column.append(&m_item14);
    m_column.append(&m_item15);
    m_column.append(&m_item16);
    m_opTypes = 0x9002;
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_status.append(&m_item6);
    m_status.append(&m_item7);
    m_status.append(&m_item8);
    m_status.append(&m_item9);
    m_status.append(&m_item10);
    m_status.append(&m_item11);
    m_status.append(&m_item12);
    m_status.append(&m_item13);
    m_status.append(&m_item14);
    m_status.append(&m_item15);
    m_status.append(&m_item16);
    m_statusMask.resize(m_fieldCount, 0);
}

CTelephoneArray107::CTelephoneArray107()
    : m_item1(0, byteRange),
      m_item2(0, byteRange),
      m_item3(0, byteRange),
      m_item4(0, byteRange),
      m_item5(0, byteRange),
      m_item6(0, byteRange),
      m_item7(0, byteRange),
      m_item8(0, byteRange),
      m_item9(0, byteRange),
      m_item10(0, byteRange),
      m_item11(0, byteRange),
      m_item12(0, byteRange),
      m_item13(0, byteRange),
      m_item14(0, byteRange),
      m_item15(0, byteRange),
      m_item16(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x107;
    m_e0 = 1;
    m_fieldCount = 16;
    m_column.append(&m_item1);
    m_column.append(&m_item2);
    m_column.append(&m_item3);
    m_column.append(&m_item4);
    m_column.append(&m_item5);
    m_column.append(&m_item6);
    m_column.append(&m_item7);
    m_column.append(&m_item8);
    m_column.append(&m_item9);
    m_column.append(&m_item10);
    m_column.append(&m_item11);
    m_column.append(&m_item12);
    m_column.append(&m_item13);
    m_column.append(&m_item14);
    m_column.append(&m_item15);
    m_column.append(&m_item16);
    m_opTypes = 0x9002;
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_status.append(&m_item6);
    m_status.append(&m_item7);
    m_status.append(&m_item8);
    m_status.append(&m_item9);
    m_status.append(&m_item10);
    m_status.append(&m_item11);
    m_status.append(&m_item12);
    m_status.append(&m_item13);
    m_status.append(&m_item14);
    m_status.append(&m_item15);
    m_status.append(&m_item16);
    m_statusMask.resize(m_fieldCount, 0);
}

CTelephoneArray558::CTelephoneArray558()
    : m_item1(0),
      m_item2(0),
      m_item3(0),
      m_item4(0),
      m_item5(0),
      m_item6(0),
      m_item7(0),
      m_item8(0)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x558;
    m_e0 = 1;
    m_fieldCount = 8;
    m_column.append(&m_item1);
    m_column.append(&m_item2);
    m_column.append(&m_item3);
    m_column.append(&m_item4);
    m_column.append(&m_item5);
    m_column.append(&m_item6);
    m_column.append(&m_item7);
    m_column.append(&m_item8);
    m_opTypes = 0x9002;
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_status.append(&m_item6);
    m_status.append(&m_item7);
    m_status.append(&m_item8);
    m_statusMask.resize(m_fieldCount, 0);
}

int CTelephoneArray558::setMember(int index, int isMember)
{
    int changed = 0;
    if (index < m_fieldCount) {
        if (m_column.slot(index)->vf38(isMember)) {
            if (!m_statusMask.isSet(index)) {
                m_statusMask.set(index);
                changed = 1;
            }
        }
    }
    return changed;
}

CTelephoneArray462::CTelephoneArray462()
    : m_item1(0),
      m_item2(0),
      m_item3(0),
      m_item4(0)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x462;
    m_e0 = 1;
    m_fieldCount = 4;
    m_column.append(&m_item1);
    m_column.append(&m_item2);
    m_column.append(&m_item3);
    m_column.append(&m_item4);
    m_opTypes = 0x9002;
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_statusMask.resize(m_fieldCount, 0);
}

int CTelephoneArray462::setInserted(int index, int isInserted)
{
    int changed = 0;
    if (index < m_fieldCount) {
        if (m_column.slot(index)->vf38(isInserted)) {
            if (!m_statusMask.isSet(index)) {
                m_statusMask.set(index);
                changed = 1;
            }
        }
    }
    return changed;
}
