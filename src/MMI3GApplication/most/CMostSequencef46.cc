/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CMostStructPropertyD2Ev=0x08186ef0 _ZN16CMostNumberFieldD1Ev=0x0809cfb4 _ZN14CMostFlagFieldD1Ev=0x0809e644 _ZN16CMostStreamFieldD1Ev=0x0809b908 _ZN16CMostSequencef46D1Ev=0x0818b824 _ZN16CMostSequencef46D0Ev=0x0818b8e0 _ZTV16CMostSequencef46=0x09404414 _ZdlPv=0x0807e414 */
#include "CMostStructProperties.h"

CMostSequencef46::~CMostSequencef46()
{
    releaseMostConnection(getMostDevice(), m_20[26]);
}
