#ifndef CLWTSDSPREPARELIST_H
#define CLWTSDSPREPARELIST_H

#pragma interface

#include "CLwtJobBase.h"
#include "CLwtPoiCategorieSpeller.h"
#include "CLwtPoiSearchResultBase.h"
#include "CLwtSDSDataCollector.h"
#include "CLwtSDSFileHeader.h"
#include "CLwtSDSFileIO.h"
#include "CLwtSDSListRequest.h"

class CLwtPoiSearchManager;

class CLwtSDSPrepareList : public CLwtPoiSearchResultBase, public CLwtJobBase {
public:
    enum { OptionSeparator = ';', ModeSize = 32, TextSize = 256, ResultType = 7 };

    CLwtSDSPrepareList(CLwtPoiSearchManager *manager, CLwtPoiCategorieSpeller *speller);
    virtual ~CLwtSDSPrepareList();
    virtual int handleResult(const CLwtPoiResultHandle &handle) __asm__("FUN_08f18210");
    virtual int openDatabase() __asm__("FUN_08f171e0");
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f17d44");

    int getOption(const char *options, const char *name, char separator, char *value, unsigned size) __asm__("FUN_08f17230");
    int getListType(const SLwtSDSListRequest *request) __asm__("FUN_08f172f8");
    int writeFile(CLwtSDSFileIO &file, CLwtSDSFileHeader &header, ILwtSDSDataCollector &collector) __asm__("FUN_08f17328");
    int createListSpellChars(SLwtSDSListRequest *request, CLwtSDSFileIO &file, CLwtSDSFileHeader &header) __asm__("FUN_08f173f4");
    int createListStrFirst(SLwtSDSListRequest *request, CLwtSDSFileIO &file, CLwtSDSFileHeader &header, int radius, int maximumSize, int *size)
        __asm__("FUN_08f17540");
    int createListPoi(SLwtSDSListRequest *request, CLwtSDSFileIO &file, CLwtSDSFileHeader &header) __asm__("FUN_08f177b0");
    int createList(CISLitColumns *columns, CLwtSDSFileIO &file, CLwtSDSFileHeader &header) __asm__("FUN_08f17ad0");

private:
    CLwtPoiSearchManager *m_manager;
    CLwtPoiCategorieSpeller *m_speller;
    int m_isLatin1;
};

#endif
