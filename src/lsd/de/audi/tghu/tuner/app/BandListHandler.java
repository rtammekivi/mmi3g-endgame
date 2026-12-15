/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerActionProxyImpl;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.ifc.IAMFMTuner;
import de.audi.tghu.tuner.ifc.IDABTuner;
import de.audi.tghu.tuner.ifc.ISDARSTuner;
import de.audi.tghu.tuner.ifc.ITunerAMFMGUIHandler;
import org.dsi.ifc.amfmtuner.WavebandInfo;

public class BandListHandler
extends AbstractListHandler {
    public static final int DISPLAY_OFF = 8;
    private int dabIndex;
    private int drmIndex;
    private int fmIndex;
    private int lwIndex;
    private int mwIndex;
    private int sdarsIndex;
    private int swIndex;
    private WavebandInfo[] wavebandInfos = new WavebandInfo[0];
    public static boolean mwAutostoreDone = false;
    public static boolean lwAutostoreDone = false;

    public BandListHandler() {
        AbstractTuner.getModelPool().bandSelectList.setMaxColumns(2);
        AbstractTuner.getModelPool().bandSelectList.setMaxRows(7);
    }

    public void setAvailableWaveBands(final WavebandInfo[] wavebandInfos) {
        AbstractTuner.logTunerMain.log(10000000, 65537);
        this.wavebandInfos = wavebandInfos;
        this.removeFromBandList(2);
        this.removeFromBandList(3);
        for (int i = 0; i < wavebandInfos.length; ++i) {
            switch (wavebandInfos[i].waveband) {
                case 1: {
                    if (AMFMTuner.getActiveStationFM().frequency < wavebandInfos[i].lowerLimit) {
                        AMFMTuner.getActiveStationFM().frequency = wavebandInfos[i].lowerLimit;
                    }
                    else if (AMFMTuner.getActiveStationFM().frequency > wavebandInfos[i].upperLimit) {
                        AMFMTuner.getActiveStationFM().frequency = wavebandInfos[i].lowerLimit;
                    }
                    final long n = AMFMTuner.getActiveStationFM().frequency - wavebandInfos[i].lowerLimit;
                    if (wavebandInfos[i].stepWidth != 0L && n % wavebandInfos[i].stepWidth != 0L) {
                        AbstractTuner.logTunerAmFmDSI.log(1000000, "[BandListHandler#setAvailableWaveBands] last FM station changed from %1 to %2", AMFMTuner.getActiveStationFM().frequency, wavebandInfos[i].lowerLimit);
                        AMFMTuner.getActiveStationFM().frequency = wavebandInfos[i].lowerLimit;
                        break;
                    }
                    break;
                }
                case 3: {
                    if (wavebandInfos[i].lowerLimit != 0L && wavebandInfos[i].upperLimit != 0L) {
                        AbstractTuner.getBandState().addToBandList(2);
                    }
                    if (AMFMTuner.getActiveStationMW().frequency < wavebandInfos[i].lowerLimit) {
                        AMFMTuner.getActiveStationMW().frequency = wavebandInfos[i].lowerLimit;
                    }
                    else if (AMFMTuner.getActiveStationMW().frequency > wavebandInfos[i].upperLimit) {
                        AMFMTuner.getActiveStationMW().frequency = wavebandInfos[i].lowerLimit;
                    }
                    final long n2 = AMFMTuner.getActiveStationMW().frequency - wavebandInfos[i].lowerLimit;
                    if (wavebandInfos[i].stepWidth != 0L && n2 % wavebandInfos[i].stepWidth != 0L) {
                        AbstractTuner.logTunerAmFmDSI.log(1000000, "[BandListHandler#setAvailableWaveBands] last MW station changed from %1 to %2", AMFMTuner.getActiveStationMW().frequency, wavebandInfos[i].lowerLimit);
                        AMFMTuner.getActiveStationMW().frequency = wavebandInfos[i].lowerLimit;
                        break;
                    }
                    break;
                }
                case 4: {
                    if (wavebandInfos[i].lowerLimit != 0L && wavebandInfos[i].upperLimit != 0L) {
                        AbstractTuner.getBandState().addToBandList(3);
                    }
                    if (AMFMTuner.getActiveStationLW().frequency < wavebandInfos[i].lowerLimit) {
                        AMFMTuner.getActiveStationLW().frequency = wavebandInfos[i].lowerLimit;
                    }
                    else if (AMFMTuner.getActiveStationLW().frequency > wavebandInfos[i].upperLimit) {
                        AMFMTuner.getActiveStationLW().frequency = wavebandInfos[i].lowerLimit;
                    }
                    final long n3 = AMFMTuner.getActiveStationLW().frequency - wavebandInfos[i].lowerLimit;
                    if (wavebandInfos[i].stepWidth != 0L && n3 % wavebandInfos[i].stepWidth != 0L) {
                        AbstractTuner.logTunerAmFmDSI.log(1000000, "[BandListHandler#setAvailableWaveBands] last LW station changed from %1 to %2", AMFMTuner.getActiveStationLW().frequency, wavebandInfos[i].lowerLimit);
                        AMFMTuner.getActiveStationLW().frequency = wavebandInfos[i].lowerLimit;
                        break;
                    }
                    break;
                }
            }
        }
        switch (AMFMTuner.getActiveStation().waveband) {
            case 3: {
                if (AMFMTuner.getActiveStation().frequency < AMFMTuner.getActiveStationMW().frequency) {
                    AMFMTuner.getActiveStation().frequency = AMFMTuner.getActiveStationMW().frequency;
                    break;
                }
                if (AMFMTuner.getActiveStation().frequency > AMFMTuner.getActiveStationMW().frequency) {
                    AMFMTuner.getActiveStation().frequency = AMFMTuner.getActiveStationMW().frequency;
                    break;
                }
                break;
            }
            case 4: {
                if (AMFMTuner.getActiveStation().frequency < AMFMTuner.getActiveStationLW().frequency) {
                    AMFMTuner.getActiveStation().frequency = AMFMTuner.getActiveStationLW().frequency;
                    break;
                }
                if (AMFMTuner.getActiveStation().frequency > AMFMTuner.getActiveStationLW().frequency) {
                    AMFMTuner.getActiveStation().frequency = AMFMTuner.getActiveStationLW().frequency;
                    break;
                }
                break;
            }
            case 1: {
                if (AMFMTuner.getActiveStation().frequency < AMFMTuner.getActiveStationFM().frequency) {
                    AMFMTuner.getActiveStation().frequency = AMFMTuner.getActiveStationFM().frequency;
                    break;
                }
                if (AMFMTuner.getActiveStation().frequency > AMFMTuner.getActiveStationFM().frequency) {
                    AMFMTuner.getActiveStation().frequency = AMFMTuner.getActiveStationFM().frequency;
                    break;
                }
                break;
            }
            default:
        }
    }

    public int getComponentByFrequency(final int n) {
        for (int i = 0; i < this.wavebandInfos.length; ++i) {
            AbstractTuner.logTunerDd.log(100000000, "getComponent by Frequency: %2, %1 ", this.wavebandInfos[i], n);
            switch (this.wavebandInfos[i].waveband) {
                case 1: {
                    if (n >= this.wavebandInfos[i].lowerLimit && n <= this.wavebandInfos[i].upperLimit) {
                        return 1;
                    }
                    break;
                }
                case 3: {
                    if (n >= this.wavebandInfos[i].lowerLimit && n <= this.wavebandInfos[i].upperLimit) {
                        return 2;
                    }
                    break;
                }
                case 4: {
                    if (n >= this.wavebandInfos[i].lowerLimit && n <= this.wavebandInfos[i].upperLimit) {
                        return 3;
                    }
                    break;
                }
            }
        }
        if (n > 60000) {
            return 1;
        }
        return -1;
    }

    public int getIndexByComponent(int n) {
        switch (n) {
            case 1: {
                return this.fmIndex;
            }
            case 2: {
                return this.mwIndex;
            }
            case 4: {
                return this.swIndex;
            }
            case 3: {
                return this.lwIndex;
            }
            case 5: {
                return this.dabIndex;
            }
            case 7: {
                return this.sdarsIndex;
            }
            case 6: {
                return this.drmIndex;
            }
        }
        AbstractTuner.logTunerMain.log(100000, 65538);
        return -1;
    }

    public synchronized void switchBand(int n, boolean bl, boolean bl2, boolean bl3) {
        int n2 = AbstractTuner.getModelPool().bandChoice.getValue();
        IAMFMTuner iAMFMTuner;
        IDABTuner iDABTuner;
        ISDARSTuner iSDARSTuner;
        AbstractTuner.logTunerMain.log(10000000, 65539, (long)n, (long)n2);
        AbstractTuner.getModelPool().tunAutostoreActiveChoice.setValue(0);
        iAMFMTuner = TunerProxyManager.getInstance().getAmFmTuner();
        iDABTuner = TunerProxyManager.getInstance().getDABTuner();
        iSDARSTuner = TunerProxyManager.getInstance().getSDARSTuner();
        AnnouncementHandler.getInstance().abortAnnouncement();
        AppTuner.getInstance().stopActiveActions();
        if (TunerStatus.autostoreActive) {
            TunerProxyManager.getInstance().getAmFmTuner().autostore(false);
            AbstractTuner.getModelPool().storeCompleteChoice.setStatus(1);
            AbstractTuner.getModelPool().storeAbortButton.fireEvent(0);
            AbstractTuner.getModelPool().storeAbortButton.fireEvent(1);
        }
        if (bl2) {
            AbstractTuner.getMemoryState().cancelTuneBlock();
        }
        Utilities.getSysApp().getModelBank().tunerSdarsFunctionWheelChoice.setValue(0);
        if (TunerStatus.bandChangeTriggeredByCombi) {
            AbstractTuner.logTunerHMI.log(1000000, "switchBand, bandChangeTriggeredByCombi-> setting combiStationListCursorChoice ");
            AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
            AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
        }
        if (n != n2 || bl2) {
            switch (n) {
                case 5: {
                    iAMFMTuner.getGUIHandler().releaseCommonModels();
                    iSDARSTuner.getGUIHandler().releaseCommonModels();
                    iDABTuner.getGUIHandler().occupyCommonModels();
                    ((ITunerAMFMGUIHandler)iAMFMTuner.getGUIHandler()).unblockList(true);
                    AbstractTuner.getModelPool().combiStationNameLabel.setText("");
                    AbstractTuner.getModelPool().bandChoice.setValue(5);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(5);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(5 + TunerConfiguration.combiBandChoiceOffset);
                    iDABTuner.setComponentUsage(true);
                    iDABTuner.dabSelected();
                    iAMFMTuner.setComponentUsage(false);
                    Utilities.getSysApp().getModelBank().tunerToneStationTypeChoice.setValue(1);
                    n2 = 5;
                    if (TunerStatus.activeScreen != 10064) {
                        TunerStatus.activeScreen = 10024;
                    }
                    AbstractTuner.getStorage().storeLastMode(n);
                    break;
                }
                case 7: {
                    iDABTuner.getGUIHandler().releaseCommonModels();
                    iAMFMTuner.getGUIHandler().releaseCommonModels();
                    iSDARSTuner.getGUIHandler().occupyCommonModels();
                    ((ITunerAMFMGUIHandler)iAMFMTuner.getGUIHandler()).unblockList(true);
                    AbstractTuner.getModelPool().combiStationNameLabel.setText("");
                    AbstractTuner.getModelPool().bandChoice.setValue(7);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(7);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(7 + TunerConfiguration.combiBandChoiceOffset);
                    iSDARSTuner.setComponentUsage(true);
                    iSDARSTuner.sdarsSelected();
                    Utilities.getSysApp().getModelBank().tunerToneStationTypeChoice.setValue(0);
                    n2 = 7;
                    if (TunerStatus.activeScreen != 10064) {
                        TunerStatus.activeScreen = 10081;
                    }
                    AbstractTuner.getStorage().storeLastMode(n);
                    break;
                }
                case 1: {
                    iDABTuner.getGUIHandler().releaseCommonModels();
                    iSDARSTuner.getGUIHandler().releaseCommonModels();
                    ITunerAMFMGUIHandler iTunerAMFMGUIHandler = (ITunerAMFMGUIHandler)iAMFMTuner.getGUIHandler();
                    iTunerAMFMGUIHandler.occupyCommonModels();
                    iTunerAMFMGUIHandler.setBlockPTYUpdate(true);
                    iTunerAMFMGUIHandler.unblockList(true);
                    AbstractTuner.getModelPool().bandChoice.setValue(1);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(1);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(1 + TunerConfiguration.combiBandChoiceOffset);
                    AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(1);
                    iDABTuner.setComponentUsage(false);
                    iAMFMTuner.setComponentUsage(true);
                    Utilities.getSysApp().getModelBank().tunerToneStationTypeChoice.setValue(0);
                    AMFMTuner.setRequestedHDChannel(AMFMTuner.getHDStatusHandlerFM().getAddStInfo().programPlaying);
                    iAMFMTuner.changeWaveband(1, bl3);
                    TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
                    if (Utilities.isNAR()) {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(Utilities.kHzToMHz(AMFMTuner.getActiveStationFM().frequency));
                    } else {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(AMFMTuner.getActiveStationFM().name);
                    }
                    if (TunerStatus.activeScreen != 10064) {
                        TunerStatus.activeScreen = 10152;
                    }
                    AbstractTuner.getStorage().storeLastMode(n);
                    break;
                }
                case 2: {
                    iDABTuner.getGUIHandler().releaseCommonModels();
                    iSDARSTuner.getGUIHandler().releaseCommonModels();
                    iAMFMTuner.getGUIHandler().occupyCommonModels();
                    ((ITunerAMFMGUIHandler)iAMFMTuner.getGUIHandler()).unblockList(true);
                    AbstractTuner.getModelPool().bandChoice.setValue(2);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(2);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(2 + TunerConfiguration.combiBandChoiceOffset);
                    AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(2);
                    iDABTuner.setComponentUsage(false);
                    iAMFMTuner.setComponentUsage(true);
                    if (Utilities.isNAR()) {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(Long.toString(AMFMTuner.getActiveStationMW().frequency));
                    } else if (AMFMTuner.getActiveStationMW().name == null) {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(AMFMTuner.getActiveStationMW().frequency + " kHz");
                    } else {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(AMFMTuner.getActiveStationMW().name);
                    }
                    Utilities.getSysApp().getModelBank().tunerToneStationTypeChoice.setValue(0);
                    iAMFMTuner.changeWaveband(3, bl3);
                    TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
                    if (!mwAutostoreDone && TunerStatus.activeScreen != 10064) {
                        AbstractTuner.getModelPool().tunAutostoreActiveChoice.setValue(1);
                        AbstractTuner.getModelPool().bandChoice.fireEvent(0);
                    }
                    if (TunerStatus.activeScreen != 10064) {
                        TunerStatus.activeScreen = 10066;
                    }
                    AbstractTuner.getStorage().storeLastMode(n);
                    break;
                }
                case 3: {
                    iDABTuner.getGUIHandler().releaseCommonModels();
                    iSDARSTuner.getGUIHandler().releaseCommonModels();
                    iAMFMTuner.getGUIHandler().occupyCommonModels();
                    ((ITunerAMFMGUIHandler)iAMFMTuner.getGUIHandler()).unblockList(true);
                    AbstractTuner.getModelPool().bandChoice.setValue(3);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(3);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(3 + TunerConfiguration.combiBandChoiceOffset);
                    AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(3);
                    iDABTuner.setComponentUsage(false);
                    iAMFMTuner.setComponentUsage(true);
                    Utilities.getSysApp().getModelBank().tunerToneStationTypeChoice.setValue(0);
                    if (Utilities.isNAR()) {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(Long.toString(AMFMTuner.getActiveStationLW().frequency));
                    } else if (AMFMTuner.getActiveStationLW().name == null) {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(AMFMTuner.getActiveStationLW().frequency + " kHz");
                    } else {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(AMFMTuner.getActiveStationLW().name);
                    }
                    iAMFMTuner.changeWaveband(4, bl3);
                    TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
                    if (!lwAutostoreDone && TunerStatus.activeScreen != 10064) {
                        AbstractTuner.getModelPool().tunAutostoreActiveChoice.setValue(1);
                        AbstractTuner.getModelPool().bandChoice.fireEvent(0);
                    }
                    if (TunerStatus.activeScreen != 10064) {
                        TunerStatus.activeScreen = 10063;
                    }
                    AbstractTuner.getStorage().storeLastMode(n);
                    break;
                }
                default: {
                    AbstractTuner.logTunerHMI.log(100000, 65540, (long)n);
                    return;
                }
            }
        } else {
            TunerAudioMgmt.getInstance().demute();
        }
        iAMFMTuner.getGUIHandler().flushModelGroup();
        iSDARSTuner.getGUIHandler().flushModelGroup();
        iDABTuner.getGUIHandler().flushModelGroup();
        if (!TunerStatus.combiMemListActive) {
            AbstractTuner.getModelPool().combiBandList.fireEvent(1);
        }
        if (TunerStatus.taVolumeAdjustmentActive) {
            TunerActionProxyImpl.getInstance().resetVolumeAdjustment();
            Utilities.getHMIService().fireSMEvent(0, 100013);
        }
        AbstractTuner.getModelPool().bandChoice.fireEvent(0);
    }

    public void blockList() {
    }

    public void unblockList() {
    }

    public int getActiveTuner() {
        return AbstractTuner.getModelPool().bandChoice.getValue();
    }

    public boolean isListBlocked() {
        return false;
    }

    public WavebandInfo getWaveBandInfo(int n) {
        for (int i = 0; i < this.wavebandInfos.length; ++i) {
            if (this.wavebandInfos[i].waveband == n) {
                return this.wavebandInfos[i];
            }
        }
        return new WavebandInfo();
    }

    public void addToBandList(int n) {
        AbstractTuner.logTunerHMI.log(10000000, "adding band %1 to list", (long)n);
        switch (n) {
            case 5: {
                AbstractTuner.getModelPool().combiBandList.insertRow(0, new ListCell[]{new IntegerListCell(5)});
                break;
            }
            case 7: {
                AbstractTuner.getModelPool().combiBandList.addRow(new ListCell[]{new IntegerListCell(7)});
                break;
            }
            case 3: {
                if (!Utilities.isNAR()) {
                    AbstractTuner.getModelPool().combiBandList.addRow(new ListCell[]{new IntegerListCell(3)});
                }
                AbstractTuner.getModelPool().lwAvailableChoice.setValue(1);
                break;
            }
            case 2: {
                if (Utilities.isNAR()) {
                    int n2 = -1;
                    for (int i = 0; i < AbstractTuner.getModelPool().combiBandList.getLength(); ++i) {
                        if (((IntegerListCell)AbstractTuner.getModelPool().combiBandList.getCell(i, 0)).getValue() == 7) {
                            n2 = i;
                            break;
                        }
                    }
                    if (n2 != -1) {
                        AbstractTuner.getModelPool().combiBandList.insertRow(n2, new ListCell[]{new IntegerListCell(2)});
                    } else {
                        AbstractTuner.getModelPool().combiBandList.addRow(new ListCell[]{new IntegerListCell(2)});
                    }
                } else {
                    AbstractTuner.getModelPool().combiBandList.addRow(new ListCell[]{new IntegerListCell(2)});
                }
                AbstractTuner.getModelPool().mwAvailableChoice.setValue(1);
                break;
            }
            case 1: {
                AbstractTuner.getModelPool().combiBandList.addRow(new ListCell[]{new IntegerListCell(1)});
                break;
            }
            default: {
                return;
            }
        }
        this.removeFromBandList(DISPLAY_OFF);
        AbstractTuner.getModelPool().combiBandList.addRow(new ListCell[]{new IntegerListCell(DISPLAY_OFF)});
    }

    public void removeFromBandList(final int n) {
        final ListModelApp combiBandList = AbstractTuner.getModelPool().combiBandList;
        for (int length = combiBandList.getLength(), i = 0; i < length; ++i) {
            if (((IntegerListCell)combiBandList.getCell(i, 0)).getValue() == n) {
                combiBandList.removeRow(i);
                break;
            }
        }
        if (n == 3) {
            AbstractTuner.getModelPool().lwAvailableChoice.setValue(0);
        }
        else if (n == 2) {
            AbstractTuner.getModelPool().mwAvailableChoice.setValue(0);
        }
    }
}

