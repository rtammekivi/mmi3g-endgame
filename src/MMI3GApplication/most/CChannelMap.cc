/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CSourceListC1Ev=0x08085636 */

class CByteList {
public:
    const unsigned char &operator[](int index) const __asm__("FUN_08085ef4");
    int size() const { return m_0; }

private:
    int m_0;
};

int countValue(int unused, const CByteList &list, unsigned char value) __asm__("FUN_08749e98");

int countValue(int unused, const CByteList &list, unsigned char value)
{
    int count = 0;
    for (int i = 0; i < list.size(); i++)
        count += list[i] == value;
    return count;
}

struct CChannelEntry {
    int m_0;
    int m_4;
};

class CChannelList {
public:
    int find(const unsigned char &key) __asm__("FUN_08745118");
    CChannelEntry &operator[](int index) __asm__("FUN_08744b50");
    int size() const { return m_0; }

private:
    int m_0;
};

class CSourceList {
public:
    CSourceList() __asm__("FUN_08085636");
    CSourceList(const CSourceList &list);
    int find(const CChannelEntry &key) __asm__("FUN_08346f6c");
    void append(const CChannelEntry &key) __asm__("FUN_08066ae0");

private:
    int m_0[4];
};

class CChannelMap {
public:
    CSourceList sources() __asm__("FUN_08748b00");
    unsigned char lookup(unsigned char key) __asm__("FUN_08748c14");

private:
    int m_0;
    CChannelList m_4;
};

CSourceList CChannelMap::sources()
{
    CSourceList list;
    for (int i = 0; i < m_4.size(); i++) {
        if (list.find(m_4[i]) == -1)
            list.append(m_4[i]);
    }
    return list;
}

unsigned char CChannelMap::lookup(unsigned char key)
{
    unsigned char value = 0;
    if (m_4.find(key) != -1)
        value = m_4[m_4.find(key)].m_4;
    return value;
}

struct CRoute {
    unsigned char m_0;
    unsigned char m_1;
};

struct CRouteEntry {
    int m_0;
    CRoute *m_4;
};

class CRouteList {
public:
    int find(const unsigned char &key) __asm__("FUN_08748bd0");
    CRouteEntry &operator[](int index) __asm__("FUN_087487e0");
    int size() const { return m_0; }

private:
    int m_0;
    int m_4[6];
};

struct CDeviceRoutes {
    CRouteList m_0;
    CRouteList m_28;
};

struct CDeviceEntry {
    int m_0;
    CDeviceRoutes *m_4;
};

class CDeviceList {
public:
    int find(const int &key) __asm__("FUN_08748d8c");
    CDeviceEntry &operator[](int index) __asm__("FUN_087487cc");

private:
    int m_0;
};

class CRouteTable {
public:
    int findSink(int device, unsigned char index, unsigned char *block, unsigned char *channel)
        __asm__("FUN_08748dd0");
    int findSource(int device, unsigned char index, unsigned char *block, unsigned char *channel)
        __asm__("FUN_08748e50");

private:
    char m_0[44];
    CDeviceList m_44;
};

int CRouteTable::findSink(int device, unsigned char index, unsigned char *block, unsigned char *channel)
{
    int position = m_44.find(device);
    if (position != -1) {
        CRouteList &routes = m_44[position].m_4->m_28;
        if (index < routes.size()) {
            int route = routes.find(index);
            if (route >= 0) {
                CRoute *found = routes[route].m_4;
                *block = found->m_0;
                *channel = found->m_1;
                return 1;
            }
        }
    }
    return 0;
}

int CRouteTable::findSource(int device, unsigned char index, unsigned char *block, unsigned char *channel)
{
    int position = m_44.find(device);
    if (position != -1) {
        CRouteList &routes = m_44[position].m_4->m_0;
        if (index < routes.size()) {
            int route = routes.find(index);
            if (route >= 0) {
                CRoute *found = routes[route].m_4;
                *block = found->m_0;
                *channel = found->m_1;
                return 1;
            }
        }
    }
    return 0;
}
