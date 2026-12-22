/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"
#include "CHBString.h"

class CMmeDBParams {
public:
    void setDatabase(const CHBString &database) { m_database = database; }
    void setQuery(const CHBString &query) { m_query = query; }
    void setStart(const int &start) { m_start = start; }
    void setLength(const int &length) { m_length = length; }

private:
    CHBString m_database;
    CHBString m_query;
    int m_start;
    int m_length;
};

struct CMmeDBRequest : public CHBRequestMessage {
    CMmeDBParams m_params;
};

class CSGMmeDBProxy : public CHBRequestProxy {
public:
    int query(const void *owner, const CHBString &database, const CHBString &query, const int &start, int length) __asm__("FUN_08456028");

private:
    CMmeDBRequest *newRequest(int code) __asm__("FUN_08455fd8");
};

int CSGMmeDBProxy::query(const void *owner, const CHBString &database, const CHBString &query, const int &start, int length)
{
    attach(0x80000001, ++m_sequence, owner);
    CMmeDBRequest *request = newRequest(0);
    CMmeDBParams &params = request->m_params;
    params.setDatabase(database);
    params.setQuery(query);
    params.setStart(start);
    params.setLength(length);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
