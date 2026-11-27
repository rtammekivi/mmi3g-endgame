/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.PhoneGateway;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.poi.PhoneUtil;

class PhoneInterface {
    private static PhoneInterface sInstance = null;
    private LogChannel mLogChannel = Framework.getLogChannel("App.Map.Main");

    public static synchronized PhoneInterface GetInstance() {
        if (sInstance == null) {
            sInstance = new PhoneInterface();
        }
        return sInstance;
    }

    private PhoneInterface() {
    }

    void call(int n) {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        String string = naviModelBank.navMapSelFollowupPOINameLabel.getText();
        String string2 = naviModelBank.navMapSelFollowupPOITelLabel.getText();
        if (string2 != null && string2.length() > 0 && PhoneGateway.getInstance().phoneReady()) {
            string2 = PhoneUtil.makePhonenumberDialable(string2);
            this.mLogChannel.log(1000000, 263343, (Object)string, (Object)string2);
            PhoneGateway.getInstance().dialNumber(string, string2, false);
            GUIInterface.GetInstance().fireModelEvent(n);
        } else {
            this.mLogChannel.log(1000000, 263344, PhoneGateway.getInstance().phoneReady(), (Object)string2);
        }
    }
}

