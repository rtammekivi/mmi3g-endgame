/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.sds;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.sds.NaviSDSHandler;
import de.audi.tghu.navi.app.sds.NaviSDSHandlerDummy;
import de.audi.tghu.navi.app.sds.NaviSDSHandlerImpl;

public class NaviSDSProxy {
    private static NaviSDSProxy instance = null;
    private LogChannel sds = Navigation.getSDSLogChannel();
    private NaviSDSHandler sdsHandler;

    public static NaviSDSProxy getInstance() {
        if (instance == null) {
            instance = new NaviSDSProxy();
        }
        return instance;
    }

    private NaviSDSProxy() {
        this.reinitSDS(null);
    }

    public void stop() {
        instance = null;
    }

    public NaviSDSHandler getSDSHandler() {
        if (this.sdsHandler instanceof NaviSDSHandlerDummy) {
            this.sds.log(10000000, "getSDSHandler: Returning dummy SDS handler!");
        } else {
            this.sds.log(10000000, "getSDSHandler: Returning functional SDS handler!");
        }
        return this.sdsHandler;
    }

    public void reinitSDS(SDSService sDSService) {
        this.sds.log(10000000, "reinitSDS: service=%1", (Object)sDSService);
        if (sDSService != null) {
            this.sds.log(10000000, "reinitSDS: SDS initialized, initializing functional handler!");
            this.sdsHandler = new NaviSDSHandlerImpl(sDSService);
        } else {
            this.sds.log(10000000, "reinitSDS: SDS not initialized yet, initializing dummy handler!");
            this.sdsHandler = new NaviSDSHandlerDummy();
        }
    }
}

