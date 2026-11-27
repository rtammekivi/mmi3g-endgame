/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.HMIModelBank;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;

public abstract class AbstractModelBank
implements HMIModelBank {
    private static final String LOG_CH_EVENT = "Fw.ATIPEvent";
    private static final String LOG_CH_MODELS = "Fw.ATIPModel";
    private static HMIService hmiService;
    private static LogChannel eventLogChannel;
    private static LogChannel modelLogChannel;
    protected static LogChannel logBench;
    protected HMIModel[] models;
    protected final int moduleID;
    private final int modelCount;

    protected AbstractModelBank(int n, int n2, int n3) {
        if (logBench != null) {
            logBench.log(10000000, 1966147);
        }
        this.moduleID = n;
        this.models = new HMIModel[n2];
        if (logBench != null) {
            logBench.log(10000000, 1966148);
        }
        this.modelCount = n3;
    }

    public int[] getAllModelIds() {
        int[] nArray = new int[this.modelCount];
        int n = 0;
        int n2 = 0;
        for (n = 0; n < this.models.length; ++n) {
            if (this.models[n] != null) {
                nArray[n2] = this.models[n].getID();
                ++n2;
            }
        }
        return nArray;
    }

    public static LogChannel getEventLogChannel() {
        return eventLogChannel;
    }

    public static void setHMIservice(HMIService hMIService) {
        hmiService = hMIService;
    }

    public static HMIService getHMIservice() {
        return hmiService;
    }

    public static void initLogging(LogChannelFactory logChannelFactory) {
        eventLogChannel = logChannelFactory.getLogChannel(LOG_CH_EVENT);
        modelLogChannel = logChannelFactory.getLogChannel(LOG_CH_MODELS);
        logBench = logChannelFactory.getLogChannel("Ext.Benchmark");
    }

    public HMIModel getModel(int n) {
        int n2 = n / 10000;
        if (n2 != this.moduleID) {
            throw new IllegalArgumentException("wrong module id " + n2);
        }
        if ((n %= 10000) > this.models.length) {
            return null;
        }
        return this.models[n];
    }

    public static LogChannel getModelLogChannel() {
        return modelLogChannel;
    }
}

