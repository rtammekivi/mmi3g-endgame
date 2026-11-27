/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.obex;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.obex.ObexApplication;
import de.audi.tghu.settings.app.obex.ObexHMIApplication;
import org.dsi.ifc.obexauthentication.DSIObexAuthenticationListener;

public class ObexDefaultListener
implements DSIObexAuthenticationListener {
    LogChannel logCh;
    ObexApplication obexApp;
    ObexHMIApplication obexHMIApp;

    public ObexDefaultListener(LogChannel logChannel, ObexApplication obexApplication, ObexHMIApplication obexHMIApplication) {
        this.logCh = logChannel;
        this.obexApp = obexApplication;
        this.obexHMIApp = obexHMIApplication;
        this.logCh.log(10000000, 721943);
    }

    public void authenticationRequired(String string, boolean bl, String string2) {
        this.logCh.log(10000000, 721944, bl, (Object)string, (Object)string2);
        this.obexHMIApp.showPopup(110002);
        this.obexApp.setService(string);
        this.obexApp.setUserIdRequired(bl);
        this.obexApp.setDeviceName(string2);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.obexDeviceNameLabel.setText(string2);
        settingsModelBank.obexUserNameLabel.setText("");
    }

    public void indAuthentication(boolean bl) {
        this.logCh.log(10000000, 721945, bl);
    }

    public void asyncException(int n, String string, int n2) {
        this.logCh.log(10000000, 721946, (Object)string, (long)n);
    }
}

