/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.interapp.CallListEntry;
import de.audi.atip.interapp.PhoneService;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.navi.app.Navigation;

public class PhoneGateway {
    private static PhoneGateway phoneGateway;
    private PhoneService phone = null;

    private PhoneGateway() {
    }

    public static PhoneGateway getInstance() {
        if (phoneGateway == null) {
            phoneGateway = new PhoneGateway();
        }
        return phoneGateway;
    }

    public void setPhoneService(PhoneService phoneService) {
        Navigation.getLogChannel().log(10000000, 262232, (Object)phoneService);
        this.phone = phoneService;
    }

    public boolean phoneReady() {
        return SysApp.getInstance().getModelBank().phoneReady2PhoneChoice.getValue() == 1;
    }

    public void dialNumber(String string, String string2, boolean bl) {
        if (this.phone == null) {
            Navigation.getLogChannel().log(10000, 262233);
            return;
        }
        this.phone.dialNumber(string, string2, bl);
    }

    public CallListEntry[] getCallListEntries(int n) {
        if (this.phone == null) {
            Navigation.getLogChannel().log(10000, 262234);
            return new CallListEntry[0];
        }
        return this.phone.getCallListEntries(n);
    }
}

