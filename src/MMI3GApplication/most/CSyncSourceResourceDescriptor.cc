/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CSyncResourceDescriptorC2Ev=0x090434c8 _ZN29CSyncSourceResourceDescriptorC1Ev=0x09033888 _ZTV29CSyncSourceResourceDescriptor=0x0997d554 */

#pragma interface

unsigned long long makeSourceKey(unsigned char block, unsigned char instance, unsigned short address, unsigned char source) __asm__("FUN_0903396c");
unsigned long long makeDeviceKey(unsigned block, unsigned instance, unsigned address) __asm__("FUN_09033998");

class CSyncResourceDescriptor {
public:
    CSyncResourceDescriptor();
    virtual ~CSyncResourceDescriptor();

private:
    int m_4;
};

class CSyncSourceResourceDescriptor : public CSyncResourceDescriptor {
public:
    CSyncSourceResourceDescriptor();
    virtual ~CSyncSourceResourceDescriptor();
    unsigned short address() const __asm__("FUN_090339b8");
    unsigned char instance() const __asm__("FUN_09033a08");
    unsigned block() const __asm__("FUN_09033a1c");

private:
    unsigned long long m_key;
    int m_16;
};

unsigned long long makeSourceKey(unsigned char block, unsigned char instance, unsigned short address, unsigned char source)
{
    return ((unsigned long long)block << 40) | ((unsigned long long)instance << 32) | ((unsigned long long)address << 16) | source;
}

unsigned long long makeDeviceKey(unsigned block, unsigned instance, unsigned address)
{
    unsigned long long high = block;
    unsigned long long low = instance;
    return (high << 40) | (low << 32) | address;
}

CSyncSourceResourceDescriptor::CSyncSourceResourceDescriptor()
    : m_key(0), m_16(0)
{
}

unsigned short CSyncSourceResourceDescriptor::address() const
{
    return m_key >> 16;
}

unsigned char CSyncSourceResourceDescriptor::instance() const
{
    return m_key >> 32;
}

unsigned CSyncSourceResourceDescriptor::block() const
{
    return m_key >> 40;
}
