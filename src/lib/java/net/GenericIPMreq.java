/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import java.net.InetAddress;

final class GenericIPMreq {
    private InetAddress multiaddr;
    private InetAddress interfaceAddr;
    private boolean isIPV6Address;
    private int interfaceIdx;

    GenericIPMreq(InetAddress inetAddress) {
        this.multiaddr = inetAddress;
        this.interfaceAddr = null;
        this.interfaceIdx = 0;
        this.init();
    }

    private void init() {
        this.isIPV6Address = false;
    }
}

