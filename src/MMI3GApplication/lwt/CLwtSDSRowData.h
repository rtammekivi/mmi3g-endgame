#ifndef CLWTSDSROWDATA_H
#define CLWTSDSROWDATA_H

#pragma interface

#include "CLwtSDSDataCollector.h"
#include "CLwtSDSFileHeader.h"

class CLwtSDSRowData : public CLwtSDSFileText {
public:
    enum { TextSize = 1024, ColumnSize = 1024 };

    CLwtSDSRowData(CLwtSDSFileHeader &header, ILwtSDSDataCollector &collector);
    virtual ~CLwtSDSRowData();

    char m_text[TextSize];
};

#endif
