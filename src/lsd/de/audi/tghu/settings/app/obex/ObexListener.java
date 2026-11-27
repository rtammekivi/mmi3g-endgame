/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.obex;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandListManager;
import org.dsi.ifc.obexauthentication.DSIObexAuthenticationListener;

public class ObexListener
implements DSIObexAuthenticationListener {
    private LogChannel logCh;
    private CommandListManager cmdListMgr;

    public ObexListener(CommandListManager commandListManager, LogChannel logChannel) {
        this.cmdListMgr = commandListManager;
        this.logCh = logChannel;
        this.logCh.log(10000000, 721904);
    }

    public void authenticationRequired(String string, boolean bl, String string2) {
        this.logCh.log(10000000, 721905);
        ((DSIObexAuthenticationListener)this.cmdListMgr.getCurrentDSIListener()).authenticationRequired(string, bl, string2);
    }

    public void indAuthentication(boolean bl) {
        this.logCh.log(10000000, 721906);
        ((DSIObexAuthenticationListener)this.cmdListMgr.getCurrentDSIListener()).indAuthentication(bl);
    }

    public void asyncException(int n, String string, int n2) {
        this.logCh.log(10000000, 721907);
        ((DSIObexAuthenticationListener)this.cmdListMgr.getCurrentDSIListener()).asyncException(n, string, n2);
    }
}

