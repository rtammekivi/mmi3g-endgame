#ifndef CGGRLINESTYLEJOB_H
#define CGGRLINESTYLEJOB_H

#pragma interface

#include "CGDrawStyle.h"

class CGGRJob {
public:
    CGGRJob(unsigned type);
    virtual ~CGGRJob();
    virtual void execute() = 0;
    virtual void finish();

private:
    int m_isExecuted;
    int m_references[3];
    unsigned m_type;
};

class CGGRChangeLineStyleJob : public CGGRJob {
public:
    CGGRChangeLineStyleJob(int renderer, int line, const CGDrawStyle &style);
    virtual ~CGGRChangeLineStyleJob();
    virtual void execute();

private:
    int m_line;
    CGDrawStyle m_style;
    int m_renderer;
};

#endif
