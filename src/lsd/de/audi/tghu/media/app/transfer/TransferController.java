/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.transfer;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaConfiguration;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.source.HDDSource;
import de.audi.tghu.media.app.transfer.DSIHandler;
import de.audi.tghu.media.app.transfer.SourceList;
import de.audi.tghu.media.app.transfer.TransferList;
import org.dsi.ifc.mediarecorder.DSIMediaRecorder;

public class TransferController {
    private static final boolean TRANSFER_ENABLED = System.getProperty("media.transfer", "enabled").equalsIgnoreCase("enabled");
    public static final int TM_IMPORT = 1;
    public static final int TM_DELETE = 2;
    public static final int TS_IDLE = 0;
    public static final int TS_RUNNING = 1;
    public static final int TS_SUCCESS = 2;
    public static final int TS_ABORT = 3;
    public static final int TS_UNEXPECTED_ABORT = 4;
    public static final int TS_ERROR = 5;
    public static final int TEC_NONE = -1;
    public static final int TEC_UNDEFINED = 0;
    public static final int TEC_SHUTDOWN = 1;
    public static final int TEC_DATABASE = 2;
    public static final int TEC_OUT_OF_MEMORY = 3;
    public static final int TEC_FILE_ERROR = 4;
    public static final int TEC_PLAYBACK = 5;
    public static final int SEC_NONE = -1;
    public static final int SEC_UNDEFINED = 0;
    public static final int SEC_HDD_NO_SPACE = 1;
    public static final int SEC_DB_NO_SPACE = 2;
    public static final int SEC_FAILED = 3;
    final MediaPlayer mediaPlayer;
    final Logger logger;
    final MediaModelBank modelBank;
    final MediaConfiguration configuration;
    private final ModelListener modelListener = new ModelListener();
    final DSIHandler dsiHandler;
    final SourceList srcList;
    final TransferList transList;
    private boolean hmiVisible = false;
    private int importPopup = -1;
    private int deletionPopup = -1;
    private int mode = 1;
    private boolean started = false;
    private int lastImportStatus = 0;
    private boolean ripping = false;
    private int lastDeletionStatus = 0;

    public TransferController(MediaPlayer mediaPlayer) {
        this.mediaPlayer = mediaPlayer;
        this.logger = mediaPlayer.getLogger();
        this.modelBank = mediaPlayer.getModelBank();
        this.configuration = mediaPlayer.getConfiguration();
        this.dsiHandler = new DSIHandler(this);
        this.srcList = new SourceList(this);
        this.transList = new TransferList(this);
        this.initModels();
    }

    private void initModels() {
        this.modelBank.transferDeleteButton.setButtonListener(this.modelListener);
        this.modelBank.transferDeleteButton.setStatus(1);
        this.modelBank.transferFilenameLabel.setText("");
        this.modelBank.transferAbortButton.setButtonListener(this.modelListener);
        this.modelBank.importAbortButton.setButtonListener(this.modelListener);
        this.modelBank.deletionAbortButton.setButtonListener(this.modelListener);
        this.modelBank.startDeletionButton.setButtonListener(this.modelListener);
        this.modelBank.importErrorChoice.setValue(0);
        this.modelBank.deletionErrorChoice.setValue(0);
        this.modelBank.importFileNameLabel.setText("");
        this.modelBank.deleteFilenameLabel.setText("");
        this.modelBank.importSelectionAbortedChoice.setValue(0);
        this.modelBank.transferHDDSpaceLabel.setText("");
        this.modelBank.transferHddSpaceChoice.setValue(0);
    }

    public synchronized void start() {
        if (TRANSFER_ENABLED && !this.started) {
            this.mediaPlayer.getDSIServiceManager().registerDSIListener((org.dsi.ifc.mediarecorder.DSIMediaRecorderListener.class).getName(), 0, this.dsiHandler.dsiListener);
            ATIPServices.getJDSIAdmin().startDSIService((org.dsi.ifc.mediarecorder.DSIMediaRecorder.class).getName(), 0);
            this.started = true;
        }
    }

    public boolean registerDSI(DSIMediaRecorder dSIMediaRecorder) {
        return this.dsiHandler.registerDSI(dSIMediaRecorder);
    }

    public void setHMIVisible(boolean bl) {
        this.hmiVisible = bl;
        this.showImportPopup();
        this.showDeletionPopup();
    }

    public void unregisterDSI(DSIMediaRecorder dSIMediaRecorder) {
        this.dsiHandler.unregisterDSI(dSIMediaRecorder);
    }

    public boolean changeToParentFolder() {
        if (!this.dsiHandler.isRootFolderActive()) {
            this.transList.setPreviousSubfolderComparator();
            return this.dsiHandler.changeToParentFolder();
        }
        return true;
    }

    public void importSelectionStarted() {
        this.modelBank.importSelectionAbortedChoice.setValue(0);
    }

