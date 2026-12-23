#ifndef CGPROVIDER_H
#define CGPROVIDER_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGProvider_cpp[] __asm__("s_09a10f70");

class CHBMutex {
public:
    CHBMutex(int recursive, int shared);
    ~CHBMutex();

private:
    int m_0[2];
};

int lockMutex(CHBMutex *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutex *mutex) __asm__("FUN_0804bd28");

class CGMutexLock {
public:
    CGMutexLock(CHBMutex *mutex) : m_mutex(mutex) { lockMutex(m_mutex); }
    ~CGMutexLock() { unlockMutex(m_mutex); }

private:
    CHBMutex *m_mutex;
};

struct CGMapPosition {
    CGMapPosition &operator=(const CGMapPosition &other)
    {
        m_x = other.m_x;
        return *this;
    }

    double m_x;
};

struct CGProviderClient {
    int m_id;
    void *m_client;
};

struct CGProviderClientList {
    CGProviderClient &at(int index) __asm__("FUN_0933fb10");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGProviderClient *m_data;
    CGProviderClient m_default;
};

class CGPositionedArea;

class CGAreaHistory {
public:
    int add(const CGPositionedArea &area) __asm__("FUN_08d2c62c");
};

const CGMapPosition &positionOf(const CGPositionedArea &area, int index) __asm__("FUN_08d35678");

struct CGProviderPlace {
    CGProviderPlace() : m_kind(-18)
    {
        m_route[0] = 0;
        m_route[1] = 0;
        m_route[2] = 0;
        m_route[3] = 0;
    }
    CGProviderPlace &operator=(const CGProviderPlace &other)
    {
        m_route[0] = other.m_route[0];
        m_route[1] = other.m_route[1];
        m_route[2] = other.m_route[2];
        m_route[3] = other.m_route[3];
        m_kind = other.m_kind;
        return *this;
    }

    int m_route[4];
    char m_kind;
};

class CGProviderAccessor {
public:
    virtual ~CGProviderAccessor();
    virtual void v2();
    virtual int isEmpty() const;
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual unsigned count() const;
};

struct CGProviderSettings {
    int isVisible() const
    {
        if (!m_setting)
            hbAssertFailed(324, s_CGProvider_cpp);
        return *m_setting;
    }

    int *m_setting;
};

struct CGProviderRoute {
    int isReady() const { return m_accessor && !m_accessor->isEmpty(); }
    int hasPoints() const { return m_accessor && m_accessor->count(); }
    int isShown() const { return m_accessor && m_settings.isVisible(); }

    int m_0[4];
    CGProviderPlace m_place;
    int m_36[5];
    CGProviderAccessor *m_accessor;
    CGProviderSettings m_settings;
};

class CGProviderRoutes {
public:
    ~CGProviderRoutes();
    void cancel() __asm__("FUN_093464e4");
    int firstVisible(CGProviderPlace &place) const
    {
        if (m_first && m_first->isReady() && m_first->hasPoints()) {
            if (m_first->isShown()) {
                place = m_first->m_place;
                return true;
            }
        }
        return false;
    }

    int m_0[7];
    CGProviderClientList m_clients;
    int m_48[4];
    CGAreaHistory m_history;
    char m_65[231];
    CGProviderRoute *m_first;
    int m_300[41];
};

struct CGProviderArea {
    CGProviderArea();
    int operator==(const CGProviderArea &other) const __asm__("FUN_08d67eac");

    int m_values[4];
};

class CGProviderCamera {
public:
    int m_0[9];
};

struct CGProviderLabel {
    ~CGProviderLabel();

    int m_0[2];
};

struct CGProviderSymbol {
    CGProviderLabel m_label;
    int m_8[6];
};

struct CGProviderFrame {
    int m_values[4];
};

struct CGProviderElement {
    ~CGProviderElement() {}

    CGProviderPlace m_place;
    int m_first;
    int m_last;
    CGProviderFrame m_frame;
};

class CGProviderMap {
public:
    void setCamera(const CGProviderCamera &camera, int animate) __asm__("FUN_08d34bbc");
    void requestRedraw(int priority) __asm__("FUN_08d3a3e4");
};

class CGProviderInterface {
public:
    virtual void v0();
    virtual void v1();
};

class CGProviderNotifier {
public:
    virtual void v0();
};

class CGProvider : public CGProviderInterface, public CGProviderNotifier {
public:
    virtual ~CGProvider();
    void *findClient(int id) __asm__("FUN_0933fb48");
    void setArea(const CGPositionedArea &area) __asm__("FUN_0933fe74");
    bool hasVisibleRoute() __asm__("FUN_0933ee94");
    int visibleRoute(CGProviderPlace &place) __asm__("FUN_0933ef34");
    int currentElement(CGProviderPlace &place, int &first, int &last, CGProviderFrame *frame) const __asm__("FUN_0933e93c");
    int nextElement(CGProviderPlace &place, int &first, int &last, CGProviderFrame *frame) __asm__("FUN_0933e9cc");
    void zoomToBoxAndScale(const CGProviderArea &box, double scale) __asm__("FUN_0933f360");
    void zoomToRoutes() __asm__("FUN_0933f988");
    void zoomToRoutes(int fromCar, int keepScale) __asm__("FUN_0933fa3c");

private:
    void updateArea() __asm__("FUN_0933fbc4");
    void updateViewport(const CGProviderArea &box, double scale) __asm__("FUN_0933f0ec");
    double overviewBoxAndScale(CGProviderArea &box, int fromCar) __asm__("FUN_0933f420");

    CGProviderMap *m_map;
    CGProviderRoutes m_routes;
    double m_maxScale;
    double m_minScale;
    CGMapPosition m_position;
    double m_scale;
    CGProviderCamera m_camera;
    CGProviderArea m_viewport;
    int m_fromCar;
    CGProviderSymbol m_symbols[3];
    int m_isActive;
    CGProviderLabel m_label;
    int m_hasNext;
    CGProviderElement m_elements[2];
    int m_current;
    int m_mode;
    CHBMutex m_mutex;
};

#endif
