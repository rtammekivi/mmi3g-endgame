// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.swdl.app;

import java.io.IOException;
import java.io.OutputStream;
import java.io.PrintStream;
import java.io.FileOutputStream;
import java.io.File;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.ButtonListener;

public class EngineeringSelectionManager extends AbstractSelectionManager implements ButtonListener, SpellerListener
{
    static final String[] EMPTYSTRINGARRAY;
    SWDLMediumListHandler swdlMediumList;
    SWDLReleaseListHandler swdlReleaseList;
    SWDLIncompDevListHandler swdlIncompDevList;
    SwdlItem root;
    SwdlMedium currentMedium;
    SwdlRelease currentRelease;
    
    EngineeringSelectionManager(final SwdlApp swdlApp) {
        super(swdlApp);
        this.root = null;
        this.currentMedium = null;
        this.currentRelease = null;
        SwdlApp.logHMI.log(10000000, 1114625);
        this.swdlMediumList = new SWDLMediumListHandler(this, this.getMediaList(), true);
        this.swdlReleaseList = new SWDLReleaseListHandler(this, this.getReleaseList());
        this.swdlIncompDevList = new SWDLIncompDevListHandler(this, this.getIncompDevList());
        this.root = new SwdlItem(null, 0, "root");
        this.swdlMediumList.setBase(this.root);
        this.getIgnoreBusyDeviceButton().setButtonListener(this);
        this.getAbortReadMetaInfoButton().setButtonListener(this);
        this.getAbortReadReleaseButton().setButtonListener(this);
        this.getSelectUpdateStandardButton().setButtonListener(this);
        this.getSelectUpdateUserDefinedButton().setButtonListener(this);
        this.getCheckStartDownloadButton().setButtonListener(this);
        this.getStartDownloadButton().setButtonListener(this);
        this.getAbortVersionComparisonButton().setButtonListener(this);
        this.getRestartVersionComparisonButton().setButtonListener(this);
        this.getIpSpeller().setSpellerListener(this);
    }
    
    private LabelModelApp getMediumLabel() {
        return SwdlApp.modelPool.swdlMediumLabel;
    }
    
    private ListModelApp getMediaList() {
        return SwdlApp.modelPool.swdlServerList;
    }
    
    private ChoiceModelApp getSelectMediumStateChoice() {
        return SwdlApp.modelPool.swdlSelectMediumStateChoice;
    }
    
    private LabelModelApp getReleaseLabel() {
        return SwdlApp.modelPool.swdlReleaseLabel;
    }
    
    private ListModelApp getReleaseList() {
        return SwdlApp.modelPool.swdlSelectReleaseList;
    }
    
    private ChoiceModelApp getSelectReleaseStateChoice() {
        return SwdlApp.modelPool.swdlSelectReleaseStateChoice;
    }
    
    private ListModelApp getIncompDevList() {
        return SwdlApp.modelPool.swdlIncompDevList;
    }
    
    private LabelModelApp getVersionUploadResultLabel() {
        return SwdlApp.modelPool.swdlVersionUploadReaultLabel;
    }
    
    ButtonModelApp getRestartVersionComparisonButton() {
        return SwdlApp.modelPool.swdlVersionCompareRestartButton;
    }
    
    private ButtonModelApp getAbortVersionComparisonButton() {
        return SwdlApp.modelPool.swdlStartVersionCompareAbortButton;
    }
    
    private ButtonModelApp getAbortReadMetaInfoButton() {
        return SwdlApp.modelPool.swdlAbortReadMetaInfoButton;
    }
    
    private ButtonModelApp getAbortReadReleaseButton() {
        return SwdlApp.modelPool.swdlAbortReadReleaseButton;
    }
    
    private ButtonModelApp getSelectUpdateStandardButton() {
        return SwdlApp.modelPool.swdlSelectUpdateStandardButton;
    }
    
    private ButtonModelApp getSelectUpdateUserDefinedButton() {
        return SwdlApp.modelPool.swdlSelectUpdateUserDefinedButton;
    }
    
    private ButtonModelApp getCheckStartDownloadButton() {
        return SwdlApp.modelPool.swdlCheckStartDownloadButton;
    }
    
