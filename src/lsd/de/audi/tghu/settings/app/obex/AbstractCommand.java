/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.obex;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.Command;
import de.audi.tghu.settings.app.obex.ObexApplication;
import org.dsi.ifc.obexauthentication.DSIObexAuthenticationListener;

public abstract class AbstractCommand
extends Command
implements DSIObexAuthenticationListener {
    protected ObexApplication obexApp;
    private DSIObexAuthenticationListener defaultListener;

    public AbstractCommand(ObexApplication obexApplication, LogChannel logChannel) {
        super(logChannel);
        this.obexApp = obexApplication;
        this.defaultListener = (DSIObexAuthenticationListener)obexApplication.getCmdListManager().getDefaultHandler();
    }

    public abstract String toString();

    public void authenticationRequired(String string, boolean bl, String string2) {
        this.defaultListener.authenticationRequired(string, bl, string2);
    }

    public void indAuthentication(boolean bl) {
        this.defaultListener.indAuthentication(bl);
    }
}

