#ifndef CSGBLUETOOTHDEVICECLASS_H
#define CSGBLUETOOTHDEVICECLASS_H

#pragma interface

class C_09638914_480 {
public:
    C_09638914_480();
    virtual ~C_09638914_480();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();

private:
    int m_4[4];
};

class CBSSClientBase {
public:
    CBSSClientBase();
    virtual ~CBSSClientBase();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual void b28();
    virtual void b29();
    virtual void b30();
    virtual void b31();
    virtual void b32();
};

class CHBString;
class CBSSClient;

class CBSSDescriptor {
public:
    CBSSDescriptor(void *owner, int a, int b);

private:
    int m_0[4];
};

class CSGBluetoothApiBase : public CBSSClientBase {
public:
    CSGBluetoothApiBase(CBSSClient *client, const CHBString &name, int flag);
    virtual ~CSGBluetoothApiBase();
    void add(const CHBString &name, const CBSSDescriptor &descriptor) __asm__("FUN_08f72de4");

private:
    int m_4[38];
};

class CSGBluetoothCallbacksBase {
public:
    CSGBluetoothCallbacksBase();
    virtual ~CSGBluetoothCallbacksBase();
};

class CSGBluetoothDevice : public C_09638914_480, public CSGBluetoothApiBase, public CSGBluetoothCallbacksBase {
public:
    CSGBluetoothDevice();
    virtual ~CSGBluetoothDevice();
};

#endif