    private ButtonModelApp getStartDownloadButton() {
        return SwdlApp.modelPool.swdlStartDownloadButton;
    }
    
    private ChoiceModelApp getIncompatibleUpdatesChoice() {
        return SwdlApp.modelPool.swdlIncompatibleUpdatesChoice;
    }
    
    private ChoiceModelApp getIncompatibleDevicesChoice() {
        return SwdlApp.modelPool.swdlIncompatibleUpdatesChoice;
    }
    
    private LabelModelApp getInconsistentUpdateErrorLabel() {
        return SwdlApp.modelPool.swdlInconsistentUpdateErrorLabel;
    }
    
    public void updateSourceMediaList(final int[] array) {
        SwdlApp.logHMI.log(1000000, 1114626, array);
        this.swdlMediumList.updateList(array);
    }
    
    public void doSelectSourceMediumIndex(final int n) {
        SwdlApp.logHMI.log(1000000, "EngineeringSelectionManager.doSelectMedium( %1 )", n);
        this.currentMedium = (SwdlMedium)this.swdlMediumList.getEntry(n);
        this.getMediumLabel().setText(this.currentMedium.getExpandedName());
        this.swdlReleaseList.setBase(this.currentMedium);
        this.updateReleaseList(EngineeringSelectionManager.EMPTYSTRINGARRAY, null, 0);
        this.doSelectSourceMediumId(this.currentMedium.getId());
        if (AbstractSelectionManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(2000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().setMedium(10, "'MU XXX'", new String[] { "Zug1", "Zug2", "Zug3" });
                    Utilities.sleep(2000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().setMedium(10, "'meta ab' 'meta cd' 'MU XXX'", new String[] { "Zug1", "Zug2", "Zug3" });
                    Utilities.sleep(2000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().setMedium(9, "MU_NAR", new String[] { "Zug1", "Zug2", "Zug3" });
                    Utilities.sleep(2000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().setMedium(9, "Meta_EU Meta_RdW MU_NAR", new String[] { "Zug1", "Zug2", "Zug3" });
                    Utilities.sleep(5000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().setMedium(1, "Error", new String[] { "Zug1", "Zug2", "Zug3" });
                }
            });
        }
    }
    
    public void updateMediumResult(final String text, final int n) {
        if (n == 0) {
            this.getMessageLabel().setText("waiting");
            this.getSelectMediumStateChoice().setValue(0);
            this.getSelectMediumStateChoice().setStatus(0);
        }
        else if (n < 0) {
            this.getMessageLabel().setText(text);
            this.getSelectMediumStateChoice().setValue(-1);
            this.getSelectMediumStateChoice().setStatus(1);
        }
        else {
            this.getMessageLabel().setText("ok");
            this.getSelectMediumStateChoice().setValue(1);
            this.getSelectMediumStateChoice().setStatus(1);
        }
    }
    
    public void updateReleaseList(final String[] array, final String s, final int n) {
        SwdlApp.logHMI.log(1000000, 1114628, array, s, n);
        if (n > 0) {
            this.swdlReleaseList.updateList(array);
        }
        this.updateMediumResult(s, n);
    }
    
    public void doSelectRelease(final int n) {
        SwdlApp.logHMI.log(1000000, 1114629, n);
        this.currentRelease = (SwdlRelease)this.swdlReleaseList.getEntry(n);
        this.getReleaseLabel().setText(this.currentRelease.getExpandedName());
        this.updateReleaseResult(null, 0);
        this.getSelectionDSIHandler().doSetRelease(this.currentRelease.getId());
        if (AbstractSelectionManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(2000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().setRelease(7, "Meta_EU Meta_JP MU_NAR");
                    Utilities.sleep(2000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().setRelease(9, "'Meta_EU' 'MU_RdW'");
                    Utilities.sleep(5000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().setRelease(1, "Ok");
                }
            });
        }
    }
    
    public void updateReleaseResult(final String text, final int n) {
        SwdlApp.logHMI.log(1000000, 1114630, text, n);
        if (n == 0) {
            this.getMessageLabel().setText("waiting");
            this.getSelectReleaseStateChoice().setValue(0);
            this.getSelectReleaseStateChoice().setStatus(0);
        }
        else if (n < 0) {
            this.getMessageLabel().setText(text);
            this.getSelectReleaseStateChoice().setValue(-1);
            this.getSelectReleaseStateChoice().setStatus(1);
        }
        else {
            this.getMessageLabel().setText("ok");
            this.getSelectReleaseStateChoice().setValue(1);
            this.getSelectReleaseStateChoice().setStatus(1);
            this.getUserDefinedChoice().setValue(0);
            this.getSelectionDSIHandler().doGetUserDefindeAllowed();
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable() {
                    public void run() {
                        Utilities.sleep(200L);
                        EngineeringSelectionManager.this.getSelectionDSIHandler().getUserDefinedAllowed(EngineeringSelectionManager.this.currentRelease.getId() < 2);
                    }
                });
            }
        }
    }
    
