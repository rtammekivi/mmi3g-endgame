/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CSyncMostAllocator;
struct SInterfaceId;

extern const SInterfaceId mostAllocatorId __asm__("d_09d7d93c");

class CSyncDeviceState {
public:
    virtual ~CSyncDeviceState();

private:
    int m_4[3];
};

class CInterfaceProvider {
public:
    virtual ~CInterfaceProvider();
    virtual CSyncMostAllocator *queryInterface(const SInterfaceId &id);
};

class CSyncMostDevice : public CSyncDeviceState, public CInterfaceProvider {
public:
    CSyncMostAllocator *mostAllocator() __asm__("FUN_09033d70");
};

CSyncMostAllocator *CSyncMostDevice::mostAllocator()
{
    CSyncMostAllocator *allocator = 0;
    if (this)
        allocator = queryInterface(mostAllocatorId);
    return allocator;
}
