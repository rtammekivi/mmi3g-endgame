/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CMostRowMethods.h"

class CMostByteValue : public CMostField {
public:
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int setValue(unsigned char value);
};

int CMostMethoddf3::setByte4(unsigned short key, int value)
{
    int result = 0;
    CMostRow *row = 0;
    CMostByteValue *field = static_cast<CMostByteValue *>(rowField(key, 4, 8, &row));
    if (field && row) {
        result = field->setValue(value);
        if (!row->m_resultRange.isMarked(4) && result)
            row->m_resultRange.mark(4);
    }
    return result;
}
