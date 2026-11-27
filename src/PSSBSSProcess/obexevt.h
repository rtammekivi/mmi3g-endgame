struct obex_evt {
    char pad0[0x1c];
    unsigned char cliState;
    char pad1d[3];
    struct obex *cli;
    char pad24[8];
    int f2c;
    int f30;
    unsigned char srvState;
    char pad35[3];
    struct obex *srv;
};

extern struct obex_evt obex_evt __asm__("d_083d5410");
extern unsigned char obex_cliState __asm__("d_083d542c");
extern unsigned char obex_btState __asm__("d_083d5444");
