/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN19CPTmcMMI3GEceConfigC1Ev=0x08558d4c _ZN19CPTmcMMI3GEceConfig11createTasksEP13CTmcTaskOwnerP11CTmcContextPP8CTmcTask=0x08558ba0 _ZN19CPTmcMMI3GEceConfig13createFiltersEP14CTmcFilterListP10CTmcSourcei=0x085590f4 _ZTV19CPTmcMMI3GEceConfig=0x0955c03c _ZN15CTmcCountryListC1Ev=0x08073e7c _ZN11CTmcStorageC1Eii=0x08558f0c _ZN16CTmcRouteStorageC1Eii=0x080d61d0 _ZN17CTmcRadiusStorageC1Eii=0x080d62bc _ZN15CTmcAreaStorageC1Eii=0x080d63a8 _ZN16CGTmcRouteFilterC1EP15CTmcStorageBaseS1_=0x080f99e8 _ZN29CGTmcSdarsNoFreeFlowingFilterC1EP15CTmcStorageBaseS1_=0x08d63be0 _ZN17CGTmcIsAreaFilterC1EP15CTmcStorageBaseS1_=0x08d641ec _ZN19CGTmcHasCoordFilterC1EP15CTmcStorageBaseS1_=0x080f9ae0 _ZN24CGTmcSdarsIncidentFilterC1EP15CTmcStorageBaseS1_=0x08d63d30 _ZN26CGTmcIsExtremeUrgentFilterC1EP15CTmcStorageBaseS1_=0x08d640f4 _ZN21CGTmc50kmRadiusFilterC1EP15CTmcStorageBaseS1_=0x08d645d4 _ZN16CGTmcClassFilterC1EiP15CTmcStorageBaseS1_=0x08d643dc _ZN18CGTmcCountryFilterC1EiP15CTmcStorageBaseS1_=0x08d642e4 _ZN28CGTmcRejectedEventCodeFilterC1EP17CTmcEventCodeListiP15CTmcStorageBaseS3_=0x08d63f18 _ZN8CTmcTaskC1EP11CTmcContextiPS_=0x080f930c _ZN15CTmcReceiveTaskC1EP11CTmcContextiiiP8CTmcTask=0x08d5fcc0 _ZN14CTmcFilterTaskC1EP13CTmcTaskOwnerP11CPTmcConfigP11CTmcContextiiP8CTmcTask=0x08d60cc0 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN15CTmcCountryListD1Ev=0x0804d504 */
#include "CPTmcMMI3GEceConfig.h"

static inline int countryCode(char first, char second)
{
    return first << 8 | second;
}

CPTmcMMI3GEceConfig::CPTmcMMI3GEceConfig()
{
    m_countries.append(countryCode('A', 'D'));
    m_countries.append(countryCode('A', 'T'));
    m_countries.append(countryCode('B', 'E'));
    m_countries.append(countryCode('C', 'H'));
    m_countries.append(countryCode('C', 'Z'));
    m_countries.append(countryCode('D', 'E'));
    m_countries.append(countryCode('D', 'K'));
    m_countries.append(countryCode('E', 'S'));
    m_countries.append(countryCode('F', 'R'));
    m_countries.append(countryCode('G', 'B'));
    m_countries.append(countryCode('I', 'E'));
    m_countries.append(countryCode('I', 'T'));
    m_countries.append(countryCode('L', 'I'));
    m_countries.append(countryCode('L', 'U'));
    m_countries.append(countryCode('M', 'C'));
    m_countries.append(countryCode('N', 'L'));
    m_countries.append(countryCode('N', 'O'));
    m_countries.append(countryCode('P', 'T'));
    m_countries.append(countryCode('S', 'E'));
    m_countries.append(countryCode('S', 'M'));
    m_countries.append(countryCode('V', 'A'));
    m_position = 0;
}

int CPTmcMMI3GEceConfig::nextCountry(int ownCountry)
{
    while (m_position < m_countries.count()) {
        if (m_countries.at(m_position) != ownCountry)
            return m_countries.at(m_position++);
        m_position++;
    }
    m_position = 0;
    return -1;
}

void CPTmcMMI3GEceConfig::createTasks(CTmcTaskOwner *owner, CTmcContext *context, CTmcTask **task)
{
    *task = new CTmcTask(context, -1, 0);
    CTmcReceiveTask *receiveTask = new CTmcReceiveTask(context, 1000, 200000, -2, *task);
    receiveTask->add(new CTmcFilterTask(owner, this, context, -1, 100, 0));
}

