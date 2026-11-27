/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccessIOCfg {
    int port;
    int baud;
    int dataBits;
    int parity;
    int stopBits;
    int flow;
};

int StarRec_PAL_SerialPortOpen(void *io, int port, int baud, int dataBits, int parity, int stopBits, int flow) __asm__("FUN_08047d60");

int openNetAccessIO(void *io, int type, struct NetAccessIOCfg *cfg) __asm__("FUN_08154554");

int openNetAccessIO(void *io, int type, struct NetAccessIOCfg *cfg)
{
    int ret = 0;

    if (io == 0)
        ret = 1;
    else if (type != 0)
        ret = 1;
    else if (cfg == 0)
        ret = 1;
    else if (StarRec_PAL_SerialPortOpen(io, cfg->port - 1, cfg->baud, cfg->dataBits, cfg->parity, cfg->stopBits, cfg->flow) != 0)
        ret = 1;
    return ret;
}
