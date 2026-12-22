/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/bswap.h"
#include "net/net.h"
#include "net/checksum.h"
#include "hw/core/qdev.h"
#include "hw/sh4/mmi3g.h"

#define MOD_ASYNC_RX 2
#define MOD_ASYNC_TX 3

#define PM_HDR 16
#define PM_DATA_MAX 1008
#define PM_TYPE_DATA 0xa0
#define PM_TYPE_DATA_B 0xb0
#define PM_TYPE_CTRL 0x00
#define RX_UNICAST 0
#define RX_BROADCAST 4

#define OWN_NODE 0x0100
#define BROADCAST_NODE 0xffff
#define GROUP_NODE 0x03c8
#define PEER_NODE 0x0103
#define PEER_IP 0x0a000014

#define ETH_HDR 14
#define ETH_P_IP 0x0800
#define ETH_P_ARP 0x0806
#define LEARN_MAX 16

struct MMI3GInic {
    MMI3GMLB *mlb;
    NICState *nic;
    NICConf conf;
    struct {
        uint16_t node;
        uint8_t mac[6];
    } learned[LEARN_MAX];
    unsigned nlearned;
    uint64_t tx_frames, rx_frames;
};

static const uint8_t bcast_mac[6] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

static void node_mac(MMI3GInic *s, uint16_t node, uint8_t *mac)
{
    for (unsigned i = 0; i < s->nlearned; i++) {
        if (s->learned[i].node == node) {
            memcpy(mac, s->learned[i].mac, 6);
            return;
        }
    }
    memset(mac, 0, 4);
    stw_be_p(mac + 4, node);
}

static void learn(MMI3GInic *s, const uint8_t *mac)
{
    uint16_t node = lduw_be_p(mac + 4);
    unsigned i;

    for (i = 0; i < s->nlearned; i++) {
        if (s->learned[i].node == node) {
            break;
        }
    }
    if (i == s->nlearned) {
        if (s->nlearned == LEARN_MAX) {
            i = 0;
        } else {
            s->nlearned++;
        }
    }
    s->learned[i].node = node;
    memcpy(s->learned[i].mac, mac, 6);
}

static void async_rx(MMI3GInic *s, uint16_t src, uint8_t rxtype,
                     const uint8_t *ethertype, const uint8_t *p, unsigned len)
{
    uint8_t pm[PM_HDR + PM_DATA_MAX] = { 0 };

    if (len > PM_DATA_MAX) {
        return;
    }
    stw_be_p(pm, len + 14);
    pm[2] = 5;
    pm[3] = 12;
    pm[4] = rxtype;
    stw_be_p(pm + 5, src);
    stw_be_p(pm + 8, len + 6);
    pm[10] = ethertype[0];
    pm[11] = ethertype[1];
    pm[14] = PM_TYPE_DATA | (len >> 8);
    pm[15] = len;
    memcpy(pm + PM_HDR, p, len);
    s->rx_frames++;
    mmi3g_mlb_send(s->mlb, MOD_ASYNC_RX, pm, PM_HDR + len);
}

static void peer_reply(MMI3GInic *s, const uint8_t *ethertype,
                       const uint8_t *p, unsigned len)
{
    async_rx(s, PEER_NODE, RX_UNICAST, ethertype, p, len);
}

static void peer_arp(MMI3GInic *s, const uint8_t *p, unsigned len)
{
    uint8_t r[28];
    static const uint8_t type[2] = { 0x08, 0x06 };

    if (len < 28 || lduw_be_p(p + 6) != 1 || ldl_be_p(p + 24) != PEER_IP) {
        return;
    }
    memcpy(r, p, 6);
    stw_be_p(r + 6, 2);
    node_mac(s, PEER_NODE, r + 8);
    stl_be_p(r + 14, PEER_IP);
    memcpy(r + 18, p + 8, 10);
    peer_reply(s, type, r, sizeof(r));
}

static void peer_ip(MMI3GInic *s, const uint8_t *p, unsigned len)
{
    static const uint8_t type[2] = { 0x08, 0x00 };
    uint8_t r[PM_DATA_MAX];
    unsigned ihl, tot;

    if (len < 20 || (p[0] >> 4) != 4 || ldl_be_p(p + 16) != PEER_IP) {
        return;
    }
    ihl = (p[0] & 0xf) * 4;
    tot = MIN(lduw_be_p(p + 2), len);
    if (p[9] != 1 || tot < ihl + 8 || tot > sizeof(r) || p[ihl] != 8) {
        return;
    }
    memcpy(r, p, tot);
    memcpy(r + 12, p + 16, 4);
    memcpy(r + 16, p + 12, 4);
    r[8] = 64;
    stw_be_p(r + 10, 0);
    stw_be_p(r + 10, net_checksum_finish(net_checksum_add(ihl, r)));
    r[ihl] = 0;
    stw_be_p(r + ihl + 2, 0);
    stw_be_p(r + ihl + 2,
             net_checksum_finish(net_checksum_add(tot - ihl, r + ihl)));
    peer_reply(s, type, r, tot);
}

static void peer_input(MMI3GInic *s, uint16_t type, const uint8_t *p,
                       unsigned len)
{
    if (type == ETH_P_ARP) {
        peer_arp(s, p, len);
    } else if (type == ETH_P_IP) {
        peer_ip(s, p, len);
    }
}