    public void updateConsistency(final int n) {
        SwdlApp.logHMI.log(1000000, 1114500, n);
        if (n == 1) {
            this.getIncompatibleUpdatesChoice().setValue(0);
            this.getSelectionDSIHandler().doGetIncompatibleDevices();
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable() {
                    public void run() {
                        Utilities.sleep(100L);
                        EngineeringSelectionManager.this.getSelectionDSIHandler().getIncompatibleDevices(new String[0], new String[0]);
                    }
                });
            }
        }
        else {
            final String consistencyMessage = this.getSelectionDSIHandler().getConsistencyMessage(n);
            if (consistencyMessage != null) {
                this.getInconsistentUpdateErrorLabel().setText(consistencyMessage);
            }
            else {
                this.getInconsistentUpdateErrorLabel().setText("Unexpected Result from consistency check!");
                SwdlApp.logMain.log(100000, 1114631, n);
            }
            this.getIncompatibleUpdatesChoice().setValue(2);
            SwdlApp.logMain.log(1000000, 1114632);
            this.getCheckStartDownloadButton().fireEvent(0);
        }
    }
    
    public void updateConsistency(final int n, final boolean b, final String s, final int n2) {
        SwdlApp.logDSI.log(10000000, 1114502, Integer.toString(n), "" + b, s + " " + n2);
        if (b) {
            this.getIncompatibleUpdatesChoice().setValue(0);
            this.getSelectionDSIHandler().doGetIncompatibleDevices();
            if (AbstractSelectionManager.SIMULATE) {
                ATIPThreadPool.getDefault().execute(new Runnable() {
                    public void run() {
                        Utilities.sleep(100L);
                        EngineeringSelectionManager.this.getSelectionDSIHandler().getIncompatibleDevices(new String[0], new String[0]);
                    }
                });
            }
        }
        else {
            final String consistencyMessage = this.getSelectionDSIHandler().getConsistencyMessage(n);
            if (consistencyMessage != null) {
                this.getInconsistentUpdateErrorLabel().setText(consistencyMessage);
            }
            else {
                this.getInconsistentUpdateErrorLabel().setText("Unexpected Result from consistency check!");
                SwdlApp.logMain.log(100000, 1114631, n);
            }
            this.getIncompatibleUpdatesChoice().setValue(2);
            SwdlApp.logMain.log(1000000, 1114632);
            this.getCheckStartDownloadButton().fireEvent(0);
        }
    }
    
    public void updateIncompatibleDevices(final String[] array, final String[] array2) {
        if (array == null || array.length == 0) {
            this.getIncompatibleDevicesChoice().setValue(0);
        }
        else {
            this.getIncompatibleDevicesChoice().setValue(1);
        }
        this.swdlIncompDevList.updateList(array, array2);
        SwdlApp.logHMI.log(1000000, 1114632);
        this.getCheckStartDownloadButton().fireEvent(0);
    }
    
    public void doStartVersionUpload() {
        SwdlApp.logHMI.log(1000000, 1114633);
        this.getSelectionDSIHandler().doStartVersionUpload();
        this.getVersionUploadResultLabel().setText(this.getI18nText(177155));
        if (AbstractSelectionManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(20000L);
                    EngineeringSelectionManager.this.getSelectionDSIHandler().startVersionUpload(true);
                }
            });
        }
    }
    
    public void versionUploadDone(final boolean b) {
        SwdlApp.logHMI.log(1000000, 1114634, b);
        this.getAbortVersionComparisonButton().fireEvent(0);
        if (b) {
            this.getVersionUploadResultLabel().setText(this.getI18nText(177156));
        }
        else {
            this.getVersionUploadResultLabel().setText(this.getI18nText(177157));
        }
    }
    
    void rebootAfterUpload() {
        SwdlApp.logHMI.log(1000000, 1114635);
        this.getSelectionDSIHandler().endVersionUpload();
        this.getProgressDSIHandler().updateTriggerPanel(1, 1);
    }
    
    public void keyPressed(final int n) {
    }
    
    public void keyReleased(final int n) {
    }
    
    public void keyTyped(final int n) {
        SwdlApp.logHMI.log(1000000, 1114636, n);
        switch (n) {
            case 170066: {
                this.getIgnoreBusyDeviceButton().fireEvent(0);
                break;
            }
            case 170053: {
                this.getAbortReadReleaseButton().fireEvent(0);
                break;
            }
            case 170052: {
                this.getAbortReadMetaInfoButton().fireEvent(0);
                break;
            }
            case 170120: {
                this.doSetInstallationType(true);
                this.getDeviceInfoManager().doGetDevices(1, null, true);
                this.getSelectUpdateStandardButton().fireEvent(0);
                break;
            }
            case 170121: {
                this.doSetInstallationType(false);
                this.getDeviceInfoManager().doGetDevices(1, null, true);
                this.getSelectUpdateUserDefinedButton().fireEvent(0);
                break;
            }
            case 170057: {
                this.doCheckStartDownload();
                break;
            }
            case 170132: {
                this.getProgressDSIHandler().startPanelNotification();
                this.getSelectionDSIHandler().startDownload();
                if (AbstractSelectionManager.SIMULATE) {
                    try {
                        new File("/HBpersistence/SWDL/").mkdirs();
                        final File file = new File("/HBpersistence/SWDL/update.txt");
                        file.createNewFile();
                        final PrintStream printStream = new PrintStream(new FileOutputStream(file));
                        printStream.print("MetafileCRC = skip\nUse DSIv2 = true\nSource = CD\nPath = /\nReleasePath =\n");
                        printStream.close();
                    }
                    catch (final IOException ex) {
                        SwdlApp.logHMI.log(1000000, 1114637, ex);
                    }
                    ATIPThreadPool.getDefault().execute(new Runnable() {
                        public void run() {
                            EngineeringSelectionManager.this.getProgressDSIHandler().updateTriggerPanel(1, 1);
                            Utilities.sleep(5000L);
                            SwdlApp.logHMI.log(1000000, "Shutdown now!");
                            System.exit(0);
                        }
                    });
                    break;
                }
                break;
            }
            case 170134: {
                this.getProgressDSIHandler().updateTriggerPanel(1, 1);
                this.getSelectionDSIHandler().abortVersionUpload();
                if (AbstractSelectionManager.SIMULATE) {
                    ATIPThreadPool.getDefault().execute(new Runnable() {
                        public void run() {
                            Utilities.sleep(5000L);
                            System.exit(0);
                        }
                    });
                    break;
                }
                break;
            }
            case 170147: {
                this.getRestartVersionComparisonButton().fireEvent(0);
                this.rebootAfterUpload();
                if (AbstractSelectionManager.SIMULATE) {
                    ATIPThreadPool.getDefault().execute(new Runnable() {
                        public void run() {
                            Utilities.sleep(5000L);
                            System.exit(0);
                        }
                    });
                    break;
                }
                break;
            }
            case 170071: {
                this.getSelectionDSIHandler().doStoreNfsIpAddress(this.getIpSpeller().getText());
                this.getIpSpeller().fireEvent(0);
                break;
            }
            default: {
                SwdlApp.logHMI.log(10000000, 1114293, n);
                break;
            }
        }
    }
    
    public void textChanged(final int n, final String s) {
    }
    
    public void commandPressed(final int n, final int n2) {
    }
    
    static {
        EMPTYSTRINGARRAY = new String[0];
    }
}
