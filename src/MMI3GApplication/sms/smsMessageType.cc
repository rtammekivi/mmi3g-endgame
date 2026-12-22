/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

enum CSmsDirection {
    UnknownDirection,
    FromNetwork,
    ToNetwork,
};

enum CSmsMessageType {
    UnknownMessage,
    Deliver,
    DeliverReport,
    StatusReport,
    Command,
    Submit,
    SubmitReport,
};

CSmsDirection smsDirection(unsigned storage) __asm__("FUN_08f77d40");
CSmsMessageType smsMessageType(unsigned storage, unsigned char firstOctet) __asm__("FUN_08f77e18");

CSmsDirection smsDirection(unsigned storage)
{
    switch (storage) {
    case 0:
    case 1:
        return FromNetwork;
    case 2:
    case 3:
        return ToNetwork;
    }
    return UnknownDirection;
}

inline int bothSet(int a, int b)
{
    return a & b;
}

CSmsMessageType smsMessageType(unsigned storage, unsigned char firstOctet)
{
    CSmsDirection direction = smsDirection(storage);
    int type = firstOctet & 3;
    if (bothSet(type == 0, direction == FromNetwork))
        return Deliver;
    if (bothSet(type == 0, direction == ToNetwork))
        return DeliverReport;
    if (bothSet(type == 1, direction == ToNetwork))
        return Submit;
    if (bothSet(type == 1, direction == FromNetwork))
        return SubmitReport;
    if (bothSet(type == 2, direction == ToNetwork))
        return Command;
    if (bothSet(type == 2, direction == FromNetwork))
        return StatusReport;
    return UnknownMessage;
}
