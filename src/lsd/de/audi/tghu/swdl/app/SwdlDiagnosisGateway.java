/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.swdl.app.SwdlApp;

public class SwdlDiagnosisGateway
implements SwDiagnosisGateway {
    private String[] keys = new String[]{"DSIAudiomanagement_found", "DSISwDownload_found", "isAudible", "hasAudioConnection", "ModelBank", "DSISelection_found", "DSIDeviceInfo_found", "DSIProgress_found", "DSILogging_found"};
    private String[] commands = new String[]{"VersionUploadOk"};
    private SwdlApp engApp;

    SwdlDiagnosisGateway(SwdlApp swdlApp) {
        this.engApp = swdlApp;
    }

    public int getId() {
        return this.engApp.getId();
    }

    public String[] getKeys() {
        return this.keys;
    }

    public String getName() {
        return "AppSWDL";
    }

    public Object getValue(String string) {
        if (string.equals("DSIAudiomanagement_found")) {
            return this.engApp.audioHandler.audioDSI == null ? Boolean.FALSE : Boolean.TRUE;
        }
        if (string.equals("DSISwDownload_found")) {
            return Boolean.FALSE;
        }
        if (string.equals("isAudible")) {
            return this.engApp.audioHandler.isAudible ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals("hasAudioConnection")) {
            return this.engApp.audioHandler.hasAudioConnection ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals("ModelBank")) {
            return SwdlApp.modelPool;
        }
        if (string.equals("DSISelection_found")) {
            return new Boolean(this.engApp.getSelectionDSIHandler().dsi != null);
        }
        if (string.equals("DSIDeviceInfo_found")) {
            return new Boolean(this.engApp.getDeviceInfoDSIHandler().dsi != null);
        }
        if (string.equals("DSIProgress_found")) {
            return new Boolean(this.engApp.getProgressDSIHandler().dsi != null);
        }
        if (string.equals("DSILogging_found")) {
            return new Boolean(this.engApp.getLoggingDSIHandler().dsi != null);
        }
        return null;
    }

    public String[] getCommands() {
        return this.commands;
    }

    public int processCommand(String string, Object object) {
        if (string.equals("restartHU")) {
            return 0;
        }
        if (string.equals("VersionUploadOk")) {
            this.engApp.getSelectionDSIHandler().startVersionUpload(true);
        }
        return -10;
    }
}

