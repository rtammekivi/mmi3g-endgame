/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.diag;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.DiagnosisApplication;
import de.audi.atip.diag.DiagnosisManager;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.atip.util.SimpleIntObjectMap;
import de.audi.tghu.diag.DiagnosisDSIHandler;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs;

public class DiagnosisApp
implements DiagnosisManager {
    private static DiagnosisApp instance;
    private static DiagnosisDSIHandler dsiHandler;
    private static final int ENG_MODE_DEFAULT = 0;
    private static final int NAMESPACE;
    private static final int DIAG_APP = 1;
    private static final int DIAG_ENG_STATE = 1;
    private static final int[] DIAG_ENG_STATE_ADR;
    private LogChannel logDiagMain = Framework.getLogChannel("Fw.Diagnosis.Main");
    private SimpleIntObjectMap diagApps = new SimpleIntObjectMap(10);
    private boolean dsiFound = false;
    private int engState = 0;

    private DiagnosisApp() {
        Framework.getSysApp().getModelBank().greenEngineeringModeChoice.setValue(this.loadEngState());
    }

    public static DiagnosisApp getInstance() {
        if (instance == null) {
            instance = new DiagnosisApp();
            dsiHandler.setApp(instance);
        }
        return instance;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void addDiagnosisApplication(int n, DiagnosisApplication diagnosisApplication) {
        this.logDiagMain.log(10000000, 2032079, (long)n);
        synchronized (this.diagApps) {
            this.diagApps.add(n, diagnosisApplication);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void removeDiagnosisApplication(int n) {
        this.logDiagMain.log(10000000, 2032080, (long)n);
        synchronized (this.diagApps) {
            this.diagApps.remove(n);
        }
    }

    public void setDiagnosisDSI(DSIDiagHMIAttribs dSIDiagHMIAttribs) {
        this.logDiagMain.log(1000000, 2032081, (Object)dSIDiagHMIAttribs);
        this.dsiFound = dSIDiagHMIAttribs == null ? false : true;
        dsiHandler.setDiagnosisDSI(dSIDiagHMIAttribs);
    }

    DiagnosisDSIHandler getDsiHandler() {
        return dsiHandler;
    }

    boolean isDsiFound() {
        return this.dsiFound;
    }

    DiagnosisApplication getDiagAppById(int n) {
        return (DiagnosisApplication)this.diagApps.get(n);
    }

    void storeEngState(int n) {
        if (n != this.engState) {
            StorageManager storageManager = Framework.getStorageManager();
            if (storageManager == null) {
                this.logDiagMain.log(10000, 2032082);
                return;
            }
            this.logDiagMain.log(10000000, 2032083, (long)n);
            storageManager.setInt(DIAG_ENG_STATE_ADR, n);
            this.engState = n;
        }
    }

    int loadEngState() {
        StorageManager storageManager = Framework.getStorageManager();
        if (storageManager == null) {
            this.logDiagMain.log(10000, 2032084);
        } else {
            try {
                this.engState = storageManager.getInt(DIAG_ENG_STATE_ADR, 0);
            }
            catch (NoSuchDataException noSuchDataException) {
                this.logDiagMain.log(10000, 2032085, (Throwable)noSuchDataException);
            }
        }
        this.logDiagMain.log(1000000, 2032086, (long)this.engState);
        return this.engState;
    }

    static {
        dsiHandler = new DiagnosisDSIHandler();
        NAMESPACE = StorageUtils.getNamespaceHash("de.audi.tghu.diag");
        DIAG_ENG_STATE_ADR = new int[]{NAMESPACE, 1, 1, 1};
    }
}

