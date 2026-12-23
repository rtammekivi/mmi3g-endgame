/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CLimListGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f033b4 _ZN12CLimCountGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f02f38 _ZN12CLimSpellGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f02ae0 _ZN13CLimDetailGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f01584 _ZN21CLimSelectionCriteriaC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f00ce4 _ZN11CLimNewTripC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f00450 _ZN13CLimKillRouteC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f00228 _ZN18CLimSDSPrepareListC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efefb8 _ZN15CLimSDSFreeListC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efedd4 _ZN20CLimSDSTranslateListC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efe2d0 _ZN18CLimSDSGetListInfoC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efe784 _ZN32CLimLocationDescriptionTransformC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efc014 _ZN16CLimTryBestMatchC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08effba8 _ZN20CLimTryBestMatchPlusC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08eff4c4 */
#pragma interface
#include "CLim.h"

class CLimListGet : public CLimFunction {
public:
    CLimListGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[170];
};

class CLimCountGet : public CLimFunction {
public:
    CLimCountGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[3];
};

class CLimSpellGet : public CLimFunction {
public:
    CLimSpellGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[1];
};

class CLimDetailGet : public CLimFunction {
public:
    CLimDetailGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[8];
};

class CLimSelectionCriteria : public CLimFunction {
public:
    CLimSelectionCriteria(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[2];
};

class CLimNewTrip : public CLimFunction {
public:
    CLimNewTrip(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
};

class CLimKillRoute : public CLimFunction {
public:
    CLimKillRoute(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[1];
};

class CLimSDSPrepareList : public CLimFunction {
public:
    CLimSDSPrepareList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
};

class CLimSDSFreeList : public CLimFunction {
public:
    CLimSDSFreeList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
};

class CLimSDSTranslateList : public CLimFunction {
public:
    CLimSDSTranslateList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[9];
};

class CLimSDSGetListInfo : public CLimFunction {
public:
    CLimSDSGetListInfo(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[8];
};

class CLimLocationDescriptionTransform : public CLimFunction {
public:
    CLimLocationDescriptionTransform(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[3];
};

class CLimTryBestMatch : public CLimFunction {
public:
    CLimTryBestMatch(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[1];
};

class CLimTryBestMatchPlus : public CLimFunction {
public:
    CLimTryBestMatchPlus(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);

private:
    int m_32[2];
};

void CLim::createFunctions()
{
    m_functions[2] = new CLimListGet(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[1] = new CLimCountGet(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[3] = new CLimSpellGet(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[4] = new CLimDetailGet(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[0] = new CLimSelectionCriteria(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[5] = new CLimNewTrip(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[6] = new CLimKillRoute(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[8] = new CLimSDSPrepareList(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[9] = new CLimSDSFreeList(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[10] = new CLimSDSTranslateList(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[7] = new CLimSDSGetListInfo(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[13] = new CLimLocationDescriptionTransform(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[11] = new CLimTryBestMatch(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
    m_functions[12] = new CLimTryBestMatchPlus(m_resultQueue, m_reader, (int)&m_resultRing, (int)&m_jobs, (CLimPoiSearcher *)&m_sender);
}
