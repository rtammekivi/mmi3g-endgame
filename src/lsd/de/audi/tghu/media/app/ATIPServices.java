/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.base.Framework;
import de.audi.atip.base.StartupManager;
import de.audi.atip.diag.DiagnosisManager;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.tghu.jdsi.JDSIManager;

public final class ATIPServices {
    private static JDSIManager jdsiMgr;
    private static LogChannelFactory logChFactory;
    private static StorageManager storageMgr;
    private static HMIService hmiSvc;
    private static SysApp systemApp;
    private static StartupManager startupMgr;
    private static DiagnosisManager diagnosisApp;

    public static void init(JDSIManager jDSIManager, LogChannelFactory logChannelFactory, StorageManager storageManager, HMIService hMIService, SysApp sysApp, DiagnosisManager diagnosisManager) {
        jdsiMgr = jDSIManager;
        logChFactory = logChannelFactory;
        storageMgr = storageManager;
        hmiSvc = hMIService;
        systemApp = sysApp;
        diagnosisApp = diagnosisManager;
    }

    public static void init() {
        jdsiMgr = Framework.getJDSIAdmin();
        logChFactory = Framework.getLogChannelFactory();
        storageMgr = Framework.getStorageManager();
        systemApp = Framework.getSysApp();
        diagnosisApp = Framework.getDiagnosisApp();
        startupMgr = Framework.getStartupManager();
    }

    public static void deinit() {
        jdsiMgr = null;
        logChFactory = null;
        storageMgr = null;
        systemApp = null;
        diagnosisApp = null;
    }

    public static DiagnosisManager getDiagnosisApp() {
        return diagnosisApp;
    }

    public static JDSIManager getJDSIAdmin() {
        return jdsiMgr;
    }

    public static LogChannelFactory getLogChannelFactory() {
        return logChFactory;
    }

    public static StorageManager getStorageManager() {
        return storageMgr;
    }

    public static HMIService getHMIService() {
        if (hmiSvc == null) {
            hmiSvc = Framework.getHMIService();
        }
        return hmiSvc;
    }

    public static SysApp getSystemApp() {
        if (systemApp == null) {
            systemApp = Framework.getSysApp();
        }
        return systemApp;
    }

    public static SystemModelBank getSystemModelBank() {
        return ATIPServices.getSystemApp().getModelBank();
    }

    public static void registerSpeedListener(SpeedThresholdListener speedThresholdListener) {
        systemApp.registerCallback(speedThresholdListener, 0);
    }

    public static void deregisterSpeedModel(ChoiceModelApp choiceModelApp) {
        systemApp.unregisterModel(choiceModelApp);
    }

    public static void audioReady() {
        if (startupMgr != null) {
            startupMgr.triggerFirstAudio();
        }
    }
}

