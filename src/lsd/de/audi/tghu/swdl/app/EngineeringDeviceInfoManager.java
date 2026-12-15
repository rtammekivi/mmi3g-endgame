// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.model.ButtonListener;

public class EngineeringDeviceInfoManager extends AbstractDeviceInfoManager implements ButtonListener
{
    static final String[] EMPTYSTRINGARRAY;
    static final int[] EMPTYINTARRAY;
    SWDLDeviceListHandler swdlDeviceList;
    SWDLModuleListHandler swdlModuleList;
    SWDLFileListHandler swdlFileList;
    SWDLLanguageListHandler swdlLanguageList;
    SwdlDevice currentDevice;
    SwdlModule currentModule;
    SwdlLanguage currentLanguage;
    SwdlFile currentFile;
    SwdlItem deviceRoot;
    
    public EngineeringDeviceInfoManager(final SwdlApp swdlApp) {
        super(swdlApp);
        this.swdlDeviceList = new SWDLDeviceListHandler(this, this.getDeviceList());
        this.swdlModuleList = new SWDLModuleListHandler(this, this.getModuleList());
        this.swdlFileList = new SWDLFileListHandler(this, this.getFileList());
        this.swdlLanguageList = new SWDLLanguageListHandler(this, this.getLanguageList());
        this.getSelectLanguageButton().setButtonListener(this);
        this.getShowErrorsButton().setButtonListener(this);
        this.deviceRoot = new SwdlItem(null, 0, "deviceRoot");
        this.swdlDeviceList.setBase(this.deviceRoot);
    }
    
    private LabelModelApp getDeviceListLabel() {
        return SwdlApp.modelPool.swdlDeviceListLabel;
    }
    
    private LabelModelApp getDeviceLabel() {
        return SwdlApp.modelPool.swdlCompLabel;
    }
    
    private LabelModelApp getModuleLabel() {
        return SwdlApp.modelPool.swdlModuleLabel;
    }
    
    private LabelModelApp getFileDetailsLabel() {
        return SwdlApp.modelPool.swdlSummaryModErrorVersionLabel;
    }
    
    private LabelModelApp getSelectedLanguageUpdateLabel() {
        return SwdlApp.modelPool.swdlSelectedLanguageUpdateLabel;
    }
    
    private LabelModelApp getUpdatedDeviceLabel() {
        return SwdlApp.modelPool.swdlUpdatedDeviceLabel;
    }
    
    private ListModelApp getDeviceList() {
        return SwdlApp.modelPool.swdlSelectCompList;
    }
    
    private ListModelApp getModuleList() {
        return SwdlApp.modelPool.swdlSelectModuleList;
    }
    
    private ListModelApp getFileList() {
        return SwdlApp.modelPool.swdlSelectAppBlList;
    }
    
    private ListModelApp getLanguageList() {
        return SwdlApp.modelPool.swdlSelectLanguageList;
    }
    
    private LabelModelApp getDeviceErrorsLabel() {
        return SwdlApp.modelPool.swdlDeviceErrorsLabel;
    }
    
    private ButtonModelApp getSelectLanguageButton() {
        return SwdlApp.modelPool.swdlSelectLanguageButton;
    }
    
    private ButtonModelApp getShowErrorsButton() {
        return SwdlApp.modelPool.swdlShowErrorsButton;
    }
    
    private ChoiceModelApp getNoExclusiveBoloUpdateChoice() {
        return SwdlApp.modelPool.swdlNoExclusiveBoloUpdateChoice;
    }
    
    private ButtonModelApp getCheckStartDownloadButton() {
        return SwdlApp.modelPool.swdlCheckStartDownloadButton;
    }
    
    private ChoiceModelApp getSummmaryOkChoice() {
        return SwdlApp.modelPool.swdlSummaryOkChoice;
    }
    
    private String getLabelForAccessType(final int n, final String s) {
        if (s != null) {
            return s;
        }
        switch (n) {
            case 1: {
                return this.getI18nText(177136);
            }
            case 2: {
                return this.getI18nText(177146);
            }
            case 3: {
                return this.getI18nText(177147);
            }
            case 4: {
                return this.getI18nText(177148);
            }
            default: {
                return this.getI18nText(177149);
            }
        }
    }
    
