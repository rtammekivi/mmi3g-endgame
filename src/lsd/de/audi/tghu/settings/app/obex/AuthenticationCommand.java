/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.obex;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.obex.AbstractCommand;
import de.audi.tghu.settings.app.obex.ObexApplication;

public class AuthenticationCommand
extends AbstractCommand {
    private String service;
    private String userId;
    private String passkey;

    public AuthenticationCommand(ObexApplication obexApplication, LogChannel logChannel, String string, String string2, String string3) {
        super(obexApplication, logChannel);
        this.service = string;
        this.userId = string2;
        this.passkey = string3;
    }

    public void execute() {
        this.logger.log(10000000, 721947);
        this.obexApp.sendAuthenticationInfo(this.service, this.userId, this.passkey);
    }

    public String toString() {
        return this.getClass().getName();
    }

    static void createAuthenticationCommand(ObexApplication obexApplication, LogChannel logChannel, String string, String string2, String string3) {
        logChannel.log(10000000, 721948, (Object)string, (Object)string2, (Object)string3);
        AuthenticationCommand authenticationCommand = new AuthenticationCommand(obexApplication, logChannel, string, string2, string3);
        CommandList commandList = new CommandList(obexApplication.getCmdListManager());
        commandList.add(authenticationCommand);
        obexApplication.getCmdListManager().setActiveCommandList(commandList);
    }

    public void indAuthentication(boolean bl) {
        this.logger.log(10000000, 721949, bl);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (bl) {
            settingsModelBank.obexAuthenticationStateChoice.setValue(0);
            settingsModelBank.obexAuthenticationStateChoice.setStatus(1);
        } else {
            settingsModelBank.obexAuthenticationStateChoice.setValue(-1);
            settingsModelBank.obexAuthenticationStateChoice.setStatus(1);
        }
        this.commandList.commandFinished();
    }
}