static void async_tx(MMI3GInic *s, const uint8_t *pm, unsigned n)
{
    uint8_t frame[ETH_HDR + PM_DATA_MAX];
    unsigned len;
    uint16_t tgt, type;
    bool bcast;

    if (n < PM_HDR) {
        return;
    }
    len = MIN((pm[14] & 0xf) << 8 | pm[15], n - PM_HDR);
    tgt = lduw_be_p(pm + 5);
    type = lduw_be_p(pm + 10);
    bcast = tgt == BROADCAST_NODE || tgt == GROUP_NODE;
    qemu_log_mask(LOG_UNIMP, "inic: async tx to %04x type %04x len %u\n",
                  tgt, type, len);
    if ((pm[14] & 0xe0) != PM_TYPE_DATA || len > PM_DATA_MAX) {
        return;
    }
    s->tx_frames++;
    if (bcast) {
        async_rx(s, OWN_NODE, RX_BROADCAST, pm + 10, pm + PM_HDR, len);
    }
    if (s->nic && qemu_get_queue(s->nic)->peer) {
        if (bcast) {
            memcpy(frame, bcast_mac, 6);
        } else {
            node_mac(s, tgt, frame);
        }
        memset(frame + 6, 0, 4);
        stw_be_p(frame + 10, OWN_NODE);
        stw_be_p(frame + 12, type);
        memcpy(frame + ETH_HDR, pm + PM_HDR, len);
        qemu_send_packet(qemu_get_queue(s->nic), frame, ETH_HDR + len);
        return;
    }
    if (bcast || tgt == PEER_NODE) {
        peer_input(s, type, pm + PM_HDR, len);
    }
}

void mmi3g_inic_mlb_tx(MMI3GInic *s, unsigned mod, const uint8_t *p,
                       unsigned n)
{
    if (mod == MOD_ASYNC_TX) {
        async_tx(s, p, n);
    }
}

static bool inic_can_receive(NetClientState *nc)
{
    return true;
}

static bool ip_fragment(MMI3GInic *s, uint16_t src, const uint8_t *ip,
                        size_t len)
{
    static const uint8_t type[2] = { 0x08, 0x00 };
    uint8_t f[PM_DATA_MAX];
    unsigned ihl, tot, flags, off, step;

    if (len < 20 || (ip[0] >> 4) != 4) {
        return false;
    }
    ihl = (ip[0] & 0xf) * 4;
    tot = MIN(lduw_be_p(ip + 2), len);
    if (ihl < 20 || tot <= ihl) {
        return false;
    }
    flags = lduw_be_p(ip + 6);
    step = (PM_DATA_MAX - ihl) & ~7u;
    for (off = ihl; off < tot; off += step) {
        unsigned n = MIN(step, tot - off);
        bool more = off + n < tot || (flags & 0x2000);

        memcpy(f, ip, ihl);
        memcpy(f + ihl, ip + off, n);
        stw_be_p(f + 2, ihl + n);
        stw_be_p(f + 6, (more ? 0x2000 : 0) +
                 (flags & 0x1fff) + (off - ihl) / 8);
        stw_be_p(f + 10, 0);
        stw_be_p(f + 10, net_checksum_finish(net_checksum_add(ihl, f)));
        async_rx(s, src, RX_UNICAST, type, f, ihl + n);
    }
    qemu_log_mask(LOG_UNIMP, "inic: %u-byte IP packet in %u fragments\n", tot,
                  (tot - ihl + step - 1) / step);
    return true;
}

static ssize_t inic_receive(NetClientState *nc, const uint8_t *buf,
                            size_t size)
{
    MMI3GInic *s = qemu_get_nic_opaque(nc);
    uint8_t own[6] = { 0 };
    bool bcast;

    if (size < ETH_HDR) {
        return size;
    }
    stw_be_p(own + 4, OWN_NODE);
    bcast = buf[0] & 1;
    if (!bcast && memcmp(buf, own, 6)) {
        return size;
    }
    if (size - ETH_HDR > PM_DATA_MAX && !bcast &&
        lduw_be_p(buf + 12) == ETH_P_IP) {
        learn(s, buf + 6);
        if (ip_fragment(s, lduw_be_p(buf + 10), buf + ETH_HDR,
                        size - ETH_HDR)) {
            return size;
        }
    }
    if (size - ETH_HDR > PM_DATA_MAX) {
        qemu_log_mask(LOG_GUEST_ERROR, "inic: %zu-byte frame for the MOST "
                      "network (at most %u), dropped\n", size - ETH_HDR,
                      PM_DATA_MAX);
        return size;
    }
    learn(s, buf + 6);
    async_rx(s, lduw_be_p(buf + 10), bcast ? RX_BROADCAST : RX_UNICAST,
             buf + 12, buf + ETH_HDR, size - ETH_HDR);
    return size;
}

static NetClientInfo inic_net_info = {
    .type = NET_CLIENT_DRIVER_NIC,
    .size = sizeof(NICState),
    .can_receive = inic_can_receive,
    .receive = inic_receive,
};

void mmi3g_inic_reset(MMI3GInic *s)
{
    s->nlearned = 0;
}

MMI3GInic *mmi3g_inic_new(Object *owner, MMI3GMLB *mlb, NICConf *conf)
{
    MMI3GInic *s = g_new0(MMI3GInic, 1);

    s->mlb = mlb;
    if (conf && conf->peers.ncs[0]) {
        s->conf = *conf;
        s->nic = qemu_new_nic(&inic_net_info, &s->conf, "mmi3g-inic",
                              object_get_canonical_path_component(owner),
                              &DEVICE(owner)->mem_reentrancy_guard, s);
    }
    return s;
}
