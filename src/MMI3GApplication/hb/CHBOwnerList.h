#ifndef CHBOWNERLIST_H
#define CHBOWNERLIST_H

#pragma interface

class CHBOwned {
public:
    virtual ~CHBOwned();
};

class CHBOwnedList {
public:
    CHBOwnedList();
    ~CHBOwnedList();

    int count() const { return m_count; }
    CHBOwned *&at(int index) __asm__("FUN_0805f3e4");
    void remove(CHBOwned *const &object) __asm__("FUN_0807bf28");

private:
    int m_count;
    int m_capacity;
    CHBOwned **m_data;
    CHBOwned *m_default;
};

class CHBOwnerList {
public:
    virtual ~CHBOwnerList();

private:
    CHBOwnedList m_objects;
};

#endif
