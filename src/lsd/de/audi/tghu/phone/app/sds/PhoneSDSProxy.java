/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sds;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.phone.app.sds.PhoneSDSHandler;
import de.audi.tghu.phone.app.sds.PhoneSDSHandlerDummy;
import de.audi.tghu.phone.app.sds.PhoneSDSHandlerImpl;

public class PhoneSDSProxy {
    private static PhoneSDSProxy instance = null;
    public static boolean sdsBuiltIn = SysConst.getSysConst(33) == 1;
    public static boolean delaySDS = true;
    private LogChannel sds;
    private HMIService hmi;
    private PhoneSDSHandler sdsHandler;

    public static PhoneSDSProxy getInstance(LogChannel logChannel, HMIService hMIService) {
        if (instance == null) {
            instance = new PhoneSDSProxy(logChannel, hMIService);
        }
        return instance;
    }

    public static PhoneSDSProxy getInstance() {
        return instance;
    }

    private PhoneSDSProxy(LogChannel logChannel, HMIService hMIService) {
        this.sds = logChannel;
        this.hmi = hMIService;
    }

    public void stop() {
        instance = null;
    }

    public PhoneSDSHandler getSDSHandler() {
        if (this.sdsHandler == null) {
            if (delaySDS) {
                this.sds.log(10000000, 198161);
                this.sdsHandler = new PhoneSDSHandlerDummy();
            } else if (sdsBuiltIn) {
                this.sds.log(10000000, 198162);
                this.sdsHandler = new PhoneSDSHandlerImpl(this.sds, this.hmi);
            } else {
                this.sds.log(10000000, 198163);
                this.sdsHandler = new PhoneSDSHandlerDummy();
            }
        } else if (delaySDS) {
            this.sds.log(10000000, 198164);
        } else if (sdsBuiltIn) {
            this.sds.log(10000000, 198165);
        } else {
            this.sds.log(10000000, 198166);
        }
        return this.sdsHandler;
    }

    public PhoneSDSHandler reinitSDS() {
        this.sds.log(10000000, 198167);
        this.sdsHandler = null;
        return this.getSDSHandler();
    }
}

