/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.startup;

import de.audi.atip.base.StartupManager;
import de.audi.atip.diag.sw.SwDiagnosisGateway;

public class StartUpDiag
implements SwDiagnosisGateway {
    String[] keys = new String[]{"LastmodeApp", "LastmodeAudio", "LastmodeSkin", "LastmodeSkinName", "PhasedStartupHdlr"};
    StartupManager startUpMgr;

    public StartUpDiag(StartupManager startupManager) {
        this.startUpMgr = startupManager;
    }

    public int getId() {
        return 101;
    }

    public String[] getKeys() {
        return this.keys;
    }

    public String getName() {
        return "FwStartUpMgr";
    }

    public Object getValue(String string) {
        if ("LastmodeApp".equals(string)) {
            return new Integer(this.startUpMgr.getLastmode());
        }
        if ("LastmodeAudio".equals(string)) {
            return new Integer(this.startUpMgr.getLastmodeAudio());
        }
        if ("LastmodeSkin".equals(string)) {
            return new Integer(this.startUpMgr.getLastmodeSkin());
        }
        if ("LastmodeSkinName".equals(string)) {
            return this.startUpMgr.getLastmodeSkinName();
        }
        if ("PhasedStartupHdlr".equals(string)) {
            return new Integer(this.startUpMgr.listPhasedStartupHdlrs());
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

