/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN15CLwtSDSFileTextC2Ev=0x08f22c54 _ZN15CLwtSDSFileTextD2Ev=0x08f22c6c _ZTV14CLwtSDSRowData=0x09922074 _ZN14CLwtSDSRowDataC1ER17CLwtSDSFileHeaderR20ILwtSDSDataCollector=0x08f22cb8 _ZN14CLwtSDSRowDataD1Ev=0x08f22db0 */
#pragma interface

#include "CLwtSDSDataCollector.h"
#include "CLwtSDSFileHeader.h"
#include "lwtTracing.h"

class CLwtSDSFileText {
public:
    CLwtSDSFileText();
    virtual ~CLwtSDSFileText();
};

class CLwtSDSRowData : public CLwtSDSFileText {
public:
    enum { TextSize = 1024, ColumnSize = 1024 };

    CLwtSDSRowData(CLwtSDSFileHeader &header, ILwtSDSDataCollector &collector);
    virtual ~CLwtSDSRowData();

    char m_text[TextSize];
};

CLwtSDSRowData::~CLwtSDSRowData()
{
}
