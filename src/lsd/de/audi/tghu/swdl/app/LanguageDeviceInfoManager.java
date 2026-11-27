/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.swdl.app.AbstractDeviceInfoManager;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.Utilities;

public class LanguageDeviceInfoManager
extends AbstractDeviceInfoManager {
    private static final String TTS_NAME = "sssTts";
    private static final String SDS_NAME = "sssRecog";
    private static final String LANG_RUSSIAN = "ru_RU";
    private static final long DEVICE_TIMEOUT = 10000L;
    private static final long MODULE_TIMEOUT = 2000L;
    private DeviceInfo ttsInfo = null;
    private DeviceInfo sdsInfo = null;
    private DeviceInfo currentDevice = null;
    private ModuleInfo currentModule = null;
    private String targetLanguage = null;

    private class DeviceInfo {
        int id;
        String name;
        int additionalInfo;
        String[] languages;
        int targetLanguageIndex;
        int currentLanguageIndex;
        int expectedLanguageIndex;
        boolean waiting = false;
        boolean needsDownload = false;

        DeviceInfo(int n, String string, int n2) {
            this.id = n;
            this.name = string;
            this.additionalInfo = n2;
            this.languages = null;
            this.targetLanguageIndex = -1;
            this.currentLanguageIndex = -1;
            this.expectedLanguageIndex = -1;
        }

        int getLanguageIndex(String string) {
            if (string == null || this.languages == null) {
                return -1;
            }
            for (int i = 0; i < this.languages.length; ++i) {
                if (string.equals(this.languages[i])) {
                    return i;
                }
            }
            return -1;
        }

        String languageIndexToName(int n) {
            if (this.languages == null || n < 0 || n >= this.languages.length) {
                return "--OFF";
            }
            return this.languages[n];
        }

        boolean startSelectLanguage() {
            SwdlApp.logHMI.log(100000, 1114349, (Object)this.name);
            LanguageDeviceInfoManager.this.currentDevice = this;
            this.waiting = true;
            LanguageDeviceInfoManager.this.doSelectDevice(this.id);
            this.waitForSelection();
            return this.needsDownload;
        }

        void initLanguageList(String[] stringArray, short s, short s2) {
            if (this.targetLanguageIndex == -1) {
                SwdlApp.logHMI.log(10000000, 0x1100EE, (long)this.targetLanguageIndex);
                if (LanguageDeviceInfoManager.this.isAccessSelection()) {
                    LanguageDeviceInfoManager.this.currentDevice.doDeselect();
                } else {
                    LanguageDeviceInfoManager.this.currentDevice.triggerSelectionDone();
                }
            } else if (this.targetLanguageIndex != s) {
                if (LanguageDeviceInfoManager.this.isAccessSelection()) {
                    LanguageDeviceInfoManager.this.doSelectLanguage(this.targetLanguageIndex);
                    this.needsDownload = true;
                }
                LanguageDeviceInfoManager.this.currentDevice.triggerSelectionDone();
            } else {
                SwdlApp.logHMI.log(10000000, 1114351, (long)this.targetLanguageIndex);
                if (LanguageDeviceInfoManager.this.isAccessSelection()) {
                    this.needsDownload = this.additionalInfo == 1 || this.additionalInfo == 5 || this.additionalInfo == 6;
                }
                LanguageDeviceInfoManager.this.currentDevice.triggerSelectionDone();
            }
        }

        void doDeselect() {
            switch (this.additionalInfo) {
                case 0: 
                case 2: 
                case 3: 
                case 4: {
                    SwdlApp.logHMI.log(10000000, 0x1100F0, (Object)this.name);
                    this.triggerSelectionDone();
                    break;
                }
                default: {
                    LanguageDeviceInfoManager.this.getDeviceInfoDSIHandler().doGetModules();
                    if (AbstractDeviceInfoManager.SIMULATE) {
                        ATIPThreadPool.getDefault().execute(new Runnable(){

                            public void run() {
                                Utilities.sleep(500L);
                                LanguageDeviceInfoManager.this.getDeviceInfoDSIHandler().getModules(new String[]{"AMP", "AM/FM", "DAB"}, new int[]{1, 2, 3}, new short[]{2, 3, 4});
                            }
                        });
                    }
                    this.waitForSelection();
                }
            }
        }

        void logLanguageSelection() {
            SwdlApp.logHMI.log(10000000, 0x1100F1, (Object)this.name, (Object)this.languages);
            SwdlApp.logHMI.log(10000000, 1114354, (long)this.currentLanguageIndex, (long)this.expectedLanguageIndex, (long)this.targetLanguageIndex);
        }

        synchronized void triggerSelectionDone() {
            SwdlApp.logHMI.log(100000, 1114355, (Object)this.name);
            this.waiting = false;
            this.notifyAll();
        }

        synchronized void waitForSelection() {
            SwdlApp.logHMI.log(100000, 1114356, (Object)this.name);
            if (this.waiting) {
                try {
                    this.wait(10000L);
                }
                catch (InterruptedException interruptedException) {
                    Thread.interrupted();
                }
            }
            if (this.waiting) {
                SwdlApp.logHMI.log(100000, 1114357, (Object)this.name);
            }
        }
    }

    public LanguageDeviceInfoManager(SwdlApp swdlApp, String string) {
        super(swdlApp);
        this.targetLanguage = string;
    }

    public void doGetDevices(int n, String string, boolean bl) {
        SwdlApp.logHMI.log(10000000, 1114359, (long)n);
        super.doGetDevices(n, string, bl);
        this.ttsInfo = null;
        this.getDeviceInfoDSIHandler().doGetDevices();
        if (AbstractDeviceInfoManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(500L);
                    LanguageDeviceInfoManager.this.getDeviceInfoDSIHandler().getDevices(new String[]{"MU", "Radio", "CDC", "NAV07_5", LanguageDeviceInfoManager.TTS_NAME, LanguageDeviceInfoManager.SDS_NAME}, new int[]{1, 2, 3, 4, 5, 6});
                }
            });
        }
    }

    public void updateDeviceList(String[] stringArray, int[] nArray) {
        SwdlApp.logHMI.log(10000000, 0x110102, (Object)stringArray, (Object)nArray);
        ATIPThreadPool.getDefault().execute(new DeviceListHandler(stringArray, nArray));
    }

    public void doSelectDevice(int n) {
        SwdlApp.logHMI.log(10000000, 0x110103, (long)n);
        this.getDeviceInfoDSIHandler().doSetDevice((short)n);
        this.doGetLanguages();
    }

    public void doGetLanguages() {
        SwdlApp.logHMI.log(10000000, 0x110104);
        this.getDeviceInfoDSIHandler().doGetLanguages();
        if (AbstractDeviceInfoManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(500L);
                    if (LanguageDeviceInfoManager.this.isAccessSelection()) {
                        if (LanguageDeviceInfoManager.this.currentDevice != null && (LanguageDeviceInfoManager.TTS_NAME.equals(((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).currentDevice.name) || LanguageDeviceInfoManager.SDS_NAME.equals(((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).currentDevice.name))) {
                            LanguageDeviceInfoManager.this.getDeviceInfoDSIHandler().getLanguages(new String[]{"de_DE", "en_US", "en_GB", "cn_ZH"}, (short)0, (short)0);
                        } else {
                            LanguageDeviceInfoManager.this.getDeviceInfoDSIHandler().getLanguages(new String[0], (short)0, (short)0);
                        }
                    } else {
                        LanguageDeviceInfoManager.this.getDeviceInfoDSIHandler().getLanguages(new String[]{"de_DE", "en_US", "en_GB", "cn_ZH"}, (short)1, (short)1);
                    }
                }
            });
        }
    }

    public void updateLanguageList(String[] stringArray, short s, short s2) {
        SwdlApp.logHMI.log(10000000, 0x110106, (Object)stringArray, (long)s, (long)s2);
        ATIPThreadPool.getDefault().execute(new LanguageListHandler(stringArray, s, s2));
    }

    public void doSelectLanguage(int n) {
        SwdlApp.logHMI.log(10000000, 0x110107, (long)n);
        if (this.isAccessSelection()) {
            this.getSelectionDSIHandler().doSetTargetLanguage((short)n);
        }
    }

    public void updateSelectedLanguage(short s) {
        SwdlApp.logHMI.log(10000000, 0x110108, (long)s);
    }

    public void updateModuleList(String[] stringArray, int[] nArray, short[] sArray) {
        SwdlApp.logHMI.log(10000000, 0x110109, (Object)stringArray, (Object)nArray);
        ATIPThreadPool.getDefault().execute(new ModuleListHandler(stringArray, nArray));
    }

    public void doSelectModule(int n) {
        SwdlApp.logHMI.log(10000000, 0x11010A, (Object)this.currentModule.name, (long)n);
        this.getDeviceInfoDSIHandler().doSetModule((short)n);
        this.getDeviceInfoDSIHandler().doGetAdditionalInfo();
        if (AbstractDeviceInfoManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(200L);
                    LanguageDeviceInfoManager.this.getDeviceInfoDSIHandler().getAdditionalInfo(new int[]{1, 2, 3});
                }
            });
        }
    }

    public void setIsNoExclusiveBoloUpdate(boolean bl) {
    }

    public void setIsDataModule(boolean bl) {
    }

    public void updateFileList(String[] stringArray) {
    }

    public void doSelectFile(int n) {
    }

    public void setTargetVersions(long[] lArray) {
    }

    public void setVersions(long[] lArray) {
    }

    public void updateFileDetails(String string) {
    }

    public void setAdditionalInfo(int[] nArray) {
        SwdlApp.logHMI.log(10000000, 0x11010B, (Object)nArray, (Object)this.currentModule.name);
        for (short s = 0; s < nArray.length; s = (short)((short)(s + 1))) {
            switch (nArray[s]) {
                case 1: 
                case 6: {
                    SwdlApp.logHMI.log(10000000, 0x11010C, (Object)this.currentModule.name, (long)s);
                    this.getDeviceInfoDSIHandler().doToggleSelection(s);
                    return;
                }
            }
        }
        this.currentModule.triggerSelectionDone();
    }

    public void updateErrors(String string) {
    }

    public void updateSummary(String string) {
    }

    public void leaveSummaryChanged() {
    }

    private class ModuleInfo {
        int id;
        String name;
        int additionalInfo;
        boolean waiting = false;
        boolean needsDownload = false;

        ModuleInfo(int n, String string, int n2) {
            this.id = n;
            this.name = string;
            this.additionalInfo = n2;
        }

        void doDeselect() {
            switch (this.additionalInfo) {
                case 0: 
                case 2: 
                case 3: 
                case 4: {
                    SwdlApp.logHMI.log(10000000, 1114358, (Object)this.name);
                    this.triggerSelectionDone();
                    break;
                }
                default: {
                    LanguageDeviceInfoManager.this.currentModule = this;
                    this.waiting = true;
                    LanguageDeviceInfoManager.this.doSelectModule(this.id);
                    this.waitForSelection();
                }
            }
        }

        synchronized void triggerSelectionDone() {
            SwdlApp.logHMI.log(100000, 1114355, (Object)this.name);
            this.waiting = false;
            this.notifyAll();
        }

        synchronized void waitForSelection() {
            SwdlApp.logHMI.log(100000, 1114356, (Object)this.name);
            if (this.waiting) {
                try {
                    this.wait(2000L);
                }
                catch (InterruptedException interruptedException) {
                    Thread.interrupted();
                }
            }
            if (this.waiting) {
                SwdlApp.logHMI.log(100000, 1114357, (Object)this.name);
            }
        }
    }

    private class DeviceListHandler
    implements Runnable {
        String[] devices;
        int[] additionalInfo;

        DeviceListHandler(String[] stringArray, int[] nArray) {
            this.devices = stringArray;
            this.additionalInfo = nArray;
        }

        private int evaluateResult(DeviceInfo deviceInfo, DeviceInfo deviceInfo2) {
            int n = 0;
            if (deviceInfo != null) {
                if (deviceInfo.targetLanguageIndex == -1) {
                    SwdlApp.logHMI.log(10000000, 1114360, (Object)LanguageDeviceInfoManager.this.targetLanguage);
                    n = 3;
                } else if (deviceInfo.additionalInfo == 3) {
                    SwdlApp.logHMI.log(10000000, "updateLanguageList: TTS language download did not succeed! TTS device reports result NOK");
                    n = 4;
                } else if (deviceInfo.targetLanguageIndex != deviceInfo.currentLanguageIndex) {
                    SwdlApp.logHMI.log(10000000, 1114361, (Object)deviceInfo.languageIndexToName(deviceInfo.currentLanguageIndex), (Object)LanguageDeviceInfoManager.this.targetLanguage);
                    Framework.getLanguageManager().setTTSLanguage(deviceInfo.languageIndexToName(deviceInfo.currentLanguageIndex));
                    n = 4;
                } else {
                    SwdlApp.logHMI.log(10000000, 1114362, (Object)LanguageDeviceInfoManager.this.targetLanguage);
                    Framework.getLanguageManager().setTTSLanguage(LanguageDeviceInfoManager.this.targetLanguage);
                }
            } else {
                SwdlApp.logHMI.log(10000000, 1114362, (Object)LanguageDeviceInfoManager.this.targetLanguage);
                n = 6;
            }
            if (deviceInfo2 != null && n == 0) {
                if (deviceInfo2.targetLanguageIndex == -1) {
                    if (!LanguageDeviceInfoManager.LANG_RUSSIAN.equals(LanguageDeviceInfoManager.this.targetLanguage)) {
                        SwdlApp.logHMI.log(10000000, 1114363, (Object)LanguageDeviceInfoManager.this.targetLanguage, (Object)LanguageDeviceInfoManager.SDS_NAME);
                        n = 3;
                    } else {
                        SwdlApp.logHMI.log(100000, 1114364, (Object)LanguageDeviceInfoManager.this.targetLanguage);
                    }
                } else if (deviceInfo2.additionalInfo == 3) {
                    SwdlApp.logHMI.log(10000000, "updateLanguageList: SDS language download did not succeed! SDS device reports result NOK");
                    n = 4;
                } else if (deviceInfo2.targetLanguageIndex != deviceInfo2.currentLanguageIndex) {
                    SwdlApp.logHMI.log(10000000, 1114365, (Object)deviceInfo2.languageIndexToName(deviceInfo2.currentLanguageIndex), (Object)LanguageDeviceInfoManager.this.targetLanguage);
                    n = 4;
                } else {
                    SwdlApp.logHMI.log(10000000, 1114366, (Object)LanguageDeviceInfoManager.this.targetLanguage);
                    Framework.getLanguageManager().setSDSLanguage(LanguageDeviceInfoManager.this.targetLanguage);
                }
            }
            return n;
        }

        public void run() {
            boolean bl = false;
            int n;
            LanguageDeviceInfoManager.this.ttsInfo = null;
            LanguageDeviceInfoManager.this.sdsInfo = null;
            Thread.currentThread().setName(Thread.currentThread().getName() + "LanguageChange: DeviceListHandler");
            for (n = 0; n < this.devices.length; ++n) {
                DeviceInfo deviceInfo = new DeviceInfo(n, this.devices[n], this.additionalInfo[n]);
                bl |= deviceInfo.startSelectLanguage();
                if (LanguageDeviceInfoManager.TTS_NAME.equals(this.devices[n])) {
                    LanguageDeviceInfoManager.this.ttsInfo = deviceInfo;
                    LanguageDeviceInfoManager.this.ttsInfo.logLanguageSelection();
                    if (((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).ttsInfo.needsDownload) {
                        Framework.getLanguageManager().addDownloadDevice("Speech tts");
                    }
                }
                if (LanguageDeviceInfoManager.SDS_NAME.equals(this.devices[n])) {
                    LanguageDeviceInfoManager.this.sdsInfo = deviceInfo;
                    LanguageDeviceInfoManager.this.sdsInfo.logLanguageSelection();
                    if (((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).sdsInfo.needsDownload) {
                        Framework.getLanguageManager().addDownloadDevice("Speech recog");
                    }
                }
            }
            if (LanguageDeviceInfoManager.this.isAccessSelection()) {
                if (bl) {
                    SwdlApp.logHMI.log(10000000, 0x1100FF);
                    LanguageDeviceInfoManager.this.getSelectionManager().doCheckStartDownload();
                } else {
                    SwdlApp.logHMI.log(10000000, 0x110100, (Object)LanguageDeviceInfoManager.this.targetLanguage);
                    n = this.evaluateResult(LanguageDeviceInfoManager.this.ttsInfo, LanguageDeviceInfoManager.this.sdsInfo);
                    LanguageDeviceInfoManager.this.getSwdlApp().doneLanguageChange(n, false);
                }
            } else if (LanguageDeviceInfoManager.this.isSummarySelection()) {
                SwdlApp.logHMI.log(10000000, 0x110101, (Object)LanguageDeviceInfoManager.this.targetLanguage);
                n = this.evaluateResult(LanguageDeviceInfoManager.this.ttsInfo, LanguageDeviceInfoManager.this.sdsInfo);
                LanguageDeviceInfoManager.this.getSwdlApp().doneLanguageChange(n, true);
            }
        }
    }

    private class LanguageListHandler
    implements Runnable {
        String[] languages;
        short indexReportedLanguage;
        short indexExpectedTargetLanguage;

        LanguageListHandler(String[] stringArray, short s, short s2) {
            this.languages = stringArray;
            this.indexReportedLanguage = s;
            this.indexExpectedTargetLanguage = s2;
        }

        public void run() {
            Thread.currentThread().setName(Thread.currentThread().getName() + "LanguageChange: LanguageListHandler");
            SwdlApp.logHMI.log(10000000, 0x110105, (Object)((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).currentDevice.name);
            ((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).currentDevice.languages = this.languages;
            ((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).currentDevice.currentLanguageIndex = this.indexReportedLanguage;
            ((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).currentDevice.expectedLanguageIndex = this.indexExpectedTargetLanguage;
            ((LanguageDeviceInfoManager)LanguageDeviceInfoManager.this).currentDevice.targetLanguageIndex = LanguageDeviceInfoManager.this.currentDevice.getLanguageIndex(LanguageDeviceInfoManager.this.targetLanguage);
            LanguageDeviceInfoManager.this.currentDevice.logLanguageSelection();
            LanguageDeviceInfoManager.this.currentDevice.initLanguageList(this.languages, this.indexReportedLanguage, this.indexExpectedTargetLanguage);
        }
    }

    private class ModuleListHandler
    implements Runnable {
        String[] modules;
        int[] additionalInfo;

        ModuleListHandler(String[] stringArray, int[] nArray) {
            this.modules = stringArray;
            this.additionalInfo = nArray;
        }

        public void run() {
            Thread.currentThread().setName(Thread.currentThread().getName() + "LanguageChange: ModuleListHandler");
            for (int i = 0; i < this.modules.length; ++i) {
                new ModuleInfo(i, this.modules[i], this.additionalInfo[i]).doDeselect();
            }
            LanguageDeviceInfoManager.this.currentDevice.triggerSelectionDone();
        }
    }
}

