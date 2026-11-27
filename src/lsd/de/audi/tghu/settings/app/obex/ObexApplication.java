/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.obex;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandListManager;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.obex.ObexHMIApplication;
import org.dsi.ifc.obexauthentication.DSIObexAuthentication;

public class ObexApplication {
    private CommandListManager cmdListMgr;
    private LogChannel logCh;
    private ObexHMIApplication hmiApp;
    private DSIObexAuthentication dsiObex;
    private String service;
    private boolean userIdRequired = false;
    private String deviceName;
    private String userName;
    private String password;

    public ObexApplication(LogChannel logChannel, ObexHMIApplication obexHMIApplication) {
        this.logCh = logChannel;
        this.hmiApp = obexHMIApplication;
        this.logCh.log(10000000, 721931);
    }

    public void setCmdListManager(CommandListManager commandListManager) {
        this.logCh.log(10000000, 721932);
        this.cmdListMgr = commandListManager;
    }

    public CommandListManager getCmdListManager() {
        this.logCh.log(10000000, 721933);
        return this.cmdListMgr;
    }

    public void setObexAuthentication(DSIObexAuthentication dSIObexAuthentication) {
        this.logCh.log(10000000, 721934);
        this.dsiObex = dSIObexAuthentication;
    }

    public void setService(String string) {
        this.logCh.log(10000000, 721935, (Object)string);
        this.service = string;
    }

    public void setUserIdRequired(boolean bl) {
        this.logCh.log(10000000, 721936, bl);
        this.userIdRequired = bl;
    }

    public void setDeviceName(String string) {
        this.logCh.log(10000000, 721937, (Object)string);
        this.deviceName = string;
    }

    public String getDeviceName() {
        this.logCh.log(10000000, 721938);
        return this.deviceName;
    }

    public String getService() {
        this.logCh.log(10000000, 721939);
        return this.service;
    }

    public boolean isUserIdRequired() {
        this.logCh.log(10000000, 721940);
        return this.userIdRequired;
    }

    public String getPassword() {
        return this.password;
    }

    public void setPassword(String string) {
        this.password = string;
    }

    public String getUserName() {
        return this.userName;
    }

    public void setUserName(String string) {
        this.userName = string;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.obexUserNameLabel.setText(string);
    }

    public void sendAuthenticationInfo(String string, String string2, String string3) {
        this.logCh.log(1000000, 721941, (Object)string, (Object)string2, (Object)string3);
        if (this.dsiObex == null) {
            this.logCh.log(10000, 721942);
            return;
        }
        try {
            this.dsiObex.setAuthenticationInfo(string, string2, string3);
        }
        catch (Exception exception) {
            this.logCh.log(10000, exception);
        }
    }
}

