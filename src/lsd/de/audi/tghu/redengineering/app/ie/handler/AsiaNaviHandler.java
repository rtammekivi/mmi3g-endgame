/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.handler;

import de.audi.atip.interapp.AsiaHMIImportExportListenerService;
import de.audi.atip.interapp.AsiaHMIImportExportService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.redengineering.app.ie.handler.AbstractClient;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import org.dsi.ifc.global.DSIGlobal;

public class AsiaNaviHandler
extends AbstractClient
implements AsiaHMIImportExportListenerService {
    private AsiaHMIImportExportService service;

    public AsiaNaviHandler(LogChannel logChannel) {
        super(logChannel, IEClient.IE_FILE_NAVI_ASIA);
    }

    public int getID() {
        return 4;
    }

    public String toString() {
        return "AsiaNaviHandler";
    }

    public void registerService(AsiaHMIImportExportService asiaHMIImportExportService) {
        this.lc.log(10000000, 1114244, (Object)asiaHMIImportExportService);
        this.service = asiaHMIImportExportService;
    }

    public void startExport(IETask iETask) {
        this.lc.log(10000000, 1114245, (Object)this.file, 0L);
        this.setTask(iETask);
        try {
            this.service.createExportFile(IEClient.IE_FILE_NAVI_ASIA.getAbsolutePath(), 0);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114246, (Object)this.file, 0L);
            iETask.updateClientResult(this, "<failed>", false);
        }
    }

    public void startImport(IETask iETask) {
        this.lc.log(10000000, 1114247, (Object)this.file, 0L);
        this.setTask(iETask);
        try {
            this.service.importFile(IEClient.IE_FILE_NAVI_ASIA.getAbsolutePath(), 0);
        }
        catch (Exception exception) {
            this.lc.log(10000, 0x110088, (Object)this.file, 0L);
            iETask.updateClientResult(this, "<failed>", false);
        }
    }

    public void updateCreateExportFile(int n, boolean bl) {
        this.lc.log(10000000, 1114249, bl, (long)n);
        try {
            this.getTask().updateClientResult(this, this.file, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114250);
        }
    }

    public void updateImportFile(int n, boolean bl) {
        this.lc.log(10000000, 1114251, bl, (long)n);
        try {
            this.getTask().updateClientResult(this, this.file, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114252);
        }
    }

    public void unregisterDSI() {
    }

    public void registerDSI(DSIGlobal dSIGlobal) {
    }
}

