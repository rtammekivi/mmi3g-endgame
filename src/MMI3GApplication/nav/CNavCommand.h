#ifndef CNAVCOMMAND_H
#define CNAVCOMMAND_H

#pragma interface

class CNavCommand {
public:
    CNavCommand();
    virtual ~CNavCommand();
    virtual void execute();
    virtual void reset();
    virtual void setId(int id);
    int id() const __asm__("FUN_08dad354");
    int timeout() const __asm__("FUN_08dad364");

    int m_isPending;
    int m_reserved;
    int m_id;
};

#endif
