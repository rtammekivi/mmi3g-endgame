/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 */
#include "CHBDmsSqlServiceImpl.h"

void CHBDmsSqlServiceImpl::insertRow(const CHBString &table, const CHBDmsStringList &columns, const CDmsWhere &values,
                                     const int &mode, const int &id)
{
    CHBDmsStatus result = sourceState();
    if (result.m_code || !values.type()) {
        CHBDmsSourceStub *stub = this;
        stub->sendInsertResult(result);
        return;
    }
    CHBDmsStringList texts;
    values.values(texts);
    executeInsert(table, columns, texts, mode, id);
}

void CHBDmsSqlServiceImpl::deleteRows(const CHBString &table, const CHBString &condition, const int &limit,
                                      const CDmsWhere &values, const int &id)
{
    CHBDmsStatus result = sourceState();
    if (result.m_code || !limit) {
        CHBDmsSourceStub *stub = this;
        stub->sendDeleteResult(result);
        return;
    }
    CHBDmsStringList texts;
    values.values(texts);
    executeDelete(table, condition, limit, texts, id);
}

void CHBDmsSqlServiceImpl::updateRows(const CHBString &table, const CHBDmsStringList &columns, const int &limit,
                                      const CDmsWhere &values, const CDmsWhere &arguments, const CHBString &condition,
                                      const int &mode, const int &id)
{
    CHBDmsStatus result = sourceState();
    if (result.m_code || !limit) {
        CHBDmsSourceStub *stub = this;
        stub->sendUpdateResult(result);
        return;
    }
    CHBDmsStringList texts;
    values.values(texts);
    CHBDmsStringList parameters;
    arguments.values(parameters);
    executeUpdate(table, columns, limit, texts, parameters, condition, mode, id);
}
