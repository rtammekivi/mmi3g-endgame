/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.settings.app.AppSettings;

public class SettingsDiagGateway
implements SwDiagnosisGateway {
    AppSettings settings;
    private String[] keys = new String[]{"ModelBank"};

    public SettingsDiagGateway(AppSettings appSettings) {
        this.settings = appSettings;
    }

    public int getId() {
        return 11;
    }

    public String[] getKeys() {
        return this.keys;
    }

    public String getName() {
        return "AppSettings";
    }

    public Object getValue(String string) {
        if (string.equals("ModelBank")) {
            return this.settings.modelPool;
        }
        return null;
    }

    public String[] getCommands() {
        return null;
    }

    public int processCommand(String string, Object object) {
        return 0;
    }
}

