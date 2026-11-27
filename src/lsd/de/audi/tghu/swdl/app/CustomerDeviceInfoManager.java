/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.swdl.CustomerUpdateModelAccess;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.swdl.app.AbstractDeviceInfoManager;
import de.audi.tghu.swdl.app.CustomerProgressManager;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.Utilities;
import java.io.BufferedReader;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Map;
import java.io.Reader;
import java.io.InputStream;

public class CustomerDeviceInfoManager
extends AbstractDeviceInfoManager
implements ButtonListener {
    private static final long DEVICE_TIMEOUT = 10000L;
    private static final long MODULE_TIMEOUT = 2000L;
    private final CustomerUpdateModelAccess modelAccess;
    private DeviceInfo currentDevice = null;
    private DeviceInfo currentUpdate = null;
    private ModuleInfo currentModule = null;
    private boolean replaceVersions = true;
    private boolean ignoreOldVersions = true;

    public CustomerDeviceInfoManager(SwdlApp swdlApp, CustomerUpdateModelAccess customerUpdateModelAccess) {
        super(swdlApp);
        this.modelAccess = customerUpdateModelAccess;
        this.getStartDownloadButton().setButtonListener(this);
        this.getAbortDownloadButton().setButtonListener(this);
    }

    private ChoiceModelApp getProgressStateChoice() {
        return this.modelAccess.getProgressStateChoice();
    }

    private ChoiceModelApp getReadingMetaInfoStateChoice() {
        return this.modelAccess.getReadingMetaInfoStateChoice();
    }

    private LabelModelApp getErrorLabel() {
        return this.modelAccess.getErrorLabel();
    }

    private LabelModelApp getUpdateNameLabel() {
        return this.modelAccess.getUpdateNameLabel();
    }

    private LabelModelApp getUpdateVersionLabel() {
        return this.modelAccess.getUpdateVersionLabel();
    }

    private LabelModelApp getSummaryVersionLabel() {
        return this.modelAccess.getSummaryVersionLabel();
    }

    private LabelModelApp getSummaryStatusLabel() {
        return this.modelAccess.getSummaryStatusLabel();
    }

    private ButtonModelApp getStartDownloadButton() {
        return this.modelAccess.getStartDownloadButton();
    }

    private ButtonModelApp getAbortDownloadButton() {
        return this.modelAccess.getAbortDownloadButton();
    }

    private void selectionError(String string) {
        this.getErrorLabel().setText(string);
        this.getReadingMetaInfoStateChoice().setStatus(1);
        this.getReadingMetaInfoStateChoice().setValue(-1);
    }

    public void setReplaceUpToDateDevices(boolean bl) {
        SwdlApp.logHMI.log(1000000, "setReplaceUpToDateDevices( %1 )", bl);
        this.replaceVersions = bl;
    }

    public void setIgnoreOldVersion(boolean bl) {
        SwdlApp.logHMI.log(1000000, "setIgnoreOldVersion( %1 )", bl);
        this.ignoreOldVersions = bl;
    }

    private Map readAudiUpdate(String string) {
        SwdlApp.logHMI.log(1000000, 1114552, (Object)string);
        if (string == null || string.length() == 0) {
            return null;
        }
        Map hashMap = new HashMap();
        hashMap.put("device", new ArrayList());
        BufferedReader bufferedReader = null;
        String string2;
        try {
            bufferedReader = new BufferedReader(new InputStreamReader(new FileInputStream(string), "UTF-8"));
            while (true) {
                if ((string2 = bufferedReader.readLine()) == null) {
                    break;
                }
                int n = string2.indexOf(61);
                if (n > 0 && n < string2.length() - 1) {
                    String string3 = string2.substring(0, n);
                    String string4 = string2.substring(n + 1);
                    if (string3.equals("device")) {
                        ((ArrayList)hashMap.get(string3)).add(string4);
                    }
                    else {
                        hashMap.put(string3, string4);
                    }
                }
            }
            bufferedReader.close();
        }
        catch (IOException iOException) {
            SwdlApp.logHMI.log(100000, 1114553, (Object)string, (Throwable)iOException);
            hashMap = null;
        }
        return hashMap;
    }

    private String getHmiLanguage() {
        return Framework.getLanguageManager().getHMILanguage();
    }

    private ArrayList getDeviceNames(Map map) {
        return (ArrayList)map.get("device");
    }

    private String getDisplayName(Map map) {
        String string = (String)map.get("name." + this.getHmiLanguage());
        if (string == null) {
            string = (String)map.get("name.default");
        }
        return string;
    }

    private String getDisplayVersion(Map map) {
        String string = (String)map.get("version." + this.getHmiLanguage());
        if (string == null) {
            string = (String)map.get("version.default");
        }
        return string;
    }

    public void keyPressed(int n) {
        SwdlApp.logHMI.log(10000000, 1114554, (long)n);
    }

    public void keyReleased(int n) {
        SwdlApp.logHMI.log(10000000, 0x1101BB, (long)n);
    }

    public void keyTyped(int n) {
        SwdlApp.logHMI.log(1000000, 1114542, (long)n);
        if (n == this.getStartDownloadButton().getID()) {
            SwdlApp.logHMI.log(1000000, 1114556);
            this.getSelectionManager().doCheckStartDownload();
        } else if (n == this.getAbortDownloadButton().getID()) {
            SwdlApp.logHMI.log(1000000, 1114557);
            this.getProgressStateChoice().setValue(0);
            this.getAbortDownloadButton().fireEvent(0);
        } else {
            SwdlApp.logHMI.log(1000000, 1114543, (long)n);
        }
    }

    private class ModuleInfo {
        int id;
        String name;
        int additionalInfo;
        boolean waiting = false;
        boolean needsDownload = false;
        boolean select = false;

        ModuleInfo(int n, String string, int n2) {
            this.id = n;
            this.name = string;
            this.additionalInfo = n2;
        }

        void doDeselect() {
            this.select = false;
            switch (this.additionalInfo) {
                case 0: 
                case 2: 
                case 3: 
                case 4: {
                    SwdlApp.logHMI.log(10000000, 1114358, (Object)this.name);
                    break;
                }
                default: {
                    CustomerDeviceInfoManager.this.currentModule = this;
                    this.waiting = true;
                    CustomerDeviceInfoManager.this.doSelectModule(this.id);
                    this.waitForSelection();
                }
            }
        }

        void doSelect() {
            this.select = true;
            switch (this.additionalInfo) {
                case 1: 
                case 5: 
                case 6: {
                    SwdlApp.logHMI.log(10000000, 1114558, (Object)this.name);
                    break;
                }
                default: {
                    CustomerDeviceInfoManager.this.currentModule = this;
                    this.waiting = true;
                    CustomerDeviceInfoManager.this.doSelectModule(this.id);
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

    private class ModuleListHandler
    implements Runnable {
        String[] modules;
        int[] additionalInfo;

        ModuleListHandler(String[] stringArray, int[] nArray) {
            this.modules = stringArray;
            this.additionalInfo = nArray;
        }

        public void run() {
            Thread.currentThread().setName(Thread.currentThread().getName() + "CustomerUpdate: ModuleListHandler");
            for (int i = 0; i < this.modules.length; ++i) {
                if (((CustomerDeviceInfoManager)CustomerDeviceInfoManager.this).currentDevice.select) {
                    new ModuleInfo(i, this.modules[i], this.additionalInfo[i]).doSelect();
                    continue;
                }
                new ModuleInfo(i, this.modules[i], this.additionalInfo[i]).doDeselect();
            }
            CustomerDeviceInfoManager.this.currentDevice.triggerSelectionDone();
        }
    }

    private class DeviceInfo {
        int id;
        String name;
        int additionalInfo;
        boolean waitingForSelection = false;
        boolean waitingForVersionInfo = false;
        boolean needsDownload = false;
        boolean select = false;
        boolean hasAudiUpdate = false;
        String displayName;
        String oldVersion;
        String newVersion;

        DeviceInfo(int n, String string, int n2) {
            this.id = n;
            this.name = string;
            this.additionalInfo = n2;
            this.displayName = string;
            this.oldVersion = "-";
            this.newVersion = "???";
        }

        String getDescription() {
            return this.displayName;
        }

        String getVersionInfo() {
            if (this.oldVersion == null) {
                return this.newVersion;
            }
            if (this.newVersion.equals(this.oldVersion)) {
                return this.newVersion + CustomerDeviceInfoManager.this.getI18nText(177108);
            }
            return this.oldVersion + " -> " + this.newVersion;
        }

        void setVersionInfo(final String s, final String s2) {
            SwdlApp.logHMI.log(100000, 1114559, this.name);
            final Map access$200 = CustomerDeviceInfoManager.this.readAudiUpdate(s);
            final Map access$201 = CustomerDeviceInfoManager.this.readAudiUpdate(s2);
            if (access$200 != null) {
                final ArrayList access$202 = CustomerDeviceInfoManager.this.getDeviceNames(access$200);
                if (access$202.contains(this.name)) {
                    this.displayName = CustomerDeviceInfoManager.this.getDisplayName(access$200);
                    SwdlApp.logHMI.log(10000000, 1114560, this.displayName);
                    this.newVersion = CustomerDeviceInfoManager.this.getDisplayVersion(access$200);
                    SwdlApp.logHMI.log(10000000, 1114561, this.newVersion);
                    this.hasAudiUpdate = true;
                    if (CustomerDeviceInfoManager.this.currentUpdate == null) {
                        CustomerDeviceInfoManager.this.currentUpdate = this;
                    }
                }
                else {
                    SwdlApp.logHMI.log(100000, 1114562, this.name, access$202);
                }
            }
            else {
                SwdlApp.logHMI.log(1000000, 1114563);
            }
            if (access$201 != null && !CustomerDeviceInfoManager.this.ignoreOldVersions) {
                final ArrayList access$203 = CustomerDeviceInfoManager.this.getDeviceNames(access$201);
                if (access$203.contains(this.name)) {
                    this.oldVersion = CustomerDeviceInfoManager.this.getDisplayVersion(access$201);
                    SwdlApp.logHMI.log(10000000, 1114564, this.oldVersion);
                }
                else {
                    SwdlApp.logHMI.log(10000000, 1114565, this.name, access$203);
                }
            }
            else {
                this.oldVersion = null;
            }
            if (CustomerDeviceInfoManager.this.currentUpdate == this) {
                if (CustomerDeviceInfoManager.this.getUpdateNameLabel() != null) {
                    CustomerDeviceInfoManager.this.getUpdateNameLabel().setText(this.getDescription());
                }
                if (CustomerDeviceInfoManager.this.getUpdateVersionLabel() != null) {
                    CustomerDeviceInfoManager.this.getUpdateVersionLabel().setText(this.getVersionInfo());
                    CustomerDeviceInfoManager.this.getSummaryVersionLabel().setText(this.newVersion);
                }
            }
            this.triggerVersionInfoRead();
        }

        void startReadVersionInfo() {
            SwdlApp.logHMI.log(100000, 1114566, (Object)this.name);
            CustomerDeviceInfoManager.this.currentDevice = this;
            this.waitingForVersionInfo = true;
            CustomerDeviceInfoManager.this.doSelectDevice(this.id);
            this.doReadVersionInfo();
            this.waitForVersionInfo();
        }

        public void doReadVersionInfo() {
            SwdlApp.logHMI.log(10000000, 1114567);
            CustomerDeviceInfoManager.this.getDeviceInfoDSIHandler().doGetFileInfoPath();
            if (AbstractDeviceInfoManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable(){

                    public void run() {
                        Utilities.sleep(500L);
                        CustomerDeviceInfoManager.this.getDeviceInfoDSIHandler().getInfoFilePath("C:/HBpersistence/customerUpdate/" + name + "/AudiUpdate.txt", "C:/HBpersistence/customerUpdate/" + name + "/AudiUpdateDest.txt");
                    }
                });
            }
        }

        void doDeselect() {
            SwdlApp.logHMI.log(10000000, 1114568);
            this.select = false;
            switch (this.additionalInfo) {
                case 0: 
                case 2: 
                case 3: 
                case 4: {
                    SwdlApp.logHMI.log(10000000, 0x1100F0, (Object)this.name);
                    break;
                }
                default: {
                    this.waitingForSelection = true;
                    CustomerDeviceInfoManager.this.getDeviceInfoDSIHandler().doGetModules();
                    if (AbstractDeviceInfoManager.SIMULATE) {
                        ATIPThreadPool.getDefault().execute(new Runnable(){

                            public void run() {
                                Utilities.sleep(500L);
                                CustomerDeviceInfoManager.this.getDeviceInfoDSIHandler().getModules(new String[]{"AMP", "AM/FM", "DAB"}, new int[]{1, 2, 3}, new short[]{2, 3, 4});
                            }
                        });
                    }
                    this.waitForSelection();
                }
            }
        }

        void doSelect() {
            SwdlApp.logHMI.log(10000000, "doSelect( %2, %1 )", (Object)this.name, (long)this.id);
            this.select = true;
            switch (this.additionalInfo) {
                case 1: 
                case 5: 
                case 6: {
                    SwdlApp.logHMI.log(10000000, 1114569, (Object)this.name);
                    break;
                }
                default: {
                    this.waitingForSelection = true;
                    CustomerDeviceInfoManager.this.getDeviceInfoDSIHandler().doGetModules();
                    if (AbstractDeviceInfoManager.SIMULATE) {
                        ATIPThreadPool.getDefault().execute(new Runnable(){

                            public void run() {
                                Utilities.sleep(500L);
                                CustomerDeviceInfoManager.this.getDeviceInfoDSIHandler().getModules(new String[]{"AMP", "AM/FM", "DAB"}, new int[]{1, 2, 3}, new short[]{2, 3, 4});
                            }
                        });
                    }
                    this.waitForSelection();
                }
            }
        }

        synchronized void triggerSelectionDone() {
            SwdlApp.logHMI.log(100000, 1114355, (Object)this.name);
            this.waitingForSelection = false;
            this.notifyAll();
        }

        synchronized void waitForSelection() {
            SwdlApp.logHMI.log(100000, 1114356, (Object)this.name);
            if (this.waitingForSelection) {
                try {
                    this.wait(10000L);
                }
                catch (InterruptedException interruptedException) {
                    Thread.interrupted();
                }
            }
            if (this.waitingForSelection) {
                SwdlApp.logHMI.log(100000, 1114357, (Object)this.name);
                this.waitingForSelection = false;
            }
        }

        synchronized void triggerVersionInfoRead() {
            SwdlApp.logHMI.log(100000, 1114570, (Object)this.name);
            this.waitingForVersionInfo = false;
            this.notifyAll();
        }

        synchronized void waitForVersionInfo() {
            SwdlApp.logHMI.log(100000, 1114571, (Object)this.name);
            if (this.waitingForVersionInfo) {
                try {
                    this.wait(10000L);
                }
                catch (InterruptedException interruptedException) {
                    Thread.interrupted();
                }
            }
            if (this.waitingForVersionInfo) {
                SwdlApp.logHMI.log(100000, 0x1101CC, (Object)this.name);
                this.waitingForVersionInfo = false;
            }
        }
    }

    public void doGetDevices(int n, String string, boolean bl) {
        SwdlApp.logHMI.log(10000000, 1114359, (long)n);
        super.doGetDevices(n, string, bl);
        this.getDeviceInfoDSIHandler().doGetDevices();
        if (AbstractDeviceInfoManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(500L);
                    CustomerDeviceInfoManager.this.getDeviceInfoDSIHandler().getDevices(new String[]{"MU", "Radio", "CDC", "NAV07_5", "sssTts", "sssRecog"}, new int[]{1, 2, 3, 4, 5, 6});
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
    }

    public void updateInfoFilePath(final String infoFileSource, final String infoFileTarget) {
        SwdlApp.logHMI.log(10000000, 1114578, (Object)infoFileSource, (Object)infoFileTarget);
        if (this.currentDevice != null) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Thread.currentThread().setName(Thread.currentThread().getName() + "CustomerUpdate: DeviceVersionHandler");
                    CustomerDeviceInfoManager.this.currentDevice.setVersionInfo(infoFileSource, infoFileTarget);
                }
            });
        } else {
            SwdlApp.logHMI.log(10000000, 1114579, (Object)infoFileSource, (Object)infoFileTarget);
        }
    }

    public void doGetLanguages() {
    }

    public void updateLanguageList(String[] stringArray, short s, short s2) {
    }

    public void doSelectLanguage(int n) {
    }

    public void updateSelectedLanguage(short s) {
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
                    CustomerDeviceInfoManager.this.getDeviceInfoDSIHandler().getAdditionalInfo(new int[]{1, 2, 3});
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

    public void setTargetVersions(long[] lArray) {
    }

    public void setVersions(long[] lArray) {
    }

    public void doSelectFile(int n) {
    }

    public void updateFileDetails(String string) {
    }

    public void setAdditionalInfo(int[] nArray) {
        SwdlApp.logHMI.log(10000000, 0x11010B, (Object)nArray, (Object)this.currentModule.name);
        if (this.currentModule.select) {
            for (short s = 0; s < nArray.length; s = (short)((short)(s + 1))) {
                switch (nArray[s]) {
                    case 2: {
                        SwdlApp.logHMI.log(10000000, 1114580, (Object)this.currentModule.name, (long)s);
                        this.getDeviceInfoDSIHandler().doToggleSelection(s);
                        return;
                    }
                }
            }
        } else {
            for (short s = 0; s < nArray.length; s = (short)((short)(s + 1))) {
                switch (nArray[s]) {
                    case 1: 
                    case 6: {
                        SwdlApp.logHMI.log(10000000, 1114581, (Object)this.currentModule.name, (long)s);
                        this.getDeviceInfoDSIHandler().doToggleSelection(s);
                        return;
                    }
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

    private class DeviceListHandler
    implements Runnable {
        String[] devices;
        int[] additionalInfo;

        DeviceListHandler(String[] stringArray, int[] nArray) {
            this.devices = stringArray;
            this.additionalInfo = nArray;
        }

        public void run() {
            Thread.currentThread().setName(Thread.currentThread().getName() + "CustomerUpdate: DeviceListHandler");
            SwdlApp.logHMI.log(1000000, 1114573);
            if (CustomerDeviceInfoManager.this.isAccessSelection()) {
                boolean bl = false;
                CustomerDeviceInfoManager.this.currentUpdate = null;
                for (int i = 0; i < this.devices.length; ++i) {
                    DeviceInfo deviceInfo = new DeviceInfo(i, this.devices[i], this.additionalInfo[i]);
                    if (deviceInfo.additionalInfo == 1 || deviceInfo.additionalInfo == 5 || deviceInfo.additionalInfo == 6) {
                        SwdlApp.logHMI.log(1000000, 1114574, (Object)deviceInfo.getDescription(), (Object)deviceInfo.getVersionInfo());
                        deviceInfo.startReadVersionInfo();
                    } else if (deviceInfo.additionalInfo == 2) {
                        SwdlApp.logHMI.log(1000000, "Device: %1 is update to date! Check if it is a customer upate", (Object)deviceInfo.name);
                        deviceInfo.startReadVersionInfo();
                        if (deviceInfo.hasAudiUpdate && CustomerDeviceInfoManager.this.replaceVersions) {
                            SwdlApp.logHMI.log(1000000, "Device: %1: Select it for overwrite!", (Object)deviceInfo.name);
                            deviceInfo.doSelect();
                        } else {
                            SwdlApp.logHMI.log(1000000, "Device: %1: Do not select it for overwrite!", (Object)deviceInfo.name);
                            if (deviceInfo == CustomerDeviceInfoManager.this.currentUpdate) {
                                CustomerDeviceInfoManager.this.currentUpdate = null;
                            }
                        }
                    } else if (deviceInfo.additionalInfo >= 7) {
                        SwdlApp.logHMI.log(1000000, "device: %1 reports an error, do not start any download from this medium", (Object)deviceInfo.name);
                        bl = true;
                    } else {
                        SwdlApp.logHMI.log(1000000, 1114575, (Object)deviceInfo.name);
                    }
                    if (!deviceInfo.hasAudiUpdate) {
                        deviceInfo.doDeselect();
                    }
                }
                if (CustomerDeviceInfoManager.this.currentUpdate != null && !bl) {
                    SwdlApp.logHMI.log(1000000, 0x1101D0, (Object)CustomerDeviceInfoManager.this.currentUpdate.getDescription(), (Object)CustomerDeviceInfoManager.this.currentUpdate.getVersionInfo());
                    CustomerDeviceInfoManager.this.getProgressStateChoice().setValue(2);
                    CustomerDeviceInfoManager.this.getReadingMetaInfoStateChoice().setValue(1);
                    CustomerDeviceInfoManager.this.getReadingMetaInfoStateChoice().setStatus(1);
                    Framework.getStorageManager().setString(new int[]{256, 2, 0}, ((CustomerDeviceInfoManager)CustomerDeviceInfoManager.this).currentUpdate.name);
                    Framework.getStorageManager().setString(new int[]{256, 2, 1}, ((CustomerDeviceInfoManager)CustomerDeviceInfoManager.this).currentUpdate.displayName);
                    Framework.getStorageManager().setString(new int[]{256, 2, 2}, ((CustomerDeviceInfoManager)CustomerDeviceInfoManager.this).currentUpdate.newVersion);
                    Framework.getStorageManager().flush();
                } else {
                    CustomerDeviceInfoManager.this.selectionError(CustomerDeviceInfoManager.this.getI18nText(177111));
                }
            } else if (CustomerDeviceInfoManager.this.isSummarySelection()) {
                boolean bl = false;
                CustomerDeviceInfoManager.this.getSummaryStatusLabel().setText(CustomerDeviceInfoManager.this.getI18nText(177110));
                if (CustomerDeviceInfoManager.this.currentUpdate != null) {
                    for (int i = 0; i < this.devices.length && !bl; ++i) {
                        if (this.devices[i].equals(((CustomerDeviceInfoManager)CustomerDeviceInfoManager.this).currentUpdate.name)) {
                            if (this.additionalInfo[i] == 2 || this.additionalInfo[i] == 4) {
                                CustomerDeviceInfoManager.this.getSummaryStatusLabel().setText(CustomerDeviceInfoManager.this.getI18nText(177109));
                            }
                            bl = true;
                        }
                    }
                } else {
                    String string = Framework.getStorageManager().getString(new int[]{256, 2, 0}, "-");
                    String string2 = Framework.getStorageManager().getString(new int[]{256, 2, 1}, "unknown");
                    String string3 = Framework.getStorageManager().getString(new int[]{256, 2, 2}, "???");
                    if (CustomerDeviceInfoManager.this.getUpdateNameLabel() != null) {
                        CustomerDeviceInfoManager.this.getUpdateNameLabel().setText(string2);
                    }
                    if (CustomerDeviceInfoManager.this.getUpdateVersionLabel() != null) {
                        CustomerDeviceInfoManager.this.getSummaryVersionLabel().setText(string3);
                    }
                    for (int i = 0; i < this.devices.length && !bl; ++i) {
                        if (this.devices[i].equals(string)) {
                            if (this.additionalInfo[i] == 2 || this.additionalInfo[i] == 4) {
                                CustomerDeviceInfoManager.this.getSummaryStatusLabel().setText(CustomerDeviceInfoManager.this.getI18nText(177109));
                            }
                            bl = true;
                        }
                    }
                }
                try {
                    ((CustomerProgressManager)CustomerDeviceInfoManager.this.getSwdlApp().getProgressManager()).showSummary();
                }
                catch (Exception exception) {
                    SwdlApp.logHMI.log(100000, 0x1101D1);
                }
            }
        }
    }
}

