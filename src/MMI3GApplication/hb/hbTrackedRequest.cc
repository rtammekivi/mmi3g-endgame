/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBString.h"

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxyTrack(CHBProxy *self, unsigned flags, int id, int token) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void put(short &dst, const short &value) { dst = value; }

static inline void put(bool &dst, const bool &value) { dst = value; }

struct Arg080b1208 {
    Arg080b1208 &operator=(const Arg080b1208 &o) __asm__("FUN_080b1208");
    int m_0;
};

struct Arg085655c4 {
    Arg085655c4 &operator=(const Arg085655c4 &o) __asm__("FUN_085655c4");
    int m_0;
};

struct Arg0856acd0 {
    Arg0856acd0 &operator=(const Arg0856acd0 &o) __asm__("FUN_0856acd0");
    int m_0;
};

struct Arg08086194 {
    Arg08086194 &operator=(const Arg08086194 &o) __asm__("FUN_08086194");
    int m_0;
};

struct Arg08444368 {
    Arg08444368 &operator=(const Arg08444368 &o) __asm__("FUN_08444368");
    int m_0;
};

struct DirectoryBody {
    char m_0[24];
    Arg085655c4 m_24;
    char m_28[100];
    CHBString m_128;
    int m_132;
    char m_136[4];
    Arg0856acd0 m_140;
    char m_144[136];
    int m_280;
    char m_284[124];
    CHBString m_408;
    int m_412;
    char m_416[4];
    CHBString m_420;
    int m_424;
    int m_428;
    int m_432;
    int m_436;
    int m_440;
    int m_444;
    int m_448;
    char m_452[216];
    int m_668;
    int m_672;
    char m_676[104];
    int m_780;
    Arg080b1208 m_784;
    char m_788[12];
    CHBString m_800;
    CHBString m_804;
    int m_808;
    char m_812[4];
    int m_816;
    char m_820[8];
    int m_828;
    char m_832[4];
    int m_836;
    CHBString m_840;
    short m_844;
    char m_846[2];
    CHBString m_848;
    int m_852;
    int m_856;
    CHBString m_860;
    bool m_864;
};

struct DirectoryMsg {
    char m_0[52];
    int m_52;
    DirectoryBody m_56;
};

DirectoryMsg *newDirectoryMsg(CHBProxy *self, int kind) __asm__("FUN_08711134");

int requestText17(CHBProxy *self, int token, const CHBString &a, const int b) __asm__("FUN_08711654");

