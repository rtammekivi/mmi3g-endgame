#ifndef CGMAPPINGTABLE_H
#define CGMAPPINGTABLE_H

#pragma interface

class CGMappingKey {
public:
    CGMappingKey();
    void reset() __asm__("FUN_083cd0d8");
    void setRequest(int request) __asm__("FUN_083cd038");
    void setCommand(int command) __asm__("FUN_083cd04c");
    void setSlotState(int state) __asm__("FUN_083cd060");
    void setDriveEnabled(int enabled) __asm__("FUN_083cd074");
    void setPickupState(int state) __asm__("FUN_083cd088");
    void setMechanicalStatus(int status) __asm__("FUN_083cd09c");
    void setDiscStatus(int status) __asm__("FUN_083cd0b0");
    void setDoorStatus(int status) __asm__("FUN_083cd0c4");
    static unsigned char distance(const CGMappingKey &a, const CGMappingKey &b) __asm__("FUN_083cd0f8");

private:
    unsigned m_request;
    unsigned m_command;
    unsigned m_slotState;
    unsigned m_driveEnabled;
    unsigned m_pickupState;
    unsigned m_mechanicalStatus;
    unsigned m_discStatus;
    unsigned m_doorStatus;
};

struct CGMappingEntry : public CGMappingKey {
    CGMappingEntry();

    int m_state;
};

class CGMappingTable {
public:
    CGMappingTable();
    int lookup(const CGMappingKey &key) __asm__("FUN_083cd2c8");

private:
    void fill() __asm__("FUN_083cd510");

    char m_0;
};

const char *mappingStateName(int state) __asm__("FUN_083ccf40");

#endif