    public void importSelectionAborted() {
        this.modelBank.importSelectionAbortedChoice.setValue(1);
        if (this.mode == 1) {
            this.dsiHandler.resetSelection();
        }
    }

    public void deleteSelectionStarted() {
    }

    public void deleteSelectionAborted() {
        if (this.mode == 2 && this.modelBank.deleteRunningChoice.getValue() == 0) {
            this.dsiHandler.resetSelection();
        }
    }

    public void setTrackDisplayMode(int n) {
        this.transList.setTrackDisplayMode(n);
    }

    void setTransferMode(int n, boolean bl) {
        this.mode = n;
        switch (n) {
            case 1: {
                this.deleteSelectionAborted();
                this.setImportProgress(0);
                this.ripping = bl;
                break;
            }
            case 2: {
                this.importSelectionAborted();
                this.setDeletionProgress(0);
                break;
            }
            default: {
                throw new IllegalArgumentException("Invalid Media transfer mode m" + n);
            }
        }
        this.dsiHandler.resetSelection();
        this.transList.transferModeChanged(this.mode);
    }

    int getTransferMode() {
        return this.mode;
    }

    boolean isTransferRunning() {
        return this.isImportRunning() || this.isDeletionRunning();
    }

    boolean isImportRunning() {
        return this.modelBank.importRunningChoice.getValue() == 1;
    }

    void setImportStatus(int n, String string, String string2, int n2) {
        if (this.logger.main.getCurrentLogThreshold() == 100000000) {
            this.logger.main.log(100000000, 132023, (Object)(string + ", " + string2), (long)n, (long)n2);
        }
        int n3 = 0;
        boolean bl = false;
        switch (n) {
            case 1: 
            case 2: {
                n3 = 1;
                break;
            }
            case 0: {
                if (this.lastImportStatus == 2) {
                    this.importPopup = 20006;
                }
                bl = true;
                n3 = 0;
                break;
            }
            case 3: {
                if (this.lastImportStatus == 0) {
                    return;
                }
                n3 = 0;
                bl = true;
                break;
            }
            case 4: {
                if (this.lastImportStatus == 0) {
                    return;
                }
                this.importPopup = 20005;
                bl = true;
                n3 = 0;
                break;
            }
            case 5: {
                if (n2 == 1) {
                    n2 = -1;
                    this.importPopup = 20005;
                    bl = true;
                    n3 = 0;
                    break;
                }
                this.importPopup = 20004;
                n3 = 1;
                break;
            }
            default: {
                this.importPopup = 20004;
                n3 = 1;
            }
        }
        this.modelBank.transferRunningChoice.setValue(n3);
        this.modelBank.importRunningChoice.setValue(n3);
        if (n2 > -1) {
            this.modelBank.importErrorChoice.setValue(n2);
        } else {
            this.modelBank.importErrorChoice.setValue(0);
        }
        if (this.hmiVisible) {
            this.showImportPopup();
        }
        if (bl) {
            string = "";
            string2 = "";
            this.logger.sm.log(1000000, 132024);
            ATIPServices.getHMIService().fireSMEvent(0, 20100);
        }
        this.lastImportStatus = n;
        if (this.ripping && string2 != null && string2.length() > 0) {
            this.modelBank.transferFilenameLabel.setText(string2);
            this.modelBank.importFileNameLabel.setText(string2);
        } else if (string != null) {
            this.modelBank.transferFilenameLabel.setText(string);
            this.modelBank.importFileNameLabel.setText(string);
        } else {
            this.modelBank.transferFilenameLabel.setText("");
            this.modelBank.importFileNameLabel.setText("");
        }
    }

    void setImportProgress(int n) {
        this.modelBank.importProgressChoice.setValue(n);
        this.modelBank.importProgressLabel.setText(String.valueOf(n) + "%");
    }

    boolean isDeletionRunning() {
        return this.modelBank.deletionRunningChoice.getValue() == 1;
    }

