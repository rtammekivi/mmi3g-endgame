/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZN14CHBSqlJobQueryD2Ev=0x0831a294 _ZN19CHBSqlJobExportDataC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListP14CHBSqlExporteri=0x0831a368 _ZN19CHBSqlJobExportDataD0Ev=0x0831a2d0 _ZN19CHBSqlJobExportDataD1Ev=0x0831a320 _ZN24CHBSqlJobExportDataEventC1EiiRK12CHBSqlResultRK9CHBString=0x0831a17c _ZTV19CHBSqlJobExportData=0x09487e20 _ZTV24CHBSqlJobExportDataEvent=0x09487df4 _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBSqlStatement.h"

#include "CHBSqlJobExportData.h"

extern const CHBSqlRowRange allRows __asm__("d_09487b9c");

class CHBSqlJobExportDataEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobExportDataEvent(int client, int id, const CHBSqlResult &result, const CHBString &message);
    virtual ~CHBSqlJobExportDataEvent();

private:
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
