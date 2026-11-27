/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.dab;

import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;

public abstract class AbstractDABListHandler
extends AbstractListHandler {
    public static final int MAX_ROWS_DAB_LIST = 250;
    public static final int MAX_COLS_DAB_LIST = 13;
    public static final int INDEX_ROW_ID = 0;
    public static final int INDEX_FOLDER_ID = 1;
    public static final int INDEX_IS_FOLDER = 2;
    public static final int INDEX_LD_OPEN = 3;
    public static final int INDEX_LD_CLOSED = 4;
    public static final int INDEX_RECORD_SET = 5;
    public static final int INDEX_FULL_LABEL = 6;
    public static final int INDEX_PTY = 7;
    public static final int INDEX_FM_LINKING = 8;
    public static final int INDEX_OBJ = 9;
    public static final int INDEX_SIGN_COMBI_OPEN = 10;
    public static final int INDEX_SIGN_COMBI_CLOSED = 11;
    public static final int INDEX_SHORT_LABEL = 12;
    public static final int RS_ENSEMBLE_CLOSED_NAME_FM = 0;
    public static final int RS_ENSEMBLE_CLOSED_NAME_MUTE = 1;
    public static final int RS_ENSEMBLE_OPEN_NAME = 2;
    public static final int RS_SERVICE_FM = 3;
    public static final int RS_SERVICE_MUTE = 4;
    public static final int RS_SERVICE_PTY = 5;
    public static final int RS_SUBSERVICE_MUTE = 6;
    public static final int RS_SUBSERVICE_PTY = 7;

    protected int getIndexByComponent(int n, ComponentInfo componentInfo, ListModelApp listModelApp) {
        if (componentInfo == null) {
            return -1;
        }
        if (componentInfo.getEnsID() <= 0) {
            return -1;
        }
        TunerObjectContainer tunerObjectContainer;
        int n2 = 0;
        int n3 = listModelApp.getLength();
        for (n2 = n; n2 < n3; ++n2) {
            tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)listModelApp.getCell((int)n2, (int)9)).value;
            if (tunerObjectContainer.type == 1) {
                ComponentInfo componentInfo2 = tunerObjectContainer.getComponent();
                if (!(componentInfo2.SCIDI != componentInfo.SCIDI || componentInfo2.EnsID != componentInfo.EnsID || componentInfo2.SID != componentInfo.SID || componentInfo2.EnsECC != componentInfo.EnsECC)) {
                    return n2;
                }
            }
        }
        return -1;
    }

    protected int getIndexByService(int n, ServiceInfo serviceInfo, ListModelApp listModelApp) {
        if (serviceInfo == null) {
            return -1;
        }
        if (serviceInfo.getSID() <= 0L) {
            return -1;
        }
        int n2 = 0;
        int n3 = listModelApp.getLength();
        for (n2 = n; n2 < n3; ++n2) {
            TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)listModelApp.getCell((int)n2, (int)9)).value;
            if (tunerObjectContainer.type != 0) continue;
            ServiceInfo serviceInfo2 = tunerObjectContainer.getDABService();
            if (serviceInfo2.EnsID == serviceInfo.EnsID && serviceInfo2.EnsECC == serviceInfo.EnsECC && serviceInfo2.SID == serviceInfo.SID) {
                return n2;
            }
        }
        return -1;
    }

    protected int getIndexByEnsemble(int n, EnsembleInfo ensembleInfo, ListModelApp listModelApp) {
        if (ensembleInfo == null) {
            return -1;
        }
        if (ensembleInfo.getEnsID() <= 0) {
            return -1;
        }
        int n2 = 0;
        int n3 = listModelApp.getLength();
        for (n2 = n; n2 < n3; ++n2) {
            TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)listModelApp.getCell((int)n2, (int)9)).value;
            if (tunerObjectContainer.type != 2) continue;
            EnsembleInfo ensembleInfo2 = tunerObjectContainer.getEnsemble();
            if (ensembleInfo2.EnsID == ensembleInfo.EnsID && ensembleInfo2.EnsECC == ensembleInfo.EnsECC) {
                return n2;
            }
        }
        return -1;
    }

    public abstract void highlightItem(TunerObjectContainer var1, boolean var2);
}