    void setDeletionStatus(int n, String string, String string2, int n2) {
        if (this.logger.main.getCurrentLogThreshold() == 100000000) {
            this.logger.main.log(100000000, 132025, (Object)(string + ", " + string2), (long)n, (long)n2);
        }
        int n3 = 0;
        boolean bl = false;
        switch (n) {
            case 1: 
            case 2: {
                n3 = 1;
                break;
            }
            case 0: {
                if (this.lastDeletionStatus == 2) {
                    // empty if block
                }
                bl = true;
                n3 = 0;
                break;
            }
            case 3: {
                if (this.lastDeletionStatus == 0) {
                    return;
                }
                n3 = 0;
                bl = true;
                break;
            }
            case 4: {
                if (this.lastDeletionStatus == 0) {
                    return;
                }
                n3 = 0;
                bl = true;
                break;
            }
            case 5: {
                n3 = 1;
                break;
            }
            default: {
                n3 = 0;
                bl = true;
            }
        }
        this.modelBank.deleteRunningChoice.setValue(n3);
        this.modelBank.deletionRunningChoice.setValue(n3);
        if (n2 > -1) {
            this.modelBank.deletionErrorChoice.setValue(n2);
        } else {
            this.modelBank.deletionErrorChoice.setValue(0);
        }
        if (this.hmiVisible) {
            this.showDeletionPopup();
        }
        if (bl) {
            string = "";
            string2 = "";
            HDDSource hDDSource = (HDDSource)this.mediaPlayer.sourceCtrl.getSource(6);
            if (hDDSource != null) {
                hDDSource.deletionFinished();
            }
            this.logger.sm.log(1000000, 132026);
            ATIPServices.getHMIService().fireSMEvent(0, 20102);
        }
        this.lastDeletionStatus = n;
        if (string2 != null && string2.length() > 0) {
            this.modelBank.deleteFilenameLabel.setText(string2);
        } else if (string != null) {
            this.modelBank.deleteFilenameLabel.setText(string);
        } else {
            this.modelBank.deleteFilenameLabel.setText("");
        }
    }

    void setDeletionProgress(int n) {
        this.modelBank.deletionProgressChoice.setValue(n);
        this.modelBank.deletionProgressLabel.setText(String.valueOf(n) + "%");
    }

    void updateFreeMemory(long l) {
        long l2 = l / 0x100000L;
        this.modelBank.transferHDDSpaceLabel.setText(String.valueOf(l2) + " MB");
        if (l2 < 1000L) {
            this.modelBank.transferHddSpaceChoice.setValue(1);
        } else {
            this.modelBank.transferHddSpaceChoice.setValue(0);
        }
    }

    private void showImportPopup() {
        if (this.importPopup >= 0) {
            ATIPServices.getHMIService().showPopup(this.importPopup);
            if (this.importPopup == 20006) {
                ATIPServices.getHMIService().removePopup(20005);
                ATIPServices.getHMIService().removePopup(20004);
            }
            this.importPopup = -1;
        }
    }

    private void showDeletionPopup() {
        if (this.deletionPopup >= 0) {
            ATIPServices.getHMIService().showPopup(this.deletionPopup);
            this.deletionPopup = -1;
        }
    }

    private class ModelListener
    implements ButtonListener {
        private ModelListener() {
        }

        public void keyPressed(int n) {
            TransferController.this.logger.hmi.log(10000000, 132027, (long)n);
            switch (n) {
                case 20049: 
                case 20111: 
                case 20170: 
                case 20176: 
                case 20353: {
                    break;
                }
                default: {
                    TransferController.this.logger.hmi.log(100000, 132028, (long)n);
                }
            }
        }

        public void keyTyped(int n) {
            TransferController.this.logger.hmi.log(10000000, 132029, (long)n);
            switch (n) {
                case 20353: {
                    TransferController.this.logger.hmi.log(10000000, 132030, (long)n);
                    if (TransferController.this.modelBank.deletionRunningChoice.getValue() == 0) {
                        TransferController.this.logger.hmi.log(10000000, 132031);
                        ((ListModelGUI)((Object)TransferController.this.modelBank.deleteSourceList)).itemSelected(0, 0);
                        break;
                    }
                    TransferController.this.logger.sm.log(1000000, "[TransCtrl] trigger event of delete button");
                    TransferController.this.modelBank.transferDeleteButton.fireEvent(0);
                    break;
                }
                case 20111: 
                case 20176: {
                    TransferController.this.logger.hmi.log(10000000, 132033, (long)n);
                    if (TransferController.this.dsiHandler.abortImport()) {
                        TransferController.this.logger.sm.log(1000000, 132034);
                        TransferController.this.modelBank.transferAbortButton.fireEvent(0);
                        TransferController.this.modelBank.importAbortButton.fireEvent(0);
                    }
                    break;
                }
                case 20049: {
                    TransferController.this.logger.hmi.log(10000000, 132035, (long)n);
                    if (TransferController.this.dsiHandler.abortDeletion()) {
                        TransferController.this.logger.sm.log(1000000, 132036);
                        TransferController.this.modelBank.deletionAbortButton.fireEvent(0);
                    }
                    break;
                }
                case 20170: {
                    TransferController.this.dsiHandler.startTransfer();
                    TransferController.this.logger.sm.log(1000000, 132037);
                    TransferController.this.modelBank.startDeletionButton.fireEvent(0);
                    break;
                }
                default: {
                    TransferController.this.logger.hmi.log(100000, 132038, (long)n);
                }
            }
        }

        public void keyReleased(int n) {
            TransferController.this.logger.hmi.log(10000000, 132039, (long)n);
            switch (n) {
                case 20049: 
                case 20111: 
                case 20170: 
                case 20176: 
                case 20353: {
                    break;
                }
                default: {
                    TransferController.this.logger.hmi.log(100000, 132040, (long)n);
                }
            }
        }
    }
}

