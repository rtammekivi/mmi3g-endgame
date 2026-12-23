#ifndef CLWTPOITILETARGET_H
#define CLWTPOITILETARGET_H

#pragma interface

class CISLitDatabaseIterator;

class CLwtPoiTileTarget {
public:
    virtual int addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator) = 0;
    virtual int isActive() = 0;
};

#endif
