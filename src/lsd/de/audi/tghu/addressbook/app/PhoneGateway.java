/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.interapp.CallListEntry;
import de.audi.atip.interapp.PhoneService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.addressbook.app.AddressBookActivator;

public class PhoneGateway {
    private static PhoneGateway instanceRef;
    private PhoneService phone;
    public static LogChannel log;

    private PhoneGateway() {
        instanceRef = this;
        log = AddressBookActivator.getLog();
    }

    public static PhoneGateway getInstance() {
        if (instanceRef == null) {
            return new PhoneGateway();
        }
        return instanceRef;
    }

    public void setPhoneService(PhoneService phoneService) {
        log.log(10000000, 458832, (Object)phoneService);
        this.phone = phoneService;
    }

    public boolean phoneReady() {
        return SysApp.getInstance().getModelBank().phoneReady2PhoneChoice.getValue() == 1;
    }

    public void dialNumber(String string, String string2, boolean bl) {
        if (this.phone == null) {
            log.log(10000, 458833);
            return;
        }
        this.phone.dialNumber(string, string2, bl);
    }

    public CallListEntry[] getCallListEntries(int n) {
        if (this.phone == null) {
            log.log(10000, 458834);
            return new CallListEntry[0];
        }
        return this.phone.getCallListEntries(n);
    }
}

