/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.readout;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutOnRoadQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutOnRouteQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutQueue;

public abstract class TMCReadOutQueueFactory {
    public static TMCReadOutQueue createTmcReadOutOnRouteQueue(LogChannel logChannel, HMIService hMIService) {
        return new TMCReadOutOnRouteQueue(logChannel, hMIService);
    }

    public static TMCReadOutQueue createTmcReadOutXUrgentQueue(LogChannel logChannel, HMIService hMIService) {
        return new TMCReadOutOnRoadQueue(logChannel, hMIService);
    }

    public static TMCReadOutQueue createTmcReadOutOnRoadQueue(LogChannel logChannel, HMIService hMIService) {
        return new TMCReadOutOnRoadQueue(logChannel, hMIService);
    }
}

