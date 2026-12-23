#ifndef CLWTSDSGETLISTINFO_H
#define CLWTSDSGETLISTINFO_H

#pragma interface

#include "CLwtPoiCategorieSpeller.h"
#include "CLwtPoiSearchResultBase.h"
#include "CLwtSDSFileIO.h"
#include "CLwtSDSListRequest.h"
#include "CLwtSDSOptionString.h"

class CLwtSDSGetListInfo : public CLwtPoiSearchResultBase, public CLwtJobBase {
public:
    enum { OptionSeparator = ';', OptionAssignment = '=', ResultType = 11, LanguageSize = 8 };

    CLwtSDSGetListInfo(CLwtPoiCategorieSpeller *speller);
    virtual ~CLwtSDSGetListInfo();
    virtual int handleResult(const CLwtPoiResultHandle &handle) __asm__("FUN_08f18e74");
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f19cb8");

    int getOption(const char *options, const char *name, char separator, char *value, unsigned size) __asm__("FUN_08f18db4");
    void getPoiInfo(SLwtSDSListRequest *request, CLwtSDSOptionString &amount, CLwtSDSOptionString &format, CLwtSDSOptionString &language, int hasPhonemes,
                    CLwtSDSOptionString &phonemes) __asm__("FUN_08f19240");
    int getLanguage(const char *name, char *language) __asm__("FUN_08f19360");
    void getStreetInfo(CISLitColumns *columns, const SLwtPosition *position, CLwtSDSOptionString &amount, CLwtSDSOptionString &format,
                       CLwtSDSOptionString &language, CLwtSDSOptionString &size, int hasPhonemes, CLwtSDSOptionString &phonemes, int radius, int maximumSize)
        __asm__("FUN_08f193ec");
    int hasPhonemes(CISLitColumns *columns) __asm__("FUN_08f19810");
    void readDirectory(CISLitColumns *columns, CLwtSDSOptionString &format, CLwtSDSOptionString &language, int &hasPhonemes) __asm__("FUN_08f198b0");
    void addLanguage(const char *country, CLwtSDSOptionString &language) __asm__("FUN_08f19a64");
    void getListInfo(CISLitColumns *columns, CLwtSDSOptionString &amount, CLwtSDSOptionString &format, CLwtSDSOptionString &language, int hasPhonemes,
                     CLwtSDSOptionString &phonemes) __asm__("FUN_08f19b90");

private:
    CLwtPoiCategorieSpeller *m_speller;
    CLwtSDSFileIO m_file;
};

#endif
