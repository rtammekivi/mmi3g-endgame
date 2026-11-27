/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.sds;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.addressbook.app.AddressBookActivator;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSHandler;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSHandlerDummy;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSHandlerImpl;

public class AddressBookSDSProxy {
    private static AddressBookSDSProxy instance = null;
    public static boolean sdsBuiltIn = SysConst.getSysConst(33) == 1;
    public static boolean delaySDS = true;
    private LogChannel sds = AddressBookActivator.getSDSLog();
    private HMIService hmi;
    private AddressBookApplication adb = AddressBookApplication.getInstance();
    private AddressBookSDSHandler sdsHandler;

    public static AddressBookSDSProxy getInstance() {
        if (instance == null) {
            instance = new AddressBookSDSProxy();
        }
        return instance;
    }

    private AddressBookSDSProxy() {
        this.hmi = Framework.getHMIService();
    }

    public void stop() {
        instance = null;
    }

    public AddressBookSDSHandler getSDSHandler() {
        if (this.sdsHandler == null) {
            if (delaySDS) {
                this.sds.log(10000000, 459042);
                this.sdsHandler = new AddressBookSDSHandlerDummy();
            } else if (sdsBuiltIn) {
                this.sds.log(10000000, 459043);
                this.sdsHandler = new AddressBookSDSHandlerImpl(this.sds, this.adb, this.hmi);
            } else {
                this.sds.log(10000000, 459044);
                this.sdsHandler = new AddressBookSDSHandlerDummy();
            }
        }
        return this.sdsHandler;
    }

    public AddressBookSDSHandler reinitSDS() {
        this.sds.log(10000000, 459045);
        this.sdsHandler = null;
        return this.getSDSHandler();
    }

    public void setLogChannel(LogChannel logChannel) {
        this.sds = logChannel;
        this.getSDSHandler().setLogChannel(logChannel);
    }
}