CTmcStorageBase *CPTmcMMI3GEceConfig::createCountryFilters(int ownCountry)
{
    int country = nextCountry(ownCountry);
    if (country == -1)
        return 0;
    CGTmcClassFilter *filter1;
    CGTmcClassFilter *filter2;
    CGTmcClassFilter *filter3;
    CGTmcClassFilter *filter4;
    CTmcStorage *class1 = new CTmcStorage(0, 1);
    CTmcStorage *class2 = new CTmcStorage(0, 1);
    CTmcStorage *class3 = new CTmcStorage(0, 1);
    CTmcStorage *class4 = new CTmcStorage(0, 1);
    CTmcStorage *otherClass = new CTmcStorage(0, 1);
    filter4 = new CGTmcClassFilter(4, class4, otherClass);
    filter3 = new CGTmcClassFilter(3, class3, filter4);
    filter2 = new CGTmcClassFilter(2, class2, filter3);
    filter1 = new CGTmcClassFilter(1, class1, filter2);
    CTmcStorageBase *others = createCountryFilters(ownCountry);
    return new CGTmcCountryFilter(country, filter1, others);
}

void CPTmcMMI3GEceConfig::createFilters(CTmcFilterList *filters, CTmcSource *source, int country)
{
    if (!filters)
        return;
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CTmcRouteStorage *route = new CTmcRouteStorage(0, 1);
        CGTmcClassFilter *filter1;
        CGTmcClassFilter *filter2;
        CGTmcClassFilter *filter3;
        CGTmcClassFilter *filter4;
        CTmcStorage *class1 = new CTmcStorage(0, 1);
        CTmcStorage *class2 = new CTmcStorage(0, 1);
        CTmcStorage *class3 = new CTmcStorage(0, 1);
        CTmcStorage *class4 = new CTmcStorage(0, 1);
        CTmcStorage *otherClass = new CTmcStorage(0, 1);
        filter4 = new CGTmcClassFilter(4, class4, otherClass);
        filter3 = new CGTmcClassFilter(3, class3, filter4);
        filter2 = new CGTmcClassFilter(2, class2, filter3);
        filter1 = new CGTmcClassFilter(1, class1, filter2);
        CTmcStorageBase *others = createCountryFilters(country);
        CGTmcCountryFilter *countryFilter = new CGTmcCountryFilter(country, filter1, others);
        CGTmcRouteFilter *routeFilter = new CGTmcRouteFilter(route, countryFilter);
        CTmcStorageBase *filter = new CGTmcRejectedEventCodeFilter(codes, 1, routeFilter, 0);
        if (filter)
            filter->setSource(source, 0);
        filters->append(filter);
    }
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CTmcRouteStorage *route = new CTmcRouteStorage(0, 1);
        CGTmcClassFilter *filter1;
        CGTmcClassFilter *filter2;
        CGTmcClassFilter *filter3;
        CGTmcClassFilter *filter4;
        CTmcStorage *class1 = new CTmcStorage(0, 1);
        CTmcStorage *class2 = new CTmcStorage(0, 1);
        CTmcStorage *class3 = new CTmcStorage(0, 1);
        CTmcStorage *class4 = new CTmcStorage(0, 1);
        CTmcStorage *otherClass = new CTmcStorage(0, 1);
        filter4 = new CGTmcClassFilter(4, class4, otherClass);
        filter3 = new CGTmcClassFilter(3, class3, filter4);
        filter2 = new CGTmcClassFilter(2, class2, filter3);
        filter1 = new CGTmcClassFilter(1, class1, filter2);
        CTmcStorageBase *others = createCountryFilters(country);
        CGTmcCountryFilter *countryFilter = new CGTmcCountryFilter(country, filter1, others);
        CGTmcRouteFilter *routeFilter = new CGTmcRouteFilter(route, countryFilter);
        CTmcStorageBase *filter = new CGTmcRejectedEventCodeFilter(codes, 1, routeFilter, 0);
        if (filter)
            filter->setSource(source, 1);
        filters->append(filter);
    }
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CTmcRouteStorage *route = new CTmcRouteStorage(0, 1);
        CGTmcClassFilter *filter1;
        CGTmcClassFilter *filter2;
        CGTmcClassFilter *filter3;
        CGTmcClassFilter *filter4;
        CTmcStorage *class1 = new CTmcStorage(0, 1);
        CTmcStorage *class2 = new CTmcStorage(0, 1);
        CTmcStorage *class3 = new CTmcStorage(0, 1);
        CTmcStorage *class4 = new CTmcStorage(0, 1);
        CTmcStorage *otherClass = new CTmcStorage(0, 1);
        filter4 = new CGTmcClassFilter(4, class4, otherClass);
        filter3 = new CGTmcClassFilter(3, class3, filter4);
        filter2 = new CGTmcClassFilter(2, class2, filter3);
        filter1 = new CGTmcClassFilter(1, class1, filter2);
        CTmcStorageBase *others = createCountryFilters(country);
        CGTmcCountryFilter *countryFilter = new CGTmcCountryFilter(country, filter1, others);
        CGTmcRouteFilter *routeFilter = new CGTmcRouteFilter(route, countryFilter);
        CTmcStorageBase *filter = new CGTmcRejectedEventCodeFilter(codes, 1, routeFilter, 0);
        if (filter)
            filter->setSource(source, 2);
        filters->append(filter);
    }
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CTmcRouteStorage *route = new CTmcRouteStorage(0, 1);
        CGTmcRouteFilter *routeFilter = new CGTmcRouteFilter(route, 0);
        CTmcStorageBase *filter = new CGTmcRejectedEventCodeFilter(codes, 1, routeFilter, 0);
        if (filter)
            filter->setSource(source, 3);
        filters->append(filter);
    }
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CGTmc50kmRadiusFilter *radiusFilter;
        CTmcRadiusStorage *radius = new CTmcRadiusStorage(0, 1);
        radiusFilter = new CGTmc50kmRadiusFilter(radius, 0);
        CGTmcIsExtremeUrgentFilter *urgentFilter = new CGTmcIsExtremeUrgentFilter(radiusFilter, 0);
        CTmcStorageBase *filter = new CGTmcRejectedEventCodeFilter(codes, 1, urgentFilter, 0);
        if (filter)
            filter->setSource(source, 4);
        filters->append(filter);
    }
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CTmcRouteStorage *route = new CTmcRouteStorage(0, 1);
        CGTmcSdarsNoFreeFlowingFilter *flowFilter = new CGTmcSdarsNoFreeFlowingFilter(route, 0);
        CTmcRadiusStorage *radius = new CTmcRadiusStorage(1, 1);
        CTmcAreaStorage *area = new CTmcAreaStorage(0, 1);
        CTmcAreaStorage *other = new CTmcAreaStorage(0, 1);
        CGTmcIsAreaFilter *areaFilter = new CGTmcIsAreaFilter(area, other);
        CGTmcHasCoordFilter *coordFilter = new CGTmcHasCoordFilter(radius, areaFilter);
        CGTmcSdarsIncidentFilter *incidentFilter = new CGTmcSdarsIncidentFilter(coordFilter, 0);
        CGTmcRouteFilter *routeFilter = new CGTmcRouteFilter(flowFilter, incidentFilter);
        CGTmcRejectedEventCodeFilter *filter = new CGTmcRejectedEventCodeFilter(codes, 1, routeFilter, 0);
        filter->setSource(source, 5);
        filters->append(filter);
    }
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CTmcRouteStorage *route = new CTmcRouteStorage(0, 1);
        CGTmcSdarsNoFreeFlowingFilter *flowFilter = new CGTmcSdarsNoFreeFlowingFilter(route, 0);
        CTmcRadiusStorage *radius = new CTmcRadiusStorage(1, 1);
        CTmcAreaStorage *area = new CTmcAreaStorage(0, 1);
        CTmcAreaStorage *other = new CTmcAreaStorage(0, 1);
        CGTmcIsAreaFilter *areaFilter = new CGTmcIsAreaFilter(area, other);
        CGTmcHasCoordFilter *coordFilter = new CGTmcHasCoordFilter(radius, areaFilter);
        CGTmcSdarsIncidentFilter *incidentFilter = new CGTmcSdarsIncidentFilter(coordFilter, 0);
        CGTmcRouteFilter *routeFilter = new CGTmcRouteFilter(flowFilter, incidentFilter);
        CGTmcRejectedEventCodeFilter *filter = new CGTmcRejectedEventCodeFilter(codes, 1, routeFilter, 0);
        filter->setSource(source, 6);
        filters->append(filter);
    }
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CTmcRouteStorage *route = new CTmcRouteStorage(0, 1);
        CGTmcSdarsNoFreeFlowingFilter *flowFilter = new CGTmcSdarsNoFreeFlowingFilter(route, 0);
        CTmcRadiusStorage *radius = new CTmcRadiusStorage(1, 1);
        CTmcAreaStorage *area = new CTmcAreaStorage(0, 1);
        CTmcAreaStorage *other = new CTmcAreaStorage(0, 1);
        CGTmcIsAreaFilter *areaFilter = new CGTmcIsAreaFilter(area, other);
        CGTmcHasCoordFilter *coordFilter = new CGTmcHasCoordFilter(radius, areaFilter);
        CGTmcSdarsIncidentFilter *incidentFilter = new CGTmcSdarsIncidentFilter(coordFilter, 0);
        CGTmcRouteFilter *routeFilter = new CGTmcRouteFilter(flowFilter, incidentFilter);
        CGTmcRejectedEventCodeFilter *filter = new CGTmcRejectedEventCodeFilter(codes, 1, routeFilter, 0);
        filter->setSource(source, 7);
        filters->append(filter);
    }
    {
        CTmcEventCodeList *codes = CTmcRejectedEventCodes::instance()->codes();
        CTmcRouteStorage *route = new CTmcRouteStorage(0, 1);
        CGTmcRouteFilter *routeFilter = new CGTmcRouteFilter(route, 0);
        CGTmcRejectedEventCodeFilter *filter = new CGTmcRejectedEventCodeFilter(codes, 1, routeFilter, 0);
        filter->setSource(source, 8);
        filters->append(filter);
    }
}
