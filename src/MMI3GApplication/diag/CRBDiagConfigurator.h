#ifndef CRBDIAGCONFIGURATOR_H
#define CRBDIAGCONFIGURATOR_H

#pragma interface

#include "CRBDiagBlockFactory.h"

struct FILE;
class CDiagNextLayer;

class CDiagNextLayers {
public:
    CDiagNextLayer *find(const CHBString &name) const __asm__("FUN_08fda984");
};

class CRBDiagBlockTable {
public:
    CRBDiagBlockTable();
    ~CRBDiagBlockTable();
    void append(CRBDiagBlock *const &block) __asm__("FUN_093a5d3c");
    CRBDiagBlock *&operator[](int index) __asm__("FUN_093a5ab0");

private:
    int m_0[4];
};

class CRBDiagConfigurator {
public:
    enum { TagList = 1, TagListEnd, TagConfiguration, TagConfigurationEnd, TagFileEnd };
    enum {
        TagConnection = 6,
        TagValueConnection,
        TagService,
        TagDefaultTrigger,
        TagInitialTrigger,
        TagCalculate = 32,
        TagCalculateRange,
        TagCollector,
        TagTextCollector,
        TagConst,
        TagDebug,
        TagFormat,
        TagIOSub = 40,
        TagLength,
        TagNextLayer,
        TagPass,
        TagQueue,
        TagSelect,
        TagServiceBlock,
        TagTable,
        TagTimer,
        TagComponent,
        TagMessageInfo
    };

    CRBDiagConfigurator(CRBDiagBlockFactory *factory, CDiagNextLayers *nextLayers);
    virtual ~CRBDiagConfigurator();

    int load(FILE *file) __asm__("FUN_093a94bc");

private:
    void error(const char *text) __asm__("FUN_093a93f8");
    int readError(int position) __asm__("FUN_093a9420");
    int isValid() const { return m_errors == 0; }

    CRBDiagBlockFactory *m_factory;
    CDiagNextLayers *m_nextLayers;
    CRBDiagBlockTable m_blocks;
    int m_errors;
};

#endif
