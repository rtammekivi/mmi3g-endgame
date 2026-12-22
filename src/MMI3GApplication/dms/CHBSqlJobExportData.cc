/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZN14CHBSqlJobQueryD2Ev=0x0831a294 _ZN19CHBSqlJobExportDataC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListP13CHBSqlExporteri=0x0831a368 _ZN19CHBSqlJobExportDataD1Ev=0x0831a320 _ZN19CHBSqlJobExportDataD0Ev=0x0831a2d0 _ZTV19CHBSqlJobExportData=0x09487e20 _ZdlPv=0x0807e414 _ZN24CHBSqlJobExportDataEventC1EiiRK12CHBSqlResultRK9CHBString=0x0831a17c _ZTV24CHBSqlJobExportDataEvent=0x09487df4 _ZN19CHBSqlJobExportDataC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListP14CHBSqlExporteri=0x0831a368 */
#pragma interface

#include "CHBSqlStatement.h"

#include "CHBSqlJobQuery.h"

extern const CHBSqlRowRange allRows __asm__("d_09487b9c");

class CHBSqlExporter {
public:
    virtual ~CHBSqlExporter();
};

class CHBSqlJobExportDataEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobExportDataEvent(int client, int id, const CHBSqlResult &result, const CHBString &message);
    virtual ~CHBSqlJobExportDataEvent();

private:
    int m_records;
};

class CHBSqlJobExportData : public CHBSqlJobQuery {
public:
    CHBSqlJobExportData(int client, int id, CHBSqlDatabase *database, const CHBString &query,
                        const CHBSqlStringList &parameters, CHBSqlExporter *exporter, int ownsExporter);
    virtual ~CHBSqlJobExportData();

private:
    CHBSqlExporter *m_exporter;
    int m_ownsExporter;
    int m_records;
};

CHBSqlJobExportDataEvent::CHBSqlJobExportDataEvent(int client, int id, const CHBSqlResult &result,
                                                   const CHBString &message)
    : CHBSqlJobEvent(client, id, result, message), m_records(0)
{
}

CHBSqlJobExportData::CHBSqlJobExportData(int client, int id, CHBSqlDatabase *database, const CHBString &query,
                                         const CHBSqlStringList &parameters, CHBSqlExporter *exporter,
                                         int ownsExporter)
    : CHBSqlJobQuery(client, id, database, query, parameters, allRows), m_exporter(exporter),
      m_ownsExporter(ownsExporter), m_records(0)
{
}

CHBSqlJobExportData::~CHBSqlJobExportData()
{
    if (m_ownsExporter) {
        delete m_exporter;
        m_exporter = 0;
    }
}
