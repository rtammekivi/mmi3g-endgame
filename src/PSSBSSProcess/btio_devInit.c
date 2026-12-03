/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

extern struct btio_dev btio_devDun __asm__("d_083d1b8c");
extern struct btio_dev btio_devLan0 __asm__("d_083d1d80");
extern struct btio_dev btio_devLan1 __asm__("d_083d1f74");
extern struct btio_dev btio_devFax __asm__("d_083d2168");
extern struct btio_dev btio_devSerial __asm__("d_083d235c");
extern struct btio_dev btio_devCDun __asm__("d_083d2550");
extern struct btio_dev btio_devCLan __asm__("d_083d2744");
extern struct btio_dev btio_devCFax __asm__("d_083d2938");
extern struct btio_dev btio_devCSerial __asm__("d_083d2b2c");
extern int btio_inited __asm__("d_083b7384");
extern struct btio_srv btio_srvDun __asm__("d_083d2f3c");
extern struct btio_srv btio_srvSerial __asm__("d_083d2f4c");
extern struct btio_srv btio_srvLan __asm__("d_083d2f5c");
extern struct btio_srv btio_srvFax __asm__("d_083d2f6c");
extern struct btio_sdpRec btio_recSerial __asm__("d_083d2f7c");
extern struct btio_sdpRec btio_recDun __asm__("d_083d2fa0");
extern struct btio_sdpRec btio_recLan0 __asm__("d_083d2fc4");
extern struct btio_sdpRec btio_recLan1 __asm__("d_083d2fe8");
extern struct btio_sdpRec btio_recFax __asm__("d_083d300c");
extern char btio_bufs[9][60] __asm__("d_083d2d20");
extern struct btio_ring btio_rx[9] __asm__("d_083c1830");
extern struct btio_ring btio_tx[9] __asm__("d_083c18e4");
extern char btio_rxBuf[9][0x14d8] __asm__("d_083c1998");
extern char btio_txBuf[9][0x7d1] __asm__("d_083cd530");

extern char btio_dunName[] __asm__("s_08390314");
extern char btio_lanName[] __asm__("s_083902e4");
extern char btio_sDialup[] __asm__("s_0839032c");
extern char btio_sLanAccess0[] __asm__("s_08390334");
extern char btio_sLanAccess1[] __asm__("s_08390340");
extern char btio_sFax[] __asm__("s_0839034c");
extern char btio_sSerial[] __asm__("s_08390354");
extern char btio_cDialup[] __asm__("s_0839035c");
extern char btio_cLanAccess[] __asm__("s_08390364");
extern char btio_cFax[] __asm__("s_08390370");
extern char btio_cSerial[] __asm__("s_08390378");
extern char btio_dunSdp[] __asm__("d_08390248");
extern char btio_lanSdp[] __asm__("d_08390234");
extern char btio_faxSdp[] __asm__("d_08390220");
extern char btio_serSdp[] __asm__("d_0839020c");
extern char btio_dunAttrs[] __asm__("d_083b7320");
extern char btio_lan0Attrs[] __asm__("d_083b72b0");
extern char btio_lan1Attrs[] __asm__("d_083b7240");
extern char btio_faxAttrs[] __asm__("d_083b71b8");
extern char btio_serAttrs[] __asm__("d_083b716c");

void btio_devReset(struct btio_dev *d, char *bufs, unsigned short n) __asm__("FUN_08226894");
void bt_bufInit(struct btio_ring *b, char *p, short size) __asm__("FUN_08212a9c");

void btio_devInit(void)
{
    int i;
    struct btio_dev *d;

    if (btio_inited == 0) {
        btio_inited = 1;

        btio_srvDun.used = 0;
        btio_srvDun.name = btio_dunName;
        btio_srvDun.nameLen = 21;
        btio_srvDun.refs = 0;
        btio_recDun.attrs = btio_dunAttrs;
        btio_recDun.nattr = 7;
        btio_recDun.f10 = 0x420000;
        d = &btio_devDun;
        d->name = btio_sDialup;
        d->flags = 1;
        d->u.srv = &btio_srvDun;
        btio_srvDun.rec = &btio_recDun;

        btio_srvLan.used = 0;
        btio_srvLan.name = btio_lanName;
        btio_srvLan.nameLen = 23;
        btio_srvLan.refs = 0;
        btio_recLan0.attrs = btio_lan0Attrs;
        btio_recLan0.nattr = 8;
        btio_recLan0.f10 = 0x420000;
        d = &btio_devLan0;
        d->name = btio_sLanAccess0;
        d->flags = 1;
        d->u.srv = &btio_srvLan;
        btio_recLan1.attrs = btio_lan1Attrs;
        btio_recLan1.nattr = 8;
        btio_recLan1.f10 = 0x420000;
        d = &btio_devLan1;
        d->name = btio_sLanAccess1;
        d->flags = 1;
        d->u.srv = &btio_srvLan;
        btio_srvLan.rec = &btio_recLan1;

        btio_recFax.attrs = btio_faxAttrs;
        btio_recFax.nattr = 10;
        btio_recFax.f10 = 0x420000;
        d = &btio_devFax;
        d->name = btio_sFax;
        d->flags = 1;
        d->u.srv = &btio_srvFax;
        btio_srvFax.rec = &btio_recFax;

        btio_recSerial.attrs = btio_serAttrs;
        btio_recSerial.nattr = 5;
        btio_recSerial.f10 = 0x420000;
        d = &btio_devSerial;
        d->name = btio_sSerial;
        d->flags = 1;
        d->u.srv = &btio_srvSerial;
        btio_srvSerial.rec = &btio_recSerial;

        i = 0;
        d = &btio_devCDun;
        d->name = btio_cDialup;
        d->flags = 2;
        d->sdp.fc = 6;
        d->sdp.req = btio_dunSdp;
        d->sdp.reqLen = 18;
        d = &btio_devCLan;
        d->name = btio_cLanAccess;
        d->flags = 2;
        d->sdp.fc = 6;
        d->sdp.req = btio_lanSdp;
        d->sdp.reqLen = 18;
        d = &btio_devCFax;
        d->name = btio_cFax;
        d->flags = 2;
        d->sdp.fc = 6;
        d->sdp.req = btio_faxSdp;
        d->sdp.reqLen = 18;
        d = &btio_devCSerial;
        d->name = btio_cSerial;
        d->flags = 2;
        d->sdp.fc = 6;
        d->sdp.req = btio_serSdp;
        d->sdp.reqLen = 18;

        for (; i < 9; i++) {
            d = &btio_devs[i];
            btio_devReset(d, btio_bufs[i], 1);
            d->f1e8 = 0;
            d->owner = 0;
            d->f1dc = 1;
            d->f1e0 = 1;
            d->rx = &btio_rx[i];
            d->f0 = (int)d;
            bt_bufInit(&btio_rx[i], btio_rxBuf[i], 0x14d8);
            d->tx = &btio_tx[i];
            bt_bufInit(&btio_tx[i], btio_txBuf[i], 0x7d1);
            if (btio_devs[i].f1dc == 0) {
                for (i = 0; i < 9; i++)
                    ;
                return;
            }
        }
    }
}
