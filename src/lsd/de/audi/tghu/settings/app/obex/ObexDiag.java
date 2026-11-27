/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.obex;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.settings.app.obex.ObexApplication;
import de.audi.tghu.settings.app.obex.ObexHMIApplication;
import de.audi.tghu.settings.app.obex.ObexListener;

public class ObexDiag
implements SwDiagnosisGateway {
    private ObexApplication obexApp;
    private ObexHMIApplication hmiApp;
    private ObexListener obexListener;
    private static final String AUTHENTICATION_REQUIRED = "authentication_required";
    private static final String IND_AUTHENTICATION = "ind_authentication";
    private String[] keys = new String[0];
    private String[] commandsStrings = new String[]{"authentication_required", "ind_authentication"};

    public ObexDiag(ObexApplication obexApplication, ObexListener obexListener, ObexHMIApplication obexHMIApplication) {
        this.obexApp = obexApplication;
        this.hmiApp = obexHMIApplication;
        this.obexListener = obexListener;
    }

    public String[] getCommands() {
        return this.commandsStrings;
    }

    public int getId() {
        return this.hmiApp.getId();
    }

    public String[] getKeys() {
        return this.keys;
    }

    public String getName() {
        return "Obex";
    }

    public Object getValue(String string) {
        return null;
    }

    public int processCommand(String string, Object object) {
        try {
            if (string.equals((Object)AUTHENTICATION_REQUIRED)) {
                this.obexListener.authenticationRequired((String)"profile", (boolean)Boolean.valueOf((String)((String)object)).booleanValue(), (String)"Device name");
            } else if (string.equals((Object)IND_AUTHENTICATION)) {
                this.obexListener.indAuthentication(Boolean.valueOf((String)object).booleanValue());
            } else {
                return -10;
            }
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
        return 0;
    }
}