    public void doGetDevices(final int n, final String s, final boolean b) {
        SwdlApp.logMain.log(10000000, 1114277, s, b ? "true" : "false", n);
        super.doGetDevices(n, s, b);
        this.getDeviceListLabel().setText(this.getLabelForAccessType(n, s));
        this.getUpdatedDeviceLabel().setText("");
        if (b) {
            SwdlApp.logMain.log(10000000, 1114278);
            this.swdlDeviceList.reset();
            this.swdlLanguageList.reset();
            this.swdlModuleList.reset();
            this.swdlFileList.reset();
            this.updateDeviceList(EngineeringDeviceInfoManager.EMPTYSTRINGARRAY, EngineeringDeviceInfoManager.EMPTYINTARRAY);
        }
        this.getDeviceInfoDSIHandler().doGetDevices();
        if (AbstractDeviceInfoManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(500L);
                    EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getDevices(new String[] { "MU", "Radio", "CDC", "NAV07_5", "Amp", "DAB" }, new int[] { 1, 2, 3, 4, 5, 6 });
                }
            });
        }
    }
    
    private boolean isUpdateNeeded(final int n) {
        return n == 1 || n == 5 || n == 6;
    }
    
    private boolean isRetryNeeded(final int n) {
        return n == 3;
    }
    
    public void updateDeviceList(final String[] array, final int[] array2) {
        this.swdlDeviceList.updateList(array, array2);
        SwdlApp.logMain.log(100000, 1114279);
        boolean b = false;
        boolean b2 = false;
        for (int i = 0; i < array2.length; ++i) {
            b |= this.isUpdateNeeded(array2[i]);
            b2 |= this.isRetryNeeded(array2[i]);
        }
        if (b) {
            SwdlApp.logMain.log(100000, 1114280);
            this.getCheckStartDownloadButton().setStatus(1);
        }
        else {
            SwdlApp.logMain.log(100000, 1114281);
            this.getCheckStartDownloadButton().setStatus(0);
        }
        if (b2) {
            SwdlApp.logMain.log(100000, 1114282);
            this.getSummmaryOkChoice().setValue(0);
        }
        else {
            SwdlApp.logMain.log(100000, 1114283);
            this.getSummmaryOkChoice().setValue(1);
        }
        if (this.getAccessType() == 2 && this.getSwdlApp().getProgressManager() instanceof EngineeringProgressManager) {
            ((EngineeringProgressManager)this.getSwdlApp().getProgressManager()).summaryReady(array2);
        }
    }
    
    public void doSelectDevice(final int n) {
        this.currentDevice = (SwdlDevice)this.swdlDeviceList.getEntry(n);
        this.currentLanguage = null;
        this.currentModule = null;
        this.currentFile = null;
        this.getDeviceLabel().setText(this.currentDevice.getExpandedName());
        this.swdlModuleList.setBase(this.currentDevice);
        this.swdlLanguageList.setBase(this.currentDevice);
        this.updateModuleList(new String[0], new int[0], new short[0]);
        this.getDeviceInfoDSIHandler().doSetDevice((short)this.currentDevice.getId());
        this.getDeviceInfoDSIHandler().doGetLanguages();
        if (this.getAccessType() != 1) {
            this.getDeviceInfoDSIHandler().doGetModules();
            if (AbstractDeviceInfoManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable() {
                    public void run() {
                        Utilities.sleep(500L);
                        EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getModules(new String[] { "AMP", "AM/FM", "DAB", "X", "Y", "Z", "Mod_7", "Mod_8", "Mod_9", "Mod_10", "Mod_11", "Mod_12", "Mod_13", "Mod_14", "Mod_15", "Mod_16" }, new int[] { 1, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }, new short[] { 2, 3, 4, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 });
                    }
                });
            }
        }
    }
    
    public void doGetLanguages() {
        this.updateLanguageList(EngineeringDeviceInfoManager.EMPTYSTRINGARRAY, (short)(-1), (short)(-1));
        this.getDeviceInfoDSIHandler().doGetLanguages();
        if (AbstractDeviceInfoManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(500L);
                    EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getLanguages(new String[] { "english UK", "deutsch", "chinesisch" }, (short)1, (short)2);
                }
            });
        }
    }
    
    public void displayLanguageInfo(final String text) {
        SwdlApp.logHMI.log(10000000, 1114284, text);
        this.getSelectedLanguageUpdateLabel().setText(text);
    }
    
    public void updateLanguageList(final String[] array, final short n, final short n2) {
        if (this.currentDevice != null) {
            this.currentDevice.updateLanguages(n, n2);
            this.swdlLanguageList.updateList(array);
            this.currentDevice.displayLanguageInfo();
        }
        else {
            SwdlApp.logMain.log(100000, 1114285);
        }
    }
    
    public void doSelectLanguage(final int n) {
        this.currentLanguage = (SwdlLanguage)this.swdlLanguageList.getEntry(n);
        this.getSelectionDSIHandler().doSetTargetLanguage((short)this.currentLanguage.getId());
        if (AbstractDeviceInfoManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(100L);
                    EngineeringDeviceInfoManager.this.getSelectionDSIHandler().setTargetLanguage((short)EngineeringDeviceInfoManager.this.currentLanguage.getId());
                }
            });
        }
    }
    
    public void updateSelectedLanguage(final short n) {
        if (this.currentDevice != null) {
            this.currentDevice.updateLanguages((short)(-1), n);
            this.swdlLanguageList.updateList();
            this.currentDevice.displayLanguageInfo();
        }
    }
    
    public void updateModuleList(final String[] array, final int[] array2, final short[] array3) {
        this.swdlModuleList.updateList(array, array2, array3);
    }
    
    public void doSelectModule(final int n) {
        this.currentModule = (SwdlModule)this.swdlModuleList.getEntry(n);
        this.currentFile = null;
        this.getModuleLabel().setText(this.currentModule.getExpandedName());
        this.swdlFileList.setBase(this.currentModule);
        this.getDeviceInfoDSIHandler().doSetModule((short)this.currentModule.getId());
        this.updateFileList(new String[0]);
        this.getDeviceInfoDSIHandler().queryIsDataModule();
        this.getDeviceInfoDSIHandler().doGetVersions();
        this.getDeviceInfoDSIHandler().doGetTargetVersions();
        this.getDeviceInfoDSIHandler().doGetAdditionalInfo();
        if (AbstractDeviceInfoManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(100L);
                    EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().isDataModule(EngineeringDeviceInfoManager.this.currentModule.getId() > 1);
                    Utilities.sleep(100L);
                    EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getVersions(new long[] { 105L, 2030L, 387389207L });
                    Utilities.sleep(500L);
                    EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getTargetVersions(new long[] { 205L, 2031L, 387389463L });
                    Utilities.sleep(500L);
                    EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getAdditionalInfo(new int[] { 1, 2, 3 });
                }
            });
        }
    }
    
    public void setIsNoExclusiveBoloUpdate(final boolean b) {
        if (this.currentModule != null) {
            this.currentModule.setIsNoExclusiveBoloUpdate(b);
            this.getNoExclusiveBoloUpdateChoice().setValue(b ? 1 : 0);
        }
        else {
            SwdlApp.logMain.log(100000, 1114286);
        }
    }
    
    public void setIsDataModule(final boolean isDataModule) {
        if (this.currentModule != null) {
            this.currentModule.setIsDataModule(isDataModule);
            if (!isDataModule) {
                this.updateFileList(new String[] { this.getI18nText(177151), this.getI18nText(177150) });
                this.getDeviceInfoDSIHandler().queryIsNoExclusiveBoloUpdate();
                if (AbstractDeviceInfoManager.SIMULATE) {
                    ATIPThreadPool.getDefault().execute(new Runnable() {
                        public void run() {
                            Utilities.sleep(200L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().isNoExclusiveBoloUpdate(EngineeringDeviceInfoManager.this.currentModule.getId() == 1);
                        }
                    });
                }
            }
            else if (AbstractDeviceInfoManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable() {
                    public void run() {
                        Utilities.sleep(200L);
                        EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileNames(new String[] { "file1", "file2", "file3" });
                    }
                });
            }
        }
        else {
            SwdlApp.logMain.log(100000, 1114287);
        }
    }
    
    public void updateFileList(final String[] array) {
        this.swdlFileList.updateList(array);
    }
    
    public void doSelectFile(final int n) {
        this.currentFile = (SwdlFile)this.swdlFileList.getEntry(n);
        if (this.isAccessSelection()) {
            if (this.getSelectionDSIHandler().isUserDefinedAllowed()) {
                this.getDeviceInfoDSIHandler().doToggleSelection((short)this.currentFile.getId());
                if (AbstractDeviceInfoManager.SIMULATE) {
                    ATIPThreadPool.getDefault().execute(new Runnable() {
                        public void run() {
                            Utilities.sleep(100L);
                            final SwdlItem[] entries = EngineeringDeviceInfoManager.this.swdlFileList.getEntries();
                            final int[] array = new int[entries.length];
                            for (int i = 0; i < entries.length; ++i) {
                                array[i] = (((SwdlFile)entries[i]).isChecked() ? 1 : 2);
                                if (EngineeringDeviceInfoManager.this.currentFile == entries[i]) {
                                    array[i] = (EngineeringDeviceInfoManager.this.currentFile.isChecked() ? 2 : 1);
                                }
                            }
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getAdditionalInfo(array);
                        }
                    });
                }
            }
        }
        else if (!this.isPreCondition()) {
            this.getDeviceInfoDSIHandler().doGetFileDetails((short)this.currentFile.getId());
            if (AbstractDeviceInfoManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable() {
                    public void run() {
                        while (true) {
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(0, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(1, 1704L, 1800L, 1804L, true, true, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(2, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(3, 1704L, 1800L, 1804L, true, true, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(4, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(5, 1704L, 1800L, 1804L, true, true, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(6, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(7, 1704L, 1800L, 1804L, true, true, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(8, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(9, 1704L, 1800L, 1804L, true, true, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(10, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(11, 1704L, 1800L, 1804L, true, true, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(12, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(13, 1704L, 1800L, 1804L, true, true, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(14, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(15, 1704L, 1800L, 1804L, true, true, "german", "english");
                            Utilities.sleep(3000L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getFileDetails(16, 1704L, 1800L, 1804L, true, false, "german", "english");
                            Utilities.sleep(3000L);
                        }
                    }
                });
            }
        }
    }
    
    public void setTargetVersions(final long[] targetVersions) {
        this.swdlFileList.setTargetVersions(targetVersions);
    }
    
    public void setVersions(final long[] versions) {
        this.swdlFileList.setVersions(versions);
    }
    
    public void updateFileDetails(final String text) {
        SwdlApp.logHMI.log(10000000, 1114288, text);
        this.getFileDetailsLabel().setText(text);
    }
    
    public void setAdditionalInfo(final int[] additionalInfo) {
        this.swdlFileList.setAdditionalInfo(additionalInfo);
    }
    
    public void updateErrors(final String text) {
        SwdlApp.logHMI.log(10000000, 1114289, text);
        this.getDeviceErrorsLabel().setText(text);
    }
    
    public void updateSummary(final String text) {
        final String text2 = this.getUpdatedDeviceLabel().getText();
        if (text2.length() == 0) {
            this.getUpdatedDeviceLabel().setText(text);
        }
        else {
            this.getUpdatedDeviceLabel().setText(text2 + "," + text);
        }
        Framework.getHMIService().fireSMEvent(0, 170030);
    }
    
    public void leaveSummaryChanged() {
        this.getUpdatedDeviceLabel().setText("");
    }
    
    public void keyPressed(final int n) {
        SwdlApp.logHMI.log(100000000, 1114290, n);
    }
    
    public void keyReleased(final int n) {
        SwdlApp.logHMI.log(100000000, 1114291, n);
    }
    
    public void keyTyped(final int n) {
        SwdlApp.logHMI.log(1000000, 1114292, n);
        switch (n) {
            case 170114: {
                this.doGetLanguages();
                this.getSelectLanguageButton().fireEvent(0);
                break;
            }
            case 170131: {
                this.getDeviceInfoDSIHandler().doGetErrors();
                this.getShowErrorsButton().fireEvent(0);
                if (AbstractDeviceInfoManager.SIMULATE) {
                    ATIPThreadPool.getDefault().execute(new Runnable() {
                        public void run() {
                            Utilities.sleep(100L);
                            EngineeringDeviceInfoManager.this.getDeviceInfoDSIHandler().getErrors(new int[] { 1, 2, 3, 4, 5, 6, 7 }, new short[] { 1, 2, 3, 4, 5, 6, 7 });
                        }
                    });
                    break;
                }
                break;
            }
            default: {
                SwdlApp.logHMI.log(10000000, 1114293, n);
                break;
            }
        }
    }
    
    static {
        EMPTYSTRINGARRAY = new String[0];
        EMPTYINTARRAY = new int[0];
    }
}
