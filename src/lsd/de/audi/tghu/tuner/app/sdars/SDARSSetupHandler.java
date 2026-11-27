/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.sdars;

import de.audi.atip.hmi.model.ListListener;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.sdars.GUIHandlerSDARS;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;

public class SDARSSetupHandler {
    private static final int ARRAY_INDEX_STATION_INFO = 0;
    private static final int ARRAY_INDEX_STATION_DISPLAY_ORDER_ALGO = 1;
    private static final int ARRAY_INDEX_CAT_FILTER_SIZE = 2;
    private static final int ARRAY_INDEX_CAT_FILTER_ACTIVE = 3;
    private static final int SETUP_HEADER_SIZE = 4;
    private int[] setupArray = new int[4];

    SDARSSetupHandler() {
        this.setupArray[2] = 0;
    }

    public boolean disableCatFilter() {
        this.setupArray[3] = 1;
        AbstractTuner.getStorage().storeSDARSSetup(this.setupArray);
        return true;
    }

    public boolean enableCatFilter() {
        this.setupArray[3] = 0;
        AbstractTuner.getStorage().storeSDARSSetup(this.setupArray);
        return false;
    }

    public boolean disableStationInfoTooltip() {
        AbstractTuner.getModelPool().tunSetupSDARMainStationInfoChoice.setValue(1);
        AbstractTuner.getModelPool().sdarsStationTooltip.setStatus(0);
        AbstractTuner.getModelPool().memoryList.removeHint(4);
        AbstractTuner.getModelPool().sdarsStationList.removeHint(4);
        this.setupArray[0] = 1;
        AbstractTuner.getStorage().storeSDARSSetup(this.setupArray);
        return true;
    }

    public boolean enableStationInfoToolTip() {
        AbstractTuner.getModelPool().tunSetupSDARMainStationInfoChoice.setValue(0);
        AbstractTuner.getModelPool().sdarsStationTooltip.setStatus(1);
        this.setupArray[0] = 0;
        AbstractTuner.getStorage().storeSDARSSetup(this.setupArray);
        return false;
    }

    public void setSortAlgo(int n) {
        this.setupArray[1] = n;
        AbstractTuner.getStorage().storeSDARSSetup(this.setupArray);
    }

    public synchronized void setCatFilterIds(int[] nArray) {
        if (nArray.length == 0 && this.setupArray.length > 4) {
            int[] nArray2 = new int[]{this.setupArray[0], this.setupArray[1], 0, this.setupArray[3]};
            this.setupArray = nArray2;
        } else if (nArray.length == this.setupArray.length + 4) {
            for (int i = 0; i < nArray.length; ++i) {
                this.setupArray[4 + i] = nArray[i];
            }
            this.setupArray[2] = nArray.length;
        } else {
            int[] nArray3 = new int[4 + nArray.length];
            for (int i = 0; i < nArray.length; ++i) {
                nArray3[4 + i] = nArray[i];
            }
            nArray3[2] = nArray.length;
            nArray3[3] = this.setupArray[3];
            nArray3[0] = this.setupArray[0];
            nArray3[1] = this.setupArray[1];
            this.setupArray = nArray3;
        }
        AbstractTuner.getStorage().storeSDARSSetup(this.setupArray);
    }

    public int[] getSetupArray() {
        return this.setupArray;
    }

    public boolean isCatFilterActivated() {
        if (this.setupArray.length < 4) {
            return false;
        }
        return this.setupArray[3] == 1 ? false : true;
    }

    public synchronized void setSetupArray(int[] nArray) {
        this.setupArray = nArray;
        ((ListListener)SDARSTuner.getInstance().getGUIHandler()).itemSelected(10143, nArray[0], 0);
        switch (nArray[1]) {
            case 4: {
                ((ListListener)SDARSTuner.getInstance().getGUIHandler()).itemSelected(10139, 0, 0);
                AbstractTuner.getModelPool().categoryOverviewVisibleChoice.setValue(1);
                break;
            }
            case 3: {
                ((ListListener)SDARSTuner.getInstance().getGUIHandler()).itemSelected(10140, 0, 0);
                AbstractTuner.getModelPool().categoryOverviewVisibleChoice.setValue(1);
                break;
            }
            case 1: {
                ((ListListener)SDARSTuner.getInstance().getGUIHandler()).itemSelected(10141, 0, 0);
                AbstractTuner.getModelPool().categoryOverviewVisibleChoice.setValue(0);
                break;
            }
            default: {
                ((ListListener)SDARSTuner.getInstance().getGUIHandler()).itemSelected(10142, 0, 0);
                AbstractTuner.getModelPool().categoryOverviewVisibleChoice.setValue(0);
            }
        }
        GUIHandlerSDARS.stationListHandler.activateCatFilter(this.isCatFilterActivated());
    }

    public int[] getLastCatFilterIds() {
        int n = this.setupArray[2];
        int[] nArray = new int[n];
        if (n != 0) {
            System.arraycopy((Object)this.setupArray, 4, (Object)nArray, 0, n);
        }
        return nArray;
    }
}

