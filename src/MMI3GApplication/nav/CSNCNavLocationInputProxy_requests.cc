/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CSelectionCriteriaaSERKS_=0x08e3abb0 _ZN13CHBStringListaSERKS_=0x080b1208 __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceLocationInputCtrl.h"
#include "requestValue.h"

struct CSNCNavLocationInputParameters {
    CMostHandle m_handle;
    unsigned short m_language;
    CSelectionCriteria m_listCriteria;
    CSelectionCriteria m_criteria;
    int m_start;
    unsigned char m_count;
    unsigned char m_mode;
    unsigned char m_matchMode;
    int m_plusStart;
    int m_plusCount;
    int m_plusType;
    unsigned char m_plusMode;
    unsigned char m_plusSorting;
    int m_plusFlags;
    CSelectionCriteria m_plusCriteria;
    CSelectionCriteria m_prepareCriteria;
    CHBString m_listName;
    int m_272;
    CHBString m_infoName;
    CHBString m_infoLanguage;
    CHBStringList m_entries;
    CHBString m_name;
    CHBString m_from;
    CHBString m_to;
};

struct CSNCNavLocationInputMessage : public CHBRequestMessage {
    CSNCNavLocationInputParameters m_parameters;
};

void CSNCNavLocationInputProxy::transformCriteria(const CMostHandle &handle, const CSelectionCriteria &criteria)
{
    CSNCNavLocationInputMessage *message = createMessage(2);
    CSNCNavLocationInputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_criteria = criteria;
    post(message);
}

void CSNCNavLocationInputProxy::valueCount(const CMostHandle &handle, const CSelectionCriteria &criteria, const int type)
{
    CSNCNavLocationInputMessage *message = createMessage(3);
    CSNCNavLocationInputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_listCriteria = criteria;
    parameters.m_start = requestValue(type);
    post(message);
}

void CSNCNavLocationInputProxy::valueList(const CMostHandle &handle, const CSelectionCriteria &criteria, const int start, const unsigned char count, const unsigned char mode)
{
    CSNCNavLocationInputMessage *message = createMessage(4);
    CSNCNavLocationInputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_listCriteria = criteria;
    parameters.m_start = requestValue(start);
    parameters.m_count = requestValue(count);
    parameters.m_mode = requestValue(mode);
    post(message);
}

void CSNCNavLocationInputProxy::bestMatch(const CMostHandle &handle, const unsigned char mode, const CSelectionCriteria &criteria)
{
    CSNCNavLocationInputMessage *message = createMessage(7);
    CSNCNavLocationInputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_matchMode = requestValue(mode);
    parameters.m_criteria = criteria;
    post(message);
}

void CSNCNavLocationInputProxy::bestMatchPlus(const CMostHandle &handle, const int start, const int count, const int type, const unsigned char mode, const unsigned char sorting, const int flags, const CSelectionCriteria &criteria)
{
    CSNCNavLocationInputMessage *message = createMessage(12);
    CSNCNavLocationInputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_plusStart = requestValue(start);
    parameters.m_plusCount = requestValue(count);
    parameters.m_plusType = requestValue(type);
    parameters.m_plusMode = requestValue(mode);
    parameters.m_plusSorting = requestValue(sorting);
    parameters.m_plusFlags = requestValue(flags);
    parameters.m_plusCriteria = criteria;
    post(message);
}

void CSNCNavLocationInputProxy::prepareList(const CMostHandle &handle, const CSelectionCriteria &criteria, const CHBString &name)
{
    CSNCNavLocationInputMessage *message = createMessage(8);
    CSNCNavLocationInputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_prepareCriteria = criteria;
    parameters.m_listName = name;
    post(message);
}

void CSNCNavLocationInputProxy::listInfo(const CMostHandle &handle, const CSelectionCriteria &criteria, const CHBString &name, const CHBString &language)
{
    CSNCNavLocationInputMessage *message = createMessage(10);
    CSNCNavLocationInputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_prepareCriteria = criteria;
    parameters.m_infoName = name;
    parameters.m_infoLanguage = language;
    post(message);
}

void CSNCNavLocationInputProxy::translateList(const CMostHandle &handle, const CHBStringList &entries, const CHBString &name, const CHBString &from, const CHBString &to)
{
    CSNCNavLocationInputMessage *message = createMessage(11);
    CSNCNavLocationInputParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_entries = entries;
    parameters.m_name = name;
    parameters.m_from = from;
    parameters.m_to = to;
    post(message);
}
