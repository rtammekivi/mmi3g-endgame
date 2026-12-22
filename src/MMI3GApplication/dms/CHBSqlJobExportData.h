#ifndef CHBSQLJOBEXPORTDATA_H
#define CHBSQLJOBEXPORTDATA_H

#pragma interface

#include "CHBSqlJobQuery.h"

class CHBSqlExporter {
public:
    virtual ~CHBSqlExporter();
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

#endif
