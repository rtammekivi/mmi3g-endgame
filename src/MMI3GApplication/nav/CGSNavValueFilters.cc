/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CNavValueListPageC1ERKS_=0x081018e0 _ZN17CNavValueListPageD1Ev=0x08100ca8 _ZN23CGSNavCriterionPriorityC1ERKiS1_=0x08121294 _ZN23CGSNavCriterionPriorityD1Ev=0x081135f0 _ZN25CGSNavCriterionPrioritiesC1Ev=0x08121258 _ZN25CGSNavCriterionPrioritiesD1Ev=0x08113600 */
#include "CGSNavValueFilters.h"

inline int isEither(int value, int first, int second)
{
    return value == first || value == second;
}

void CGSNavSingleTownFilter::filter(CNavValueListPage &values)
{
    int found = -1;
    for (int i = 0; i < values.count();) {
        if (values.at(i).m_criterion == 16) {
            values.remove(i, i);
        } else if (values.at(i).m_criterion == 20) {
            if (found == -1) {
                found = i;
                i++;
            } else {
                values.remove(found, found);
            }
        } else if (values.at(i).m_criterion == 2) {
            if (found == -1) {
                found = i;
                i++;
            } else {
                values.remove(i, i);
            }
        } else {
            i++;
        }
    }
}

void CGSNavStreetFirstValueFilter::filter(CNavValueListPage &values)
{
    CNavValueListPage copy(values);
    int criterion = 0;
    int index = 0;
    for (int i = 0; i < values.count(); i++) {
        if (values.at(i).m_criterion == 20) {
            if (criterion != 18) {
                criterion = 20;
                index = i;
            }
        } else if (values.at(i).m_criterion == 18 || values.at(i).m_criterion == 1) {
            criterion = values.at(i).m_criterion;
            index = i;
        }
    }
    values.clear();
    if (criterion)
        values.append(copy.at(index));
    else
        values = copy;
}

void CGSNavTownFirstValueFilter::filter(CNavValueListPage &values)
{
    CNavValueListPage copy(values);
    int criterion = 0;
    int index = 0;
    for (int i = 0; i < values.count(); i++) {
        if (values.at(i).m_criterion == 18 || values.at(i).m_criterion == 1) {
            if (criterion != 20) {
                criterion = values.at(i).m_criterion;
                index = i;
            }
        } else if (values.at(i).m_criterion == 20) {
            criterion = 20;
            index = i;
        }
    }
    values.clear();
    if (criterion)
        values.append(copy.at(index));
    else
        values = copy;
}

void CGSNavPhonemeFirstValueFilter::filter(CNavValueListPage &values)
{
    CNavValueListPage copy(values);
    int criterion = 0;
    int index = 0;
    for (int i = 0; i < values.count(); i++) {
        if (values.at(i).m_criterion == 9) {
            criterion = 9;
            index = i;
        } else if (values.at(i).m_criterion == 18 || values.at(i).m_criterion == 1) {
            int isNotPhoneme = criterion != 9;
            int isNotTown = criterion != 20;
            if (isNotPhoneme & isNotTown) {
                criterion = values.at(i).m_criterion;
                index = i;
            }
        } else if (values.at(i).m_criterion == 20) {
            if (criterion != 9) {
                criterion = 20;
                index = i;
            }
        }
    }
    values.clear();
    if (criterion)
        values.append(copy.at(index));
    else
        values = copy;
}

void CGSNavDefaultValueFilter::filter(CNavValueListPage &values)
{
    CNavValueListPage copy(values);
    int criterion = 0;
    int index = 0;
    for (int i = 0; i < values.count(); i++) {
        if (values.at(i).m_criterion == 18 || values.at(i).m_criterion == 1) {
            if (!criterion) {
                criterion = values.at(i).m_criterion;
                index = i;
            }
        } else if (values.at(i).m_criterion == 20) {
            criterion = 20;
            index = i;
        } else if (values.at(i).m_criterion != 16 && values.at(i).m_criterion != 9) {
            if (isEither(criterion, 0, 18) || criterion == 1) {
                criterion = values.at(i).m_criterion;
                index = i;
            }
        }
    }
    values.clear();
    if (criterion)
        values.append(copy.at(index));
    else
        values = copy;
}

void CGSNavPoiFirstValueFilter::filter(CNavValueListPage &values)
{
    CNavValueListPage copy(values);
    int criterion = 0;
    int index = 0;
    for (int i = 0; i < values.count(); i++) {
        if (values.at(i).m_criterion == 18 || values.at(i).m_criterion == 1) {
            if (!criterion) {
                criterion = values.at(i).m_criterion;
                index = i;
            }
        } else if (values.at(i).m_criterion == 20) {
            if (criterion != 16) {
                criterion = values.at(i).m_criterion;
                index = i;
            }
        } else if (values.at(i).m_criterion == 16) {
            criterion = 16;
            index = i;
        }
    }
    values.clear();
    if (criterion)
        values.append(copy.at(index));
    else
        values = copy;
}

void CGSNavPriorityValueFilter::filter(CNavValueListPage &values, const CGSNavCriterionOrder &order)
{
    CGSNavCriterionPriorities priorities;
    for (int i = 0; i < order.count(); i++) {
        const int &criterion = order.at(i);
        priorities.append(CGSNavCriterionPriority(criterion, order.count() - i));
    }
    CNavValueListPage copy(values);
    int priority = 0;
    int index = 0;
    for (int i = 0; i < values.count(); i++) {
        for (int j = 0; j < priorities.count(); j++) {
            if (priorities.at(j).m_criterion == values.at(i).m_criterion && priority < priorities.at(j).m_priority) {
                priority = priorities.at(j).m_priority;
                index = i;
            }
        }
    }
    values.clear();
    if (priority)
        values.append(copy.at(index));
    else
        values = copy;
}