int requestText17(CHBProxy *self, int token, const CHBString &a, const int b)
{
    proxyTrack(self, 0x80000001, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 17);
    DirectoryBody *body = &msg->m_56;
    body->m_408 = a;
    body->m_412 = b;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestText14(CHBProxy *self, int token, const CHBString &a, const int b) __asm__("FUN_0871176c");

int requestText14(CHBProxy *self, int token, const CHBString &a, const int b)
{
    proxyTrack(self, 0x80000001, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 14);
    DirectoryBody *body = &msg->m_56;
    body->m_420 = a;
    body->m_424 = b;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestRange(CHBProxy *self, int token, const int &a, const int &b, const int c, const int d, const int e) __asm__("FUN_08711830");

int requestRange(CHBProxy *self, int token, const int &a, const int &b, const int c, const int d, const int e)
{
    proxyTrack(self, 0x80000001, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 23);
    DirectoryBody *body = &msg->m_56;
    body->m_428 = a;
    body->m_432 = b;
    body->m_436 = c;
    body->m_440 = d;
    body->m_444 = e;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestWindow(CHBProxy *self, int token, const int &a, const int b, const int c, const int d) __asm__("FUN_087118ac");

int requestWindow(CHBProxy *self, int token, const int &a, const int b, const int c, const int d)
{
    proxyTrack(self, 0x80000001, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 8);
    DirectoryBody *body = &msg->m_56;
    body->m_448 = a;
    body->m_436 = b;
    body->m_440 = c;
    body->m_444 = d;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestEntry(CHBProxy *self, int token, const int &a, const int b, const int c) __asm__("FUN_08711a10");

int requestEntry(CHBProxy *self, int token, const int &a, const int b, const int c)
{
    proxyTrack(self, 0x80000001, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 35);
    DirectoryBody *body = &msg->m_56;
    body->m_448 = a;
    body->m_668 = b;
    body->m_672 = c;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestPair(CHBProxy *self, int token, const int &a, const int &b) __asm__("FUN_08711bb0");

int requestPair(CHBProxy *self, int token, const int &a, const int &b)
{
    proxyTrack(self, 0x8000000a, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 40);
    DirectoryBody *body = &msg->m_56;
    body->m_816 = a;
    body->m_828 = b;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestNamed(CHBProxy *self, int token, const int &a, const CHBString &b, const short c, const CHBString &d, const int &e) __asm__("FUN_08711d04");

int requestNamed(CHBProxy *self, int token, const int &a, const CHBString &b, const short c, const CHBString &d, const int &e)
{
    proxyTrack(self, 0x8000000f, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 51);
    DirectoryBody *body = &msg->m_56;
    body->m_836 = a;
    body->m_840 = b;
    put(body->m_844, c);
    body->m_848 = d;
    body->m_852 = e;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestFlagged(CHBProxy *self, int token, const int &a, const CHBString &b, const bool c) __asm__("FUN_08711da4");

int requestFlagged(CHBProxy *self, int token, const int &a, const CHBString &b, const bool c)
{
    proxyTrack(self, 0x80000010, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 52);
    DirectoryBody *body = &msg->m_56;
    body->m_856 = a;
    body->m_860 = b;
    put(body->m_864, c);
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestListed(CHBProxy *self, int token, const int &a, const Arg080b1208 &b, const CHBString &c, const CHBString &d, const int &e) __asm__("FUN_08712834");

int requestListed(CHBProxy *self, int token, const int &a, const Arg080b1208 &b, const CHBString &c, const CHBString &d, const int &e)
{
    proxyTrack(self, 0x80000009, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 38);
    DirectoryBody *body = &msg->m_56;
    body->m_780 = a;
    body->m_784 = b;
    body->m_800 = c;
    body->m_804 = d;
    body->m_808 = e;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestIndexedKeys(CHBProxy *self, int token, const int a, const Arg085655c4 &b, const CHBString &c) __asm__("FUN_087132dc");

int requestIndexedKeys(CHBProxy *self, int token, const int a, const Arg085655c4 &b, const CHBString &c)
{
    proxyTrack(self, 0x80000003, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 31);
    DirectoryBody *body = &msg->m_56;
    body->m_132 = a;
    body->m_24 = b;
    body->m_128 = c;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestKeys(CHBProxy *self, int token, const Arg085655c4 &a, const CHBString &b) __asm__("FUN_08713368");

int requestKeys(CHBProxy *self, int token, const Arg085655c4 &a, const CHBString &b)
{
    proxyTrack(self, 0x80000003, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 27);
    DirectoryBody *body = &msg->m_56;
    body->m_24 = a;
    body->m_128 = b;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestIndexedItems(CHBProxy *self, int token, const int a, const Arg0856acd0 &b, const CHBString &c) __asm__("FUN_0871354c");

int requestIndexedItems(CHBProxy *self, int token, const int a, const Arg0856acd0 &b, const CHBString &c)
{
    proxyTrack(self, 0x80000003, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 25);
    DirectoryBody *body = &msg->m_56;
    body->m_280 = a;
    body->m_140 = b;
    body->m_128 = c;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestItems(CHBProxy *self, int token, const Arg0856acd0 &a, const CHBString &b) __asm__("FUN_087135dc");

int requestItems(CHBProxy *self, int token, const Arg0856acd0 &a, const CHBString &b)
{
    proxyTrack(self, 0x80000003, ++self->m_16, token);
    DirectoryMsg *msg = newDirectoryMsg(self, 26);
    DirectoryBody *body = &msg->m_56;
    body->m_140 = a;
    body->m_128 = b;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

struct StationBody {
    char m_0[8];
    short m_8;
};

struct StationMsg {
    char m_0[52];
    int m_52;
    StationBody m_56;
};

StationMsg *newStationMsg(CHBProxy *self, int kind) __asm__("FUN_08720cfc");

int requestStation(CHBProxy *self, int token, const short a) __asm__("FUN_08721118");

int requestStation(CHBProxy *self, int token, const short a)
{
    proxyTrack(self, 0x80000009, ++self->m_16, token);
    StationMsg *msg = newStationMsg(self, 13);
    StationBody *body = &msg->m_56;
    put(body->m_8, a);
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

struct ChannelBody {
    char m_0[6];
    short m_6;
};

struct ChannelMsg {
    char m_0[52];
    int m_52;
    ChannelBody m_56;
};

ChannelMsg *newChannelMsg(CHBProxy *self, int kind) __asm__("FUN_08723c44");

int requestChannel(CHBProxy *self, int token, const short a) __asm__("FUN_08723e08");

int requestChannel(CHBProxy *self, int token, const short a)
{
    proxyTrack(self, 0x80000004, ++self->m_16, token);
    ChannelMsg *msg = newChannelMsg(self, 5);
    ChannelBody *body = &msg->m_56;
    put(body->m_6, a);
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

struct AccountBody {
    char m_0[44];
    CHBString m_44;
    CHBString m_48;
    Arg08444368 m_52;
    char m_56[12];
    CHBString m_68;
    Arg08086194 m_72;
    char m_76[12];
    int m_88;
    int m_92;
};

struct AccountMsg {
    char m_0[52];
    int m_52;
    AccountBody m_56;
};

AccountMsg *newAccountMsg(CHBProxy *self, int kind) __asm__("FUN_0872bb9c");

int requestAccount(CHBProxy *self, int token, const CHBString &a, const Arg08086194 &b, const int c, const int d) __asm__("FUN_0872c758");

int requestAccount(CHBProxy *self, int token, const CHBString &a, const Arg08086194 &b, const int c, const int d)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, token);
    AccountMsg *msg = newAccountMsg(self, 23);
    AccountBody *body = &msg->m_56;
    body->m_68 = a;
    body->m_72 = b;
    body->m_88 = c;
    body->m_92 = d;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestAccountData13(CHBProxy *self, int token, const CHBString &a, const CHBString &b, const Arg08444368 &c) __asm__("FUN_0872c7e4");

int requestAccountData13(CHBProxy *self, int token, const CHBString &a, const CHBString &b, const Arg08444368 &c)
{
    proxyTrack(self, 0x8000000d, ++self->m_16, token);
    AccountMsg *msg = newAccountMsg(self, 26);
    AccountBody *body = &msg->m_56;
    body->m_44 = a;
    body->m_48 = b;
    body->m_52 = c;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestAccountData10(CHBProxy *self, int token, const CHBString &a, const CHBString &b, const Arg08444368 &c) __asm__("FUN_0872c868");

int requestAccountData10(CHBProxy *self, int token, const CHBString &a, const CHBString &b, const Arg08444368 &c)
{
    proxyTrack(self, 0x8000000a, ++self->m_16, token);
    AccountMsg *msg = newAccountMsg(self, 21);
    AccountBody *body = &msg->m_56;
    body->m_44 = a;
    body->m_48 = b;
    body->m_52 = c;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

struct FolderBody {
    char m_0[40];
    int m_40;
    CHBString m_44;
    CHBString m_48;
};

struct FolderMsg {
    char m_0[52];
    int m_52;
    FolderBody m_56;
};

FolderMsg *newFolderMsg(CHBProxy *self, int kind) __asm__("FUN_087319a4");

int requestFolder9(CHBProxy *self, int token, const int &a, const CHBString &b, const CHBString &c) __asm__("FUN_08731e04");

int requestFolder9(CHBProxy *self, int token, const int &a, const CHBString &b, const CHBString &c)
{
    proxyTrack(self, 0x80000009, ++self->m_16, token);
    FolderMsg *msg = newFolderMsg(self, 12);
    FolderBody *body = &msg->m_56;
    body->m_40 = a;
    body->m_44 = b;
    body->m_48 = c;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

int requestFolder12(CHBProxy *self, int token, const int &a, const CHBString &b, const CHBString &c) __asm__("FUN_08731e80");

int requestFolder12(CHBProxy *self, int token, const int &a, const CHBString &b, const CHBString &c)
{
    proxyTrack(self, 0x8000000c, ++self->m_16, token);
    FolderMsg *msg = newFolderMsg(self, 15);
    FolderBody *body = &msg->m_56;
    body->m_40 = a;
    body->m_44 = b;
    body->m_48 = c;
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}

struct TransferBody {
    char m_0[4];
    bool m_4;
    char m_5[3];
    int m_8;
    int m_12;
    CHBString m_16;
    bool m_20;
};

struct TransferMsg {
    char m_0[52];
    int m_52;
    TransferBody m_56;
};

TransferMsg *newTransferMsg(CHBProxy *self, int kind) __asm__("FUN_08737c34");

int requestTransfer(CHBProxy *self, int token, const bool a, const int &b, const int &c, const CHBString &d, const bool e) __asm__("FUN_08737cd8");

int requestTransfer(CHBProxy *self, int token, const bool a, const int &b, const int &c, const CHBString &d, const bool e)
{
    proxyTrack(self, 0x80000000, ++self->m_16, token);
    TransferMsg *msg = newTransferMsg(self, 0);
    TransferBody *body = &msg->m_56;
    put(body->m_4, a);
    body->m_8 = b;
    body->m_12 = c;
    body->m_16 = d;
    put(body->m_20, e);
    msg->m_52 = self->m_16;
    proxySend(self, (char *)msg);
    return self->m_16;
}
