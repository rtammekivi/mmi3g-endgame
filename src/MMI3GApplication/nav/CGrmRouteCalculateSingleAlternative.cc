/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CAvoidListQueryC1Ev=0x0822b678 _ZN15CAvoidListQueryD1Ev=0x0822b6a4 _ZN17CAlternativeQueryC1Ei=0x0822bc78 _ZN17CAlternativeQueryD1Ev=0x0822b79c _ZN9CWayQueryC1Eiii=0x0821289c _ZN9CWayQueryD1Ev=0x082128e0 */
#include "CNavTrace.h"

extern const CNavTraceChannel wayInfoTrace __asm__("d_09b0dac8");
extern const CNavTraceChannel wayInfoErrorTrace __asm__("d_09b0dad8");
extern const char s_cannotUse[] __asm__("s_094237c8");
extern const char s_smart[] __asm__("s_0942385c");
extern const char s_alternative[] __asm__("s_094238c8");

struct CRoadIds {
    int m_first;
    int m_values[1];
    int m_text;
    int m_last;
};

struct CWayText {
    char m_values[18];
    signed char m_count;
    char m_reserved[4];
};

class CWayQuery {
public:
    CWayQuery(int route, int id, int alternative);
    ~CWayQuery();
    int getWay() __asm__("FUN_08212934");

private:
    int m_values[6];
};

class CWayKey {
public:
    int getRoad() __asm__("FUN_081fd05a");
    int getCountry() __asm__("FUN_081fd06a");
    int getTile() __asm__("FUN_081fd04a");
};

class CAlternativeWay {
public:
    int getWay() __asm__("FUN_08214868");
    CWayKey *getKey() __asm__("FUN_08214880");
};

class CAvoidList {
public:
    int removeAll(int route, int alternative, int kind) __asm__("FUN_08217440");
    CAlternativeWay *add(int way, int kind, int count, int route, int alternative, int id) __asm__("FUN_0821738c");
};

class CAvoidListQuery {
public:
    CAvoidListQuery();
    ~CAvoidListQuery();
    CAvoidList *getList() __asm__("FUN_0822b6f8");

private:
    int m_values[3];
};

class CAlternativeQuery {
public:
    CAlternativeQuery(int way);
    ~CAlternativeQuery();
    CAlternativeWay *getEntry(unsigned int index) __asm__("FUN_08229f50");
    unsigned int getCount() { return m_entries.getCount(); }

private:
    struct CEntries {
        unsigned int getCount() __asm__("FUN_08229fa0");

        int m_values[7];
    };

    int m_values[51];
    CEntries m_entries;
};

class CRouteDatabase {
public:
    virtual void v0();
    virtual void v1();
    virtual void find(void *query);
};

class CRouteOptions {
public:
    int getRoute() __asm__("FUN_0821d6d4");
    int getId() __asm__("FUN_0821d6fc");
    int getAlternative() __asm__("FUN_0821d6e8");
    int addWay(int way, int kind) __asm__("FUN_0821d430");

private:
    int m_values[75];
};

int readRoadIds(int way, CRoadIds *ids) __asm__("FUN_08212d14");
int readWayText(int text, CWayText *result) __asm__("FUN_08ed3664");

class CGrmRouteCalculateSingleAlternative {
public:
    int initNextCalculation() __asm__("FUN_0822a020");
    int hasNext() __asm__("FUN_08209f28");

private:
    int m_values[2];
    CRouteOptions m_options;
    CRouteDatabase *m_database;
};

int CGrmRouteCalculateSingleAlternative::initNextCalculation()
{
    int isReady = 0;
    if (hasNext()) {
        CWayQuery query(m_options.getRoute(), m_options.getId(), m_options.getAlternative());
        m_database->find(&query);
        int way = query.getWay();
        CRoadIds ids;
        CWayText text;
        if (way && readRoadIds(way, &ids) && !readWayText(ids.m_text, &text) && text.m_count > 0) {
            int count = 0;
            CAvoidListQuery avoid;
            m_database->find(&avoid);
            CAvoidList *list = avoid.getList();
            if (list) {
                list->removeAll(m_options.getRoute(), m_options.getAlternative(), 6);
                CAlternativeQuery alternatives(way);
                m_database->find(&alternatives);
                for (unsigned int i = 0; i < alternatives.getCount(); i++) {
                    CAlternativeWay *entry = alternatives.getEntry(i);
                    if (entry) {
                        int id = entry->getWay();
                        if (id != -1) {
                            CAlternativeWay *added = list->add(id, 6, 1, m_options.getRoute(),
                                                               m_options.getAlternative(), m_options.getId());
                            if (added && m_options.addWay(added->getWay(), 6))
                                count++;
                        } else {
                            navTrace(wayInfoTrace, s_cannotUse, entry->getKey()->getRoad(), entry->getKey()->getCountry(),
                                     entry->getKey()->getTile());
                        }
                    }
                }
            }
            if (count > 0)
                navTrace(wayInfoTrace, s_smart, count, m_options.getRoute(), m_options.getAlternative(),
                         m_options.getId());
            else
                navTrace(wayInfoErrorTrace, s_alternative, m_options.getRoute(), m_options.getAlternative(),
                         m_options.getId());
        }
        isReady = 1;
    }
    return isReady;
}
