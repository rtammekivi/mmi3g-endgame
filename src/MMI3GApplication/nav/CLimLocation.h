#ifndef CLIMLOCATION_H
#define CLIMLOCATION_H

#pragma interface

struct SNavPoint {
    int m_x;
    int m_y;
    int m_scale;
};

struct SNavArea {
    int m_x;
    int m_y;
    int m_minimumX;
    int m_minimumY;
    int m_maximumX;
    int m_maximumY;
};

class CLimArea : public SNavArea {
public:
    CLimArea();
    void extend(int x, int y) __asm__("FUN_08f0ba50");
};

struct SNavCorner {
    int m_x;
    int m_y;
};

class CLimPosition {
public:
    CLimPosition();
    const SNavCorner *point() const __asm__("FUN_0820e334");

private:
    SNavCorner m_point;
};

class CLimRectangle {
public:
    CLimRectangle();

private:
    CLimPosition m_corners[2];
};

class CLimText {
public:
    CLimText();
    virtual operator const char *() const;
    virtual int vf1();
    virtual int vf2();
    virtual int vf3();
    virtual int vf4();
    virtual int vf5();
    virtual int vf6();
    virtual int vf7();
    virtual int vf8();
    virtual int vf9();
    virtual int vf10();
    virtual int operator[](int index) const;

    int set(const CLimText *text) __asm__("FUN_08e7caf8");
    int set(const char *text) __asm__("FUN_08e7cb70");
    void cut(int size) __asm__("FUN_08e7cdc8");

private:
    int m_4[65];
};

class CRequestItem;

class CLimLocation {
public:
    enum Kind { Unknown, Position, Street, House, District, Place, Poi, Destination };
    enum { MaximumPoints = 32 };

    CLimLocation() __asm__("FUN_08f09bd8");
    const char *getStreet() const __asm__("FUN_08f09c38");
    const char *getName() const __asm__("FUN_08f09c54");
    int getPoiType() const __asm__("FUN_08f09c70");
    const SNavPoint *getPoint(unsigned index) const __asm__("FUN_08f09c84");
    unsigned getPointAmount() const __asm__("FUN_08f09cc8");
    int getHouse() const __asm__("FUN_08f09cdc");
    int isDistrict() const __asm__("FUN_08f09cec");
    int isPlace() const __asm__("FUN_08f09d04");
    int isPoi() const __asm__("FUN_08f09d1c");
    int isDestination() const __asm__("FUN_08f09d36");
    int isPosition() const __asm__("FUN_08f09d4e");
    int hasStreet() const __asm__("FUN_08f09d66");
    const char *getCity() const __asm__("FUN_08f0ba7e");
    const CLimRectangle *getArea() const __asm__("FUN_08f0ba94");
    void read(const CRequestItem *item) __asm__("FUN_08f0b498");

private:
    int m_house;
    CLimText m_city;
    CLimText m_street;
    CLimText m_name;
    int m_kind;
    SNavPoint m_points[MaximumPoints];
    unsigned m_pointAmount;
    CLimRectangle m_area;
    int m_poiType;
};

#endif
