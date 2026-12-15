/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.hmi.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.BufferedChoiceModel;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.atip.hmi.model.ListModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ActionWidget;
import de.audi.tghu.hmi.view.ButtonWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.DecoratorWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.RotaryActionWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SubmenuWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.StatusBarWidgetEvolution;
import de.audi.tghu.media.hmi.evolution.FontFactory;
import de.audi.tghu.media.hmi.evolution.MediaScreenBag1;
import de.audi.tghu.media.hmi.evolution.MediaScreenBag2;
import de.audi.tghu.media.hmi.evolution.MediaScreenBag3;
import de.audi.tghu.media.hmi.evolution.MediaScreenBag4;
import de.audi.tghu.media.hmi.evolution.MediaScreenBag5;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class MediaScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[7];
    static SolidPaint[][] paintArrays = new SolidPaint[8][];
    private static HMIService hmiService;
    private static final int SIZE = 133;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 2;
    private static MediaScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                MediaScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                MediaScreenFactory.paints[1] = new SolidPaint(-37376);
                break;
            }
            case 2: {
                MediaScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                MediaScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                MediaScreenFactory.paints[4] = new SolidPaint(-5603231);
                break;
            }
            case 5: {
                MediaScreenFactory.paints[5] = new SolidPaint(-11513776);
                break;
            }
            case 6: {
                MediaScreenFactory.paints[6] = new SolidPaint(-65536);
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint id " + n + ".");
            }
        }
        return paints[n];
    }

    static SolidPaint[] getPaintArray(int n) {
        if (paintArrays[n] != null) {
            return paintArrays[n];
        }
        switch (n) {
            case 0: {
                MediaScreenFactory.paintArrays[0] = new SolidPaint[]{MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(1), MediaScreenFactory.getPaint(2), MediaScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                MediaScreenFactory.paintArrays[1] = new SolidPaint[]{MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(3), MediaScreenFactory.getPaint(2), MediaScreenFactory.getPaint(3)};
                break;
            }
            case 2: {
                MediaScreenFactory.paintArrays[2] = new SolidPaint[]{MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(3), MediaScreenFactory.getPaint(3), MediaScreenFactory.getPaint(3)};
                break;
            }
            case 3: {
                MediaScreenFactory.paintArrays[3] = new SolidPaint[]{MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(4), MediaScreenFactory.getPaint(5), MediaScreenFactory.getPaint(1)};
                break;
            }
            case 4: {
                MediaScreenFactory.paintArrays[4] = new SolidPaint[]{MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(4), MediaScreenFactory.getPaint(2), MediaScreenFactory.getPaint(3)};
                break;
            }
            case 5: {
                MediaScreenFactory.paintArrays[5] = new SolidPaint[]{MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(2), MediaScreenFactory.getPaint(3)};
                break;
            }
            case 6: {
                MediaScreenFactory.paintArrays[6] = new SolidPaint[]{MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(6), MediaScreenFactory.getPaint(2), MediaScreenFactory.getPaint(3)};
                break;
            }
            case 7: {
                MediaScreenFactory.paintArrays[7] = new SolidPaint[]{MediaScreenFactory.getPaint(0), MediaScreenFactory.getPaint(4), MediaScreenFactory.getPaint(4), MediaScreenFactory.getPaint(4)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private MediaScreenFactory() {
        super(2, 133);
    }

    public static MediaScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new MediaScreenFactory();
            hmiService = Framework.getHMIService();
        }
        return screenFactory;
    }

    protected Screen createDefaultScreen(int n) {
        ScreenWidget screenWidget = new ScreenWidget(0);
        screenWidget.setFonts(new ATIPFont[]{((HMITerminalImpl)HMITerminalRegistry.getTerminal(0)).getFontLoader().getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 28)});
        screenWidget.setPaints(new SolidPaint[]{new SolidPaint(-16777216), new SolidPaint(-7829368)});
        LabelWidget labelWidget = new LabelWidget(0, 150, 800, 30);
        labelWidget.setAlignment(2, 5);
        labelWidget.setText("There's no screen with id: " + n);
        screenWidget.add(labelWidget);
        return screenWidget;
    }

    public String getName() {
        return "HMIMediaEvolution";
    }

    public static HMIModel getModel(int n) throws NoSuchElementException {
        HMIModel hMIModel = hmiService.getModel(n);
        if (hMIModel == null) {
            throw new NoSuchElementException("Model with id " + n + " not available.");
        }
        return hMIModel;
    }

    protected Screen createScreen(int n) {
        switch (n) {
            case 20001: {
                return MediaScreenBag1.cdaFuncMain(this);
            }
            case 20002: {
                return MediaScreenBag1.cdaMain(this);
            }
            case 20003: {
                return MediaScreenBag1.dELETEMEREFTEMPLATE(this);
            }
            case 20010: {
                return MediaScreenBag1.mediaUnavailable(this);
            }
            case 20011: {
                return MediaScreenBag1.notAvailable(this);
            }
            case 20012: {
                return MediaScreenBag1.tvSelect(this);
            }
            case 20013: {
                return MediaScreenBag1.tvPlay(this);
            }
            case 20014: {
                return MediaScreenBag1.mediaMvVideoFullscrDisc(this);
            }
            case 20015: {
                return MediaScreenBag1.tvSetupMain(this);
            }
            case 20016: {
                return MediaScreenBag1.pictureSetBrightness(this);
            }
            case 20017: {
                return MediaScreenBag1.pictureSetContrast(this);
            }
            case 20018: {
                return MediaScreenBag1.pictureSetColour(this);
            }
            case 20019: {
                return MediaScreenBag1.pictureSetTint(this);
            }
            case 20020: {
                return MediaScreenBag1.tvFuncMain(this);
            }
            case 20021: {
                return MediaScreenBag1.avPlay(this);
            }
            case 20022: {
                return MediaScreenBag1.avSelect(this);
            }
            case 20023: {
                return MediaScreenBag1.avNoPicture(this);
            }
            case 20024: {
                return MediaScreenBag1.avSetupMain(this);
            }
            case 20025: {
                return MediaScreenBag1.mediaDataSetup(this);
            }
            case 20026: {
                return MediaScreenBag1.tvSetupMemorySelect(this);
            }
            case 20027: {
                return MediaScreenBag1.tvSetupMemoryList(this);
            }
            case 20028: {
                return MediaScreenBag1.tvSetupMemoryConfirm(this);
            }
            case 20029: {
                return MediaScreenBag1.tvMemoryLoad(this);
            }
            case 20030: {
                return MediaScreenBag1.tvMemorySave(this);
            }
            case 20031: {
                return MediaScreenBag1.mediaMvAuxMain(this);
            }
            case 20032: {
                return MediaScreenBag2.mediaExtSetupMain(this);
            }
            case 20033: {
                return MediaScreenBag2.mediaMvLoad(this);
            }
            case 20034: {
                return MediaScreenBag2.mediaMVLoadError(this);
            }
            case 20035: {
                return MediaScreenBag2.mediaMVNodev(this);
            }
            case 20036: {
                return MediaScreenBag2.mediaMVNofiles(this);
            }
            case 20037: {
                return MediaScreenBag2.mediaMVErrorImport(this);
            }
            case 20038: {
                return MediaScreenBag2.mediaMVEmpty(this);
            }
            case 20039: {
                return MediaScreenBag2.mediaMVRegionError(this);
            }
            case 20040: {
                return MediaScreenBag2.mediaMVRegionError2(this);
            }
            case 20041: {
                return MediaScreenBag2.mediaMVConnErr(this);
            }
            case 20042: {
                return MediaScreenBag2.mediaMVChildlockError(this);
            }
            case 20043: {
                return MediaScreenBag2.mediaSourcesMain(this);
            }
            case 20046: {
                return MediaScreenBag2.mediaMvVideoFuncMain(this);
            }
            case 20047: {
                return MediaScreenBag2.videoPlayDvdv(this);
            }
            case 20048: {
                return MediaScreenBag2.mediaMvVideoMain1(this);
            }
            case 20049: {
                return MediaScreenBag2.mediaMvVideoMain2(this);
            }
            case 20050: {
                return MediaScreenBag2.mediaMvDdtFuncMain(this);
            }
            case 20051: {
                return MediaScreenBag2.mediaMvFileinfo1(this);
            }
            case 20052: {
                return MediaScreenBag2.mediaMvFileinfo2(this);
            }
            case 20053: {
                return MediaScreenBag2.mediaMvFileinfoWait(this);
            }
            case 20054: {
                return MediaScreenBag2.mediaMvFileinfo3(this);
            }
            case 20055: {
                return MediaScreenBag2.videoPlayFile(this);
            }
            case 20056: {
                return MediaScreenBag2.mediaMvDvdSetupMain(this);
            }
            case 20058: {
                return MediaScreenBag2.mediaMvComprVidFunc(this);
            }
            case 20059: {
                return MediaScreenBag2.dvdChildlockMain(this);
            }
            case 20060: {
                return MediaScreenBag3.mediaMvDvdSetupChildlock(this);
            }
            case 20061: {
                return MediaScreenBag3.mediaMvImportSelect1(this);
            }
            case 20062: {
                return MediaScreenBag3.mediaMvImportNospace(this);
            }
            case 20063: {
                return MediaScreenBag3.mediaMvImportRun(this);
            }
            case 20064: {
                return MediaScreenBag3.mediaMvImportRun3(this);
            }
            case 20065: {
                return MediaScreenBag3.mediaMvCdaRpt(this);
            }
            case 20066: {
                return MediaScreenBag3.mediaMvDvdaMain1(this);
            }
            case 20067: {
                return MediaScreenBag3.mediaMvDvdaMain2(this);
            }
            case 20068: {
                return MediaScreenBag3.mediaTvFuncEpgMain(this);
            }
            case 20069: {
                return MediaScreenBag3.mediaTvFuncEpgStation(this);
            }
            case 20070: {
                return MediaScreenBag3.mediaMvDvdSetupChildlockPassInputErr2(this);
            }
            case 20071: {
                return MediaScreenBag3.mediaMvDvdSetupChildlockPassInputErr1(this);
            }
            case 20072: {
                return MediaScreenBag3.mediaMvDdtRpt(this);
            }
            case 20073: {
                return MediaScreenBag3.mediaMvDvdaFuncMain(this);
            }
            case 20074: {
                return MediaScreenBag3.mediaMvDvdaRpt(this);
            }
            case 20075: {
                return MediaScreenBag3.dvdChildlockPassErr(this);
            }
            case 20076: {
                return MediaScreenBag3.dvdChildlockPassOk(this);
            }
            case 20077: {
                return MediaScreenBag3.dvdChildlockLevel(this);
            }
            case 20078: {
                return MediaScreenBag3.mediaTvFuncTtNoPicture(this);
            }
            case 20079: {
                return MediaScreenBag3.mediaTvFuncTtActive(this);
            }
            case 20080: {
                return MediaScreenBag3.mediaMvImport(this);
            }
            case 20081: {
                return MediaScreenBag3.mediaMVHddEmpty(this);
            }
            case 20082: {
                return MediaScreenBag3.mediaMvImportRun2(this);
            }
            case 20083: {
                return MediaScreenBag3.mediaAuxSetupLevel(this);
            }
            case 20084: {
                return MediaScreenBag3.mediaMvDeleteAbort(this);
            }
            case 20085: {
                return MediaScreenBag4.mediaMvDeleteBackground(this);
            }
            case 20086: {
                return MediaScreenBag4.mediaMvDeleteRun(this);
            }
            case 20087: {
                return MediaScreenBag4.mediaMvDeleteConfirm(this);
            }
            case 20088: {
                return MediaScreenBag4.mediaMvDeleteSelect(this);
            }
            case 20089: {
                return MediaScreenBag4.mediaSetupEntabs(this);
            }
            case 20090: {
                return MediaScreenBag4.mediaDvdPictureFormatSelect(this);
            }
            case 20091: {
                return MediaScreenBag4.mediaComprPictureFormatSelect(this);
            }
            case 20092: {
                return MediaScreenBag4.mediaDvdSubtitleSelect(this);
            }
            case 20093: {
                return MediaScreenBag4.mediaDvdAudioSelect(this);
            }
            case 20095: {
                return MediaScreenBag4.mediaTvNormSelect(this);
            }
            case 20096: {
                return MediaScreenBag4.mediaTempHddImportErr(this);
            }
            case 20097: {
                return MediaScreenBag4.mediaTempHddImportCheck(this);
            }
            case 20098: {
                return MediaScreenBag4.mediaTempHddImportSuccess(this);
            }
            case 20099: {
                return MediaScreenBag4.mediaTempHddImportERRUnexpected(this);
            }
            case 20100: {
                return MediaScreenBag4.mediaTempBtAvrcpErr(this);
            }
            case 20101: {
                return MediaScreenBag4.mediaTempDeleteCheck(this);
            }
            case 20102: {
                return MediaScreenBag4.mediaMvComprVidSetup(this);
            }
            case 20103: {
                return MediaScreenBag4.mediaCdaSetupMain(this);
            }
            case 20104: {
                return MediaScreenBag4.mediaMvDeleteFolder(this);
            }
            case 20105: {
                return MediaScreenBag4.mediaSetupNtPlay(this);
            }
            case 20106: {
                return MediaScreenBag4.mediaSetupNtDeleteList(this);
            }
            case 20107: {
                return MediaScreenBag4.mediaSetupNtDeleteConfirm(this);
            }
            case 20108: {
                return MediaScreenBag4.mediaSetupNtDeleteSelect(this);
            }
            case 20109: {
                return MediaScreenBag4.tvMediaAudioSelect(this);
            }
            case 20110: {
                return MediaScreenBag4.mediaSelectTemp(this);
            }
            case 20111: {
                return MediaScreenBag5.mediaFastscroll(this);
            }
            case 20112: {
                return MediaScreenBag5.dataFolderAll(this);
            }
            case 20113: {
                return MediaScreenBag5.mediaTvDisclaimer(this);
            }
            case 20115: {
                return MediaScreenBag5.mediaAvNormSelect(this);
            }
            case 20116: {
                return MediaScreenBag5.tvPlayRadio(this);
            }
            case 20117: {
                return MediaScreenBag5.cdaMainNoSubtitle(this);
            }
            case 20118: {
                return MediaScreenBag5.mediaMVErrorDeletion(this);
            }
            case 20119: {
                return MediaScreenBag5.mediaMvImportPassRunning(this);
            }
            case 20120: {
                return MediaScreenBag5.mediaMVNotSupported(this);
            }
            case 20121: {
                return MediaScreenBag5.mediaMVConnErrOverCurrent(this);
            }
            case 20122: {
                return MediaScreenBag5.tvUpdate(this);
            }
            case 20123: {
                return MediaScreenBag5.tvFuncMainJapan(this);
            }
            case 20124: {
                return MediaScreenBag5.tvFuncMainChina(this);
            }
            case 20125: {
                return MediaScreenBag5.mediaTvFuncDNoPicture(this);
            }
            case 20126: {
                return MediaScreenBag5.mediaTvFuncDActive(this);
            }
            case 20127: {
                return MediaScreenBag5.tempTvEws(this);
            }
            case 20128: {
                return MediaScreenBag5.tempTvEwsPrefectures(this);
            }
            case 20129: {
                return MediaScreenBag5.mediaMVChildlockErrorNoLevel(this);
            }
            case 20130: {
                return MediaScreenBag5.mediaSetupDeleteWait(this);
            }
            case 20131: {
                return MediaScreenBag5.mediaSlideShowPlay(this);
            }
            case 20132: {
                return MediaScreenBag5.mediaSlideShowOptions(this);
            }
        }
        return this.createDefaultScreen(n);
    }

    public static AbstractWidget getRefWidget(int n) {
        if (refWidgets[n] != null) {
            return refWidgets[n];
        }
        AbstractWidget abstractWidget = null;
        switch (n) {
            case 0: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(27071, MediaScreenFactory.getPaintArray(3));
                MediaScreenFactory.refWidgets[1] = labelWidget;
                LabelWidget labelWidget2 = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(27072, MediaScreenFactory.getPaintArray(3));
                labelWidget2.setVisible(false);
                MediaScreenFactory.refWidgets[2] = labelWidget2;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(labelWidget2);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 3: {
                LabelWidget labelWidget = new LabelWidget(11, 419, 208, 50);
                labelWidget.setAlignment(1, 5);
                labelWidget.setHighlighted(true);
                labelWidget.setTextId(27073);
                labelWidget.setPaints(MediaScreenFactory.getPaintArray(3));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 4: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(27074, MediaScreenFactory.getPaintArray(3));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8161, 8162, -1, 8163, -1, 8164, 8029, -1, 8165});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 5: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(27075, MediaScreenFactory.getPaintArray(3));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8171, 8172, -1, 8173, -1, 8174, 8035, -1, 8175});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 6: {
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setTextId(27076);
                labelCellWidget.setAlignment(2, 0, 3, -1);
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, -1, 8209, 8210, 8211, 8212, 8213, 8214, 8215, 8216, 8217, 8218, 8219, 8220, 8221, 8222, 8223, 8224, 8225, 8226, 8227, 8209, 8210, 8211, 8212, 8213, 8214, 8215, 8216, 8217, 8218, 8219, 8220, 8221, 8222, 8223, 8224, 8225, 8226, 8228, 8229, 8230, 8231, 8231, 8232, 8233, 8234, 8235, 8236, 28189, 8238, 28190, 28209});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(271);
                MediaScreenFactory.refWidgets[7] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setBitmaps(new int[]{8041, 8538, 8539, 8539, 8540});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(272);
                choiceImageCellWidget2.setVisible(false);
                MediaScreenFactory.refWidgets[8] = choiceImageCellWidget2;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8544});
                MediaScreenFactory.refWidgets[9] = imageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setBitmaps(new int[]{8041, 8543});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(20295);
                MediaScreenFactory.refWidgets[10] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setBitmaps(new int[]{8041, 8207, 8208});
                choiceImageCellWidget4.setAlignment(2, 13, 0, -1);
                choiceImageCellWidget4.setModelID(72);
                MediaScreenFactory.refWidgets[11] = choiceImageCellWidget4;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(236, 4, 328, 50);
                containerCellWidget.setCellSpacing(0);
                containerCellWidget.setAlignment(2, 0, 0, -1);
                containerCellWidget.setFonts(FontFactory.getFonts(3));
                containerCellWidget.add(labelCellWidget);
                containerCellWidget.add(choiceImageCellWidget);
                containerCellWidget.add(choiceImageCellWidget2);
                containerCellWidget.add(imageCellWidget);
                containerCellWidget.add(choiceImageCellWidget3);
                containerCellWidget.add(choiceImageCellWidget4);
                abstractWidget = containerCellWidget;
                break;
            }
            case 12: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                MediaScreenFactory.refWidgets[13] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8185, 8186, 8187, 8188, 8189, 8190});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                MediaScreenFactory.refWidgets[14] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setBitmaps(new int[]{8041, 8191, 8192, 8193, 8194, 8195, 8196});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(110072);
                MediaScreenFactory.refWidgets[15] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setBitmaps(new int[]{8041, 8197, 8198});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(30262);
                MediaScreenFactory.refWidgets[16] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setBitmaps(new int[]{8041, 8199});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(30181);
                MediaScreenFactory.refWidgets[17] = choiceImageCellWidget7;
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8041, 8206});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(100017);
                MediaScreenFactory.refWidgets[18] = choiceImageCellWidget8;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, 8204, 8205});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(30291);
                MediaScreenFactory.refWidgets[19] = choiceImageCellWidget9;
                ChoiceImageCellWidget choiceImageCellWidget10 = new ChoiceImageCellWidget();
                choiceImageCellWidget10.setBitmaps(new int[]{8041, 8200, 8201, 8202, 8203});
                choiceImageCellWidget10.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget10.setModelID(30208);
                MediaScreenFactory.refWidgets[20] = choiceImageCellWidget10;
                ChoiceImageCellWidget choiceImageCellWidget11 = new ChoiceImageCellWidget();
                choiceImageCellWidget11.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget11.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget11.setModelID(48);
                MediaScreenFactory.refWidgets[21] = choiceImageCellWidget11;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setAlignment(2, 0, 0, -1);
                labelCellWidget.setFonts(FontFactory.getFonts(5));
                labelCellWidget.setModelID(73);
                MediaScreenFactory.refWidgets[22] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{27064, 27079, 27080});
                choiceLabelCellWidget.setPaints(MediaScreenFactory.getPaintArray(5));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(5));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                MediaScreenFactory.refWidgets[23] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(27081);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setPaints(MediaScreenFactory.getPaintArray(5));
                labelCellWidget2.setFonts(FontFactory.getFonts(5));
                LabelCellWidget labelCellWidget3 = new LabelCellWidget();
                labelCellWidget3.setFonts(FontFactory.getFonts(5));
                labelCellWidget3.setModelID(73);
                MediaScreenFactory.refWidgets[24] = labelCellWidget3;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{27064, 27082, 27064, 27083, 27064, 27064, 27064});
                choiceLabelCellWidget2.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget2.setPaints(MediaScreenFactory.getPaintArray(5));
                choiceLabelCellWidget2.setFonts(FontFactory.getFonts(4));
                choiceLabelCellWidget2.setModelID(48);
                MediaScreenFactory.refWidgets[25] = choiceLabelCellWidget2;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                MediaScreenFactory.refWidgets[26] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget12 = new ChoiceImageCellWidget();
                choiceImageCellWidget12.setBitmaps(new int[]{8041, 8561, 8562});
                choiceImageCellWidget12.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget12.setModelID(80794);
                MediaScreenFactory.refWidgets[27] = choiceImageCellWidget12;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8182});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{27077, 27078});
                statusBarWidgetEvolution.setPaints(MediaScreenFactory.getPaintArray(4));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(4));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget5, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget6, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget7, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget8, 5);
                statusBarWidgetEvolution.add(choiceImageCellWidget9, 6);
                statusBarWidgetEvolution.add(choiceImageCellWidget10, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget11, 11);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(labelCellWidget2, 17);
                statusBarWidgetEvolution.add(labelCellWidget3, 30);
                statusBarWidgetEvolution.add(choiceLabelCellWidget2, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget12, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 28: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(27073, MediaScreenFactory.getPaintArray(3));
                MediaScreenFactory.refWidgets[29] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 30: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(27087, MediaScreenFactory.getPaintArray(3));
                MediaScreenFactory.refWidgets[31] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 32: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(27088, MediaScreenFactory.getPaintArray(3));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 33: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(27089, MediaScreenFactory.getPaintArray(3));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8171, 8172, -1, 8173, -1, 8174, 8035, -1, 8175});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 34: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(27090, MediaScreenFactory.getPaintArray(3));
                labelWidget.setEnabled(false);
                MediaScreenFactory.refWidgets[35] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8161, 8162, -1, 8163, -1, 8164, 8029, -1, 8165});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 36: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(27072, MediaScreenFactory.getPaintArray(3));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 37: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 38: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(27072, MediaScreenFactory.getPaintArray(3));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 39: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(27071, MediaScreenFactory.getPaintArray(3));
                MediaScreenFactory.refWidgets[40] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 41: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 42: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 43: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8161, 8162, -1, 8163, -1, 8164, 8029, -1, 8165});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 44: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8171, 8172, -1, 8173, -1, 8174, 8035, -1, 8175});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        MediaScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)MediaScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAvPlayScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAvPlayScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAvPlayScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAvPlayScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAvSetupMainScreenAvNormHideINJPCondition() {
        try {
            return SysConst.getSysConst(29) == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAvSetupMainScreenTintGreyOutCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(20063)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition() {
        try {
            return SysConst.getSysConst(35) == 0 || SysConst.getSysConst(57) == 0 && SysConst.getSysConst(58) == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 5 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 6 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenSkNWNohddforimportCondition() {
        try {
            return SysConst.getSysConst(57) == 0 && SysConst.getSysConst(58) == 0 && ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() != 5 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 6 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 7 || SysConst.getSysConst(35) == 0 && ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() != 5 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() != 5 && ((ChoiceModel)MediaScreenFactory.getModel(20054)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenTpModeInvisible10Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(72)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(272)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 4 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 5 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 6 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 7 || ((ChoiceModel)MediaScreenFactory.getModel(20350)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenCdMixDisable4Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(272)).getValue() == 4 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenSouthEmptyDisabledMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenBackwardMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenSeekBackwardMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenRepeatDisable6Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1 || ((ListModel)MediaScreenFactory.getModel(20024)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenSouthEmptyMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenSeekForwardMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenForwardMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenPlayMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenNewMixModeHideCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20295)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 4 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 5 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 6 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20350)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaMainScreenSkSWLabelHideForAuxCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 7 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaMainScreenSkSWDisableForAUxCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 7 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaMainNoSubtitleScreenSkSWLabelHideForAuxCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 7 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCdaMainNoSubtitleScreenSkSWDisableForAUxCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 7 || ((ChoiceModel)MediaScreenFactory.getModel(20030)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDataFolderAllScreenChoiceImageCellHideCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20038)).getValue() == -1 || ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDataFolderAllScreenMediaNameHideCondition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20134)).getLength() == 0 || ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDataFolderAllScreenMediaTypeHideCondition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20134)).getLength() > 0 || ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDataFolderAllScreenFoldernameHideCondition() {
        try {
            return ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() == 0 || ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() < 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDataFolderAllScreenScanningIconScanningActiveCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20354)).getValue() == 1 && ((ChoiceModel)MediaScreenFactory.getModel(20117)).getValue() == 999;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDataFolderAllScreenNoFIlesLabelHide1122Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20153)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaCdaSetupMainScreenDeleteFilesNotWithoutHddCondition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaCdaSetupMainScreenDeleteFilesGreyOutCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20341)).getValue() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20117)).getValue() == 1 || ((ButtonModel)MediaScreenFactory.getModel(20353)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaCdaSetupMainScreenDeleteMediaNamesHideCondition() {
        try {
            return SysConst.getSysConst(33) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaCdaSetupMainScreenDeleteMediaNamesGreyOut18Condition() {
        try {
            return ((ListModel)MediaScreenFactory.getModel(20160)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaCdaSetupMainScreenPlayMediaNamesListempty2Condition() {
        try {
            return ((ListModel)MediaScreenFactory.getModel(20160)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaCdaSetupMainScreenPlayMediaNamesHideCondition() {
        try {
            return SysConst.getSysConst(33) == 0 || ((ChoiceModel)MediaScreenFactory.getModel(304)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaCdaSetupMainScreenEntertainmentLoweringGreyOutCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaCdaSetupMainScreenEntertainmentLoweringHideCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaDataSetupScreenDeleteFilesNotWithoutHddCondition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaDataSetupScreenDeleteFilesGreyOutCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20341)).getValue() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20117)).getValue() == 1 || ((ButtonModel)MediaScreenFactory.getModel(20353)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaDataSetupScreenDeleteMediaNamesEOLSDSPresentCondition() {
        try {
            return SysConst.getSysConst(33) == 1 && ((ChoiceModel)MediaScreenFactory.getModel(304)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaDataSetupScreenPlayMediaNamesEOLSDSPresentCondition() {
        try {
            return SysConst.getSysConst(33) == 1 && ((ChoiceModel)MediaScreenFactory.getModel(304)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaDataSetupScreenTrackDisplayNotForAUxorHDDCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20167)).getValue() == 9 || ((ChoiceModel)MediaScreenFactory.getModel(20167)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaDataSetupScreenInputLevelHideCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20167)).getValue() == 9;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaDataSetupScreenEntertainmentLoweringGreyOutCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaDataSetupScreenEntertainmentLoweringHideCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaFastscrollScreenChoiceImageCellHideCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20038)).getValue() == -1 || ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaFastscrollScreenMediaNameHideCondition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20134)).getLength() == 0 || ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaFastscrollScreenMediaTypeHideCondition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20134)).getLength() > 0 || ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaFastscrollScreenFoldernameHideCondition() {
        try {
            return ((BufferedChoiceModel)MediaScreenFactory.getModel(20102)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMVChildlockErrorScreenCancelDisableCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20366)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMVHddEmptyScreenToiImportHide110Condition() {
        try {
            return SysConst.getSysConst(57) == 0 && SysConst.getSysConst(58) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidFuncScreenMixDisabled4Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(272)).getValue() == 4 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidFuncScreenBackwardMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidFuncScreenPreviousMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidFuncScreenRepeatDisable6Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1 || ((ListModel)MediaScreenFactory.getModel(20041)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidFuncScreenMenuMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidFuncScreenNextMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidFuncScreenForwardMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidFuncScreenPlayMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidSetupScreenDeleteFilesNotWithoutHdd2Condition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidSetupScreenDeleteFilesGreyOutCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20341)).getValue() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20117)).getValue() == 1 || ((ButtonModel)MediaScreenFactory.getModel(20353)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidSetupScreenInputLevelHideCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20167)).getValue() == 9;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidSetupScreenEntertainmentLoweringGreyOutCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvComprVidSetupScreenEntertainmentLoweringHideCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDdtFuncMainScreenMixDisabled4Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(272)).getValue() == 4 && ((ChoiceModel)MediaScreenFactory.getModel(20350)).getValue() == 0 || ((ButtonModel)MediaScreenFactory.getModel(20139)).getStatus() > 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDdtFuncMainScreenBackwardMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDdtFuncMainScreenPreviousMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDdtFuncMainScreenRptDisabled6Condition() {
        try {
            return ((ListModel)MediaScreenFactory.getModel(20041)).getLength() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20350)).getValue() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDdtFuncMainScreenInfoMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDdtFuncMainScreenNextMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDdtFuncMainScreenForwardMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDdtFuncMainScreenPlayMediadisableFunctionWheelButtonCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20003)).getStatus() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDeleteFolderScreenFolderTransferFOlderDepthVisible2Condition() {
        try {
            return ((BufferedChoiceModel)MediaScreenFactory.getModel(20178)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenDeleteFilesOnlyWithHddCondition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenDeleteFilesGreyOutCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20341)).getValue() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20117)).getValue() == 1 || ((ButtonModel)MediaScreenFactory.getModel(20353)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenAudioTrackGreyOutAudioTrackCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20075)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenAudioTrackSop2featureCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20302)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenSubtitleGreyOutSubtitleCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20076)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenSubtitleSop2featureCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20302)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenChildLockGreyout52Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20188)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenColourSop2Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20302)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenContrastSop2Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20302)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenBrightnessSop2Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20302)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenEntertainmentLoweringGreyOutCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdSetupMainScreenEntertainmentLoweringHideCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdaFuncMainScreenMixGreyOutMixModeCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20082)).getStatus() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(272)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdaFuncMainScreenBackwardGreyOutDvdaNextCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20088)).getStatus() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdaFuncMainScreenPreviousDisablePrevTrackCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20085)).getStatus() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdaFuncMainScreenRptGreyOutRptCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20087)).getStatus() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdaFuncMainScreenInfoGreyOutInfoCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20080)).getStatus() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdaFuncMainScreenNextGreyOutNextTrackCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20083)).getStatus() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdaFuncMainScreenForwardGreyOutSeekForwardCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20089)).getStatus() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvDvdaFuncMainScreenPlayGreyOutPPlayPauseCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20084)).getStatus() == 1 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvFileinfo1ScreenTrackHide4Condition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20286)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvFileinfo1ScreenPlaytimeHide8Condition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20290)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvFileinfo1ScreenBitrateHide9Condition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20291)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvFileinfo1ScreenSamplingrateHide10Condition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20292)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvFileinfo2ScreenTrackHide4Condition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20286)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvFileinfo2ScreenPlaytimeHide8Condition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20290)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvFileinfo2ScreenBitrateHide9Condition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20291)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvFileinfo2ScreenSamplingrateHide10Condition() {
        try {
            return ((LabelModel)MediaScreenFactory.getModel(20292)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportScreenFolderTransferFOlderDepthVisibleCondition() {
        try {
            return ((BufferedChoiceModel)MediaScreenFactory.getModel(20178)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportPassRunningScreenSkNWLabelNoHddLabelCondition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportPassRunningScreenSkNWNoHddCondition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportSelect1ScreenSkNWLabelNoHddLabelCondition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvImportSelect1ScreenSkNWNoHddCondition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvVideoFuncMainScreenBackwardGreyOutBackwardCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20224)).getStatus() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvVideoFuncMainScreenPreviousGreyOutPrevCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20231)).getStatus() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvVideoFuncMainScreenExitGreyOutExitCondition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20247)).getStatus() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvVideoFuncMainScreenMenuGreyOut4Condition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20228)).getStatus() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvVideoFuncMainScreenCameraGreyoutCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20226)).getValue() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvVideoFuncMainScreenNextGreyOut3Condition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20229)).getStatus() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvVideoFuncMainScreenForwardGreyOut2Condition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20227)).getStatus() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaMvVideoFuncMainScreenPlayGreyOut1Condition() {
        try {
            return ((ButtonModel)MediaScreenFactory.getModel(20230)).getStatus() == 0 || ((ChoiceModel)MediaScreenFactory.getModel(20031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaSetupEntabsScreenInputLevelGreyoutCondition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvFuncMainScreenEpgGreyout43Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20192)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvFuncMainScreenTtGreyout47Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20213)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvFuncMainChinaScreenEpgGreyout43Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20192)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvFuncMainJapanScreenEpgGreyout43Condition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20192)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvPlayScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvPlayScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvPlayScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvPlayScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvPlayRadioScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvPlayRadioScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvPlayRadioScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvPlayRadioScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvSelectScreenAsiaUpdateListHUVariantAsiaCondition() {
        try {
            return SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvSetupMainScreenTtZoomHUVariantAsiaCondition() {
        try {
            return SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvSetupMainScreenTraceChannelHUVariantAsiaCondition() {
        try {
            return SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvSetupMainScreenTintGreyout42Condition() {
        try {
            return ((RangeModel)MediaScreenFactory.getModel(20063)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvSetupMainScreenTintInvisibleinjpCondition() {
        try {
            return SysConst.getSysConst(52) == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTvSetupMainScreenDebugJumpToTTShowCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20357)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateVideoPlayDvdvScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateVideoPlayDvdvScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateVideoPlayDvdvScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateVideoPlayDvdvScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateVideoPlayDvdvScreenDecoratorHideIfBlockedCondition() {
        try {
            return ((ChoiceModel)MediaScreenFactory.getModel(20065)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 20003: {
                this.executeConditiondELETEMEREFTEMPLATEScreen(n, hMIViewArray);
                break;
            }
            case 20023: {
                this.executeConditionavNoPictureScreen(n, hMIViewArray);
                break;
            }
            case 20021: {
                this.executeConditionavPlayScreen(n, hMIViewArray);
                break;
            }
            case 20022: {
                this.executeConditionavSelectScreen(n, hMIViewArray);
                break;
            }
            case 20024: {
                this.executeConditionavSetupMainScreen(n, hMIViewArray);
                break;
            }
            case 20001: {
                this.executeConditioncdaFuncMainScreen(n, hMIViewArray);
                break;
            }
            case 20002: {
                this.executeConditioncdaMainScreen(n, hMIViewArray);
                break;
            }
            case 20117: {
                this.executeConditioncdaMainNoSubtitleScreen(n, hMIViewArray);
                break;
            }
            case 20112: {
                this.executeConditiondataFolderAllScreen(n, hMIViewArray);
                break;
            }
            case 20077: {
                this.executeConditiondvdChildlockLevelScreen(n, hMIViewArray);
                break;
            }
            case 20059: {
                this.executeConditiondvdChildlockMainScreen(n, hMIViewArray);
                break;
            }
            case 20075: {
                this.executeConditiondvdChildlockPassErrScreen(n, hMIViewArray);
                break;
            }
            case 20076: {
                this.executeConditiondvdChildlockPassOkScreen(n, hMIViewArray);
                break;
            }
            case 20083: {
                this.executeConditionmediaAuxSetupLevelScreen(n, hMIViewArray);
                break;
            }
            case 20115: {
                this.executeConditionmediaAvNormSelectScreen(n, hMIViewArray);
                break;
            }
            case 20103: {
                this.executeConditionmediaCdaSetupMainScreen(n, hMIViewArray);
                break;
            }
            case 20091: {
                this.executeConditionmediaComprPictureFormatSelectScreen(n, hMIViewArray);
                break;
            }
            case 20025: {
                this.executeConditionmediaDataSetupScreen(n, hMIViewArray);
                break;
            }
            case 20093: {
                this.executeConditionmediaDvdAudioSelectScreen(n, hMIViewArray);
                break;
            }
            case 20090: {
                this.executeConditionmediaDvdPictureFormatSelectScreen(n, hMIViewArray);
                break;
            }
            case 20092: {
                this.executeConditionmediaDvdSubtitleSelectScreen(n, hMIViewArray);
                break;
            }
            case 20032: {
                this.executeConditionmediaExtSetupMainScreen(n, hMIViewArray);
                break;
            }
            case 20111: {
                this.executeConditionmediaFastscrollScreen(n, hMIViewArray);
                break;
            }
            case 20042: {
                this.executeConditionmediaMVChildlockErrorScreen(n, hMIViewArray);
                break;
            }
            case 20129: {
                this.executeConditionmediaMVChildlockErrorNoLevelScreen(n, hMIViewArray);
                break;
            }
            case 20041: {
                this.executeConditionmediaMVConnErrScreen(n, hMIViewArray);
                break;
            }
            case 20121: {
                this.executeConditionmediaMVConnErrOverCurrentScreen(n, hMIViewArray);
                break;
            }
            case 20038: {
                this.executeConditionmediaMVEmptyScreen(n, hMIViewArray);
                break;
            }
            case 20118: {
                this.executeConditionmediaMVErrorDeletionScreen(n, hMIViewArray);
                break;
            }
            case 20037: {
                this.executeConditionmediaMVErrorImportScreen(n, hMIViewArray);
                break;
            }
            case 20081: {
                this.executeConditionmediaMVHddEmptyScreen(n, hMIViewArray);
                break;
            }
            case 20034: {
                this.executeConditionmediaMVLoadErrorScreen(n, hMIViewArray);
                break;
            }
            case 20035: {
                this.executeConditionmediaMVNodevScreen(n, hMIViewArray);
                break;
            }
            case 20036: {
                this.executeConditionmediaMVNofilesScreen(n, hMIViewArray);
                break;
            }
            case 20120: {
                this.executeConditionmediaMVNotSupportedScreen(n, hMIViewArray);
                break;
            }
            case 20039: {
                this.executeConditionmediaMVRegionErrorScreen(n, hMIViewArray);
                break;
            }
            case 20040: {
                this.executeConditionmediaMVRegionError2Screen(n, hMIViewArray);
                break;
            }
            case 20031: {
                this.executeConditionmediaMvAuxMainScreen(n, hMIViewArray);
                break;
            }
            case 20065: {
                this.executeConditionmediaMvCdaRptScreen(n, hMIViewArray);
                break;
            }
            case 20058: {
                this.executeConditionmediaMvComprVidFuncScreen(n, hMIViewArray);
                break;
            }
            case 20102: {
                this.executeConditionmediaMvComprVidSetupScreen(n, hMIViewArray);
                break;
            }
            case 20050: {
                this.executeConditionmediaMvDdtFuncMainScreen(n, hMIViewArray);
                break;
            }
            case 20072: {
                this.executeConditionmediaMvDdtRptScreen(n, hMIViewArray);
                break;
            }
            case 20084: {
                this.executeConditionmediaMvDeleteAbortScreen(n, hMIViewArray);
                break;
            }
            case 20085: {
                this.executeConditionmediaMvDeleteBackgroundScreen(n, hMIViewArray);
                break;
            }
            case 20087: {
                this.executeConditionmediaMvDeleteConfirmScreen(n, hMIViewArray);
                break;
            }
            case 20104: {
                this.executeConditionmediaMvDeleteFolderScreen(n, hMIViewArray);
                break;
            }
            case 20086: {
                this.executeConditionmediaMvDeleteRunScreen(n, hMIViewArray);
                break;
            }
            case 20088: {
                this.executeConditionmediaMvDeleteSelectScreen(n, hMIViewArray);
                break;
            }
            case 20060: {
                this.executeConditionmediaMvDvdSetupChildlockScreen(n, hMIViewArray);
                break;
            }
            case 20071: {
                this.executeConditionmediaMvDvdSetupChildlockPassInputErr1Screen(n, hMIViewArray);
                break;
            }
            case 20070: {
                this.executeConditionmediaMvDvdSetupChildlockPassInputErr2Screen(n, hMIViewArray);
                break;
            }
            case 20056: {
                this.executeConditionmediaMvDvdSetupMainScreen(n, hMIViewArray);
                break;
            }
            case 20073: {
                this.executeConditionmediaMvDvdaFuncMainScreen(n, hMIViewArray);
                break;
            }
            case 20066: {
                this.executeConditionmediaMvDvdaMain1Screen(n, hMIViewArray);
                break;
            }
            case 20067: {
                this.executeConditionmediaMvDvdaMain2Screen(n, hMIViewArray);
                break;
            }
            case 20074: {
                this.executeConditionmediaMvDvdaRptScreen(n, hMIViewArray);
                break;
            }
            case 20051: {
                this.executeConditionmediaMvFileinfo1Screen(n, hMIViewArray);
                break;
            }
            case 20052: {
                this.executeConditionmediaMvFileinfo2Screen(n, hMIViewArray);
                break;
            }
            case 20054: {
                this.executeConditionmediaMvFileinfo3Screen(n, hMIViewArray);
                break;
            }
            case 20053: {
                this.executeConditionmediaMvFileinfoWaitScreen(n, hMIViewArray);
                break;
            }
            case 20080: {
                this.executeConditionmediaMvImportScreen(n, hMIViewArray);
                break;
            }
            case 20062: {
                this.executeConditionmediaMvImportNospaceScreen(n, hMIViewArray);
                break;
            }
            case 20119: {
                this.executeConditionmediaMvImportPassRunningScreen(n, hMIViewArray);
                break;
            }
            case 20063: {
                this.executeConditionmediaMvImportRunScreen(n, hMIViewArray);
                break;
            }
            case 20082: {
                this.executeConditionmediaMvImportRun2Screen(n, hMIViewArray);
                break;
            }
            case 20064: {
                this.executeConditionmediaMvImportRun3Screen(n, hMIViewArray);
                break;
            }
            case 20061: {
                this.executeConditionmediaMvImportSelect1Screen(n, hMIViewArray);
                break;
            }
            case 20033: {
                this.executeConditionmediaMvLoadScreen(n, hMIViewArray);
                break;
            }
            case 20014: {
                this.executeConditionmediaMvVideoFullscrDiscScreen(n, hMIViewArray);
                break;
            }
            case 20046: {
                this.executeConditionmediaMvVideoFuncMainScreen(n, hMIViewArray);
                break;
            }
            case 20048: {
                this.executeConditionmediaMvVideoMain1Screen(n, hMIViewArray);
                break;
            }
            case 20049: {
                this.executeConditionmediaMvVideoMain2Screen(n, hMIViewArray);
                break;
            }
            case 20110: {
                this.executeConditionmediaSelectTempScreen(n, hMIViewArray);
                break;
            }
            case 20130: {
                this.executeConditionmediaSetupDeleteWaitScreen(n, hMIViewArray);
                break;
            }
            case 20089: {
                this.executeConditionmediaSetupEntabsScreen(n, hMIViewArray);
                break;
            }
            case 20107: {
                this.executeConditionmediaSetupNtDeleteConfirmScreen(n, hMIViewArray);
                break;
            }
            case 20106: {
                this.executeConditionmediaSetupNtDeleteListScreen(n, hMIViewArray);
                break;
            }
            case 20108: {
                this.executeConditionmediaSetupNtDeleteSelectScreen(n, hMIViewArray);
                break;
            }
            case 20105: {
                this.executeConditionmediaSetupNtPlayScreen(n, hMIViewArray);
                break;
            }
            case 20132: {
                this.executeConditionmediaSlideShowOptionsScreen(n, hMIViewArray);
                break;
            }
            case 20043: {
                this.executeConditionmediaSourcesMainScreen(n, hMIViewArray);
                break;
            }
            case 20100: {
                this.executeConditionmediaTempBtAvrcpErrScreen(n, hMIViewArray);
                break;
            }
            case 20101: {
                this.executeConditionmediaTempDeleteCheckScreen(n, hMIViewArray);
                break;
            }
            case 20097: {
                this.executeConditionmediaTempHddImportCheckScreen(n, hMIViewArray);
                break;
            }
            case 20099: {
                this.executeConditionmediaTempHddImportERRUnexpectedScreen(n, hMIViewArray);
                break;
            }
            case 20096: {
                this.executeConditionmediaTempHddImportErrScreen(n, hMIViewArray);
                break;
            }
            case 20098: {
                this.executeConditionmediaTempHddImportSuccessScreen(n, hMIViewArray);
                break;
            }
            case 20113: {
                this.executeConditionmediaTvDisclaimerScreen(n, hMIViewArray);
                break;
            }
            case 20125: {
                this.executeConditionmediaTvFuncDNoPictureScreen(n, hMIViewArray);
                break;
            }
            case 20068: {
                this.executeConditionmediaTvFuncEpgMainScreen(n, hMIViewArray);
                break;
            }
            case 20069: {
                this.executeConditionmediaTvFuncEpgStationScreen(n, hMIViewArray);
                break;
            }
            case 20078: {
                this.executeConditionmediaTvFuncTtNoPictureScreen(n, hMIViewArray);
                break;
            }
            case 20095: {
                this.executeConditionmediaTvNormSelectScreen(n, hMIViewArray);
                break;
            }
            case 20010: {
                this.executeConditionmediaUnavailableScreen(n, hMIViewArray);
                break;
            }
            case 20016: {
                this.executeConditionpictureSetBrightnessScreen(n, hMIViewArray);
                break;
            }
            case 20018: {
                this.executeConditionpictureSetColourScreen(n, hMIViewArray);
                break;
            }
            case 20017: {
                this.executeConditionpictureSetContrastScreen(n, hMIViewArray);
                break;
            }
            case 20019: {
                this.executeConditionpictureSetTintScreen(n, hMIViewArray);
                break;
            }
            case 20127: {
                this.executeConditiontempTvEwsScreen(n, hMIViewArray);
                break;
            }
            case 20128: {
                this.executeConditiontempTvEwsPrefecturesScreen(n, hMIViewArray);
                break;
            }
            case 20020: {
                this.executeConditiontvFuncMainScreen(n, hMIViewArray);
                break;
            }
            case 20124: {
                this.executeConditiontvFuncMainChinaScreen(n, hMIViewArray);
                break;
            }
            case 20123: {
                this.executeConditiontvFuncMainJapanScreen(n, hMIViewArray);
                break;
            }
            case 20109: {
                this.executeConditiontvMediaAudioSelectScreen(n, hMIViewArray);
                break;
            }
            case 20029: {
                this.executeConditiontvMemoryLoadScreen(n, hMIViewArray);
                break;
            }
            case 20030: {
                this.executeConditiontvMemorySaveScreen(n, hMIViewArray);
                break;
            }
            case 20013: {
                this.executeConditiontvPlayScreen(n, hMIViewArray);
                break;
            }
            case 20116: {
                this.executeConditiontvPlayRadioScreen(n, hMIViewArray);
                break;
            }
            case 20012: {
                this.executeConditiontvSelectScreen(n, hMIViewArray);
                break;
            }
            case 20015: {
                this.executeConditiontvSetupMainScreen(n, hMIViewArray);
                break;
            }
            case 20028: {
                this.executeConditiontvSetupMemoryConfirmScreen(n, hMIViewArray);
                break;
            }
            case 20027: {
                this.executeConditiontvSetupMemoryListScreen(n, hMIViewArray);
                break;
            }
            case 20026: {
                this.executeConditiontvSetupMemorySelectScreen(n, hMIViewArray);
                break;
            }
            case 20122: {
                this.executeConditiontvUpdateScreen(n, hMIViewArray);
                break;
            }
            case 20047: {
                this.executeConditionvideoPlayDvdvScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditiondELETEMEREFTEMPLATEScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionavNoPictureScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionavPlayScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateAvPlayScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateAvPlayScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateAvPlayScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateAvPlayScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionavSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionavSetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateAvSetupMainScreenAvNormHideINJPCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 20063: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateAvSetupMainScreenTintGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncdaFuncMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenCdMixDisable4Condition());
                break;
            }
            case 20003: {
                ((ButtonWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSouthEmptyDisabledMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenBackwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSeekBackwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenRepeatDisable6Condition());
                ((ButtonWidget)hMIViewArray[4]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSouthEmptyMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[5]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenCdMixDisable4Condition());
                ((ButtonWidget)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSeekForwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[7]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenForwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[8]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenPlayMediadisableFunctionWheelButtonCondition());
                break;
            }
            case 20024: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenRepeatDisable6Condition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20031: {
                ((ButtonWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSouthEmptyDisabledMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenBackwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSeekBackwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenRepeatDisable6Condition());
                ((ButtonWidget)hMIViewArray[4]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSouthEmptyMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[5]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenCdMixDisable4Condition());
                ((ButtonWidget)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSeekForwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[7]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenForwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[8]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenPlayMediadisableFunctionWheelButtonCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncdaMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncdaMainNoSubtitleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaMainNoSubtitleScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaMainNoSubtitleScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiondataFolderAllScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20038: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDataFolderAllScreenChoiceImageCellHideCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20102: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDataFolderAllScreenMediaNameHideCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateDataFolderAllScreenMediaTypeHideCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateDataFolderAllScreenFoldernameHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateDataFolderAllScreenChoiceImageCellHideCondition());
                break;
            }
            case 20117: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDataFolderAllScreenScanningIconScanningActiveCondition());
                break;
            }
            case 20134: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDataFolderAllScreenMediaNameHideCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateDataFolderAllScreenMediaTypeHideCondition());
                break;
            }
            case 20153: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDataFolderAllScreenNoFIlesLabelHide1122Condition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20354: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDataFolderAllScreenScanningIconScanningActiveCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiondvdChildlockLevelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondvdChildlockMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondvdChildlockPassErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondvdChildlockPassOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaAuxSetupLevelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaAvNormSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaCdaSetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateMediaCdaSetupMainScreenDeleteFilesNotWithoutHddCondition());
                if (MediaScreenFactory.evaluateMediaCdaSetupMainScreenDeleteMediaNamesHideCondition()) {
                    ((SubmenuWidget)hMIViewArray[3]).setVisible(false);
                } else {
                    ((SubmenuWidget)hMIViewArray[3]).setVisible(false);
                }
                if (MediaScreenFactory.evaluateMediaCdaSetupMainScreenPlayMediaNamesHideCondition()) {
                    ((SubmenuWidget)hMIViewArray[4]).setVisible(false);
                    break;
                }
                ((SubmenuWidget)hMIViewArray[4]).setVisible(false);
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 304: {
                if (MediaScreenFactory.evaluateMediaCdaSetupMainScreenPlayMediaNamesHideCondition()) {
                    ((SubmenuWidget)hMIViewArray[0]).setVisible(false);
                    break;
                }
                ((SubmenuWidget)hMIViewArray[0]).setVisible(false);
                break;
            }
            case 20117: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaCdaSetupMainScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 20160: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaCdaSetupMainScreenDeleteMediaNamesGreyOut18Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaCdaSetupMainScreenPlayMediaNamesListempty2Condition());
                break;
            }
            case 20341: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaCdaSetupMainScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 20353: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaCdaSetupMainScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaCdaSetupMainScreenEntertainmentLoweringHideCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaCdaSetupMainScreenEntertainmentLoweringGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaComprPictureFormatSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaDataSetupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateMediaDataSetupScreenDeleteFilesNotWithoutHddCondition());
                if (MediaScreenFactory.evaluateMediaDataSetupScreenDeleteMediaNamesEOLSDSPresentCondition()) {
                    ((SubmenuWidget)hMIViewArray[3]).setVisible(false);
                } else {
                    ((SubmenuWidget)hMIViewArray[3]).setVisible(false);
                }
                if (MediaScreenFactory.evaluateMediaDataSetupScreenPlayMediaNamesEOLSDSPresentCondition()) {
                    ((SubmenuWidget)hMIViewArray[4]).setVisible(false);
                    break;
                }
                ((SubmenuWidget)hMIViewArray[4]).setVisible(false);
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 304: {
                if (MediaScreenFactory.evaluateMediaDataSetupScreenDeleteMediaNamesEOLSDSPresentCondition()) {
                    ((SubmenuWidget)hMIViewArray[0]).setVisible(false);
                } else {
                    ((SubmenuWidget)hMIViewArray[0]).setVisible(false);
                }
                if (MediaScreenFactory.evaluateMediaDataSetupScreenPlayMediaNamesEOLSDSPresentCondition()) {
                    ((SubmenuWidget)hMIViewArray[1]).setVisible(false);
                    break;
                }
                ((SubmenuWidget)hMIViewArray[1]).setVisible(false);
                break;
            }
            case 20117: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaDataSetupScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 20167: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaDataSetupScreenTrackDisplayNotForAUxorHDDCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(MediaScreenFactory.evaluateMediaDataSetupScreenInputLevelHideCondition());
                break;
            }
            case 20341: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaDataSetupScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 20353: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaDataSetupScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaDataSetupScreenEntertainmentLoweringHideCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaDataSetupScreenEntertainmentLoweringGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaDvdAudioSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaDvdPictureFormatSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaDvdSubtitleSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaExtSetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaFastscrollScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20038: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaFastscrollScreenChoiceImageCellHideCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20102: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaFastscrollScreenMediaNameHideCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateMediaFastscrollScreenMediaTypeHideCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateMediaFastscrollScreenFoldernameHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateMediaFastscrollScreenChoiceImageCellHideCondition());
                break;
            }
            case 20134: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaFastscrollScreenMediaNameHideCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateMediaFastscrollScreenMediaTypeHideCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVChildlockErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20366: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateMediaMVChildlockErrorScreenCancelDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVChildlockErrorNoLevelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVConnErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVConnErrOverCurrentScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVEmptyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVErrorDeletionScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVErrorImportScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVHddEmptyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((ActionWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateMediaMVHddEmptyScreenToiImportHide110Condition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVLoadErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVNodevScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVNofilesScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVNotSupportedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVRegionErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMVRegionError2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvAuxMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvCdaRptScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[4]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvComprVidFuncScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenMixDisabled4Condition());
                break;
            }
            case 20003: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenBackwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenPreviousMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenRepeatDisable6Condition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenMenuMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenMixDisabled4Condition());
                ((ButtonWidget)hMIViewArray[5]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenNextMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenForwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[7]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenPlayMediadisableFunctionWheelButtonCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20031: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenBackwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenPreviousMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenRepeatDisable6Condition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenMenuMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenMixDisabled4Condition());
                ((ButtonWidget)hMIViewArray[5]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenNextMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenForwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[7]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenPlayMediadisableFunctionWheelButtonCondition());
                break;
            }
            case 20041: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidFuncScreenRepeatDisable6Condition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvComprVidSetupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateMediaMvComprVidSetupScreenDeleteFilesNotWithoutHdd2Condition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 20117: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidSetupScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 20167: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateMediaMvComprVidSetupScreenInputLevelHideCondition());
                break;
            }
            case 20341: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidSetupScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 20353: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidSetupScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvComprVidSetupScreenEntertainmentLoweringHideCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvComprVidSetupScreenEntertainmentLoweringGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDdtFuncMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenMixDisabled4Condition());
                break;
            }
            case 20003: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenBackwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenPreviousMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenRptDisabled6Condition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenInfoMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenMixDisabled4Condition());
                ((ButtonWidget)hMIViewArray[5]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenNextMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenForwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[7]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenPlayMediadisableFunctionWheelButtonCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20031: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenBackwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenPreviousMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenRptDisabled6Condition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenInfoMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenMixDisabled4Condition());
                ((ButtonWidget)hMIViewArray[5]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenNextMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenForwardMediadisableFunctionWheelButtonCondition());
                ((ButtonWidget)hMIViewArray[7]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenPlayMediadisableFunctionWheelButtonCondition());
                break;
            }
            case 20041: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenRptDisabled6Condition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20139: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenMixDisabled4Condition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenRptDisabled6Condition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateMediaMvDdtFuncMainScreenMixDisabled4Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDdtRptScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[4]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDeleteAbortScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDeleteBackgroundScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDeleteConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDeleteFolderScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20178: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvDeleteFolderScreenFolderTransferFOlderDepthVisible2Condition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDeleteRunScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDeleteSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDvdSetupChildlockScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDvdSetupChildlockPassInputErr1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDvdSetupChildlockPassInputErr2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDvdSetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenDeleteFilesOnlyWithHddCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 20075: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenAudioTrackGreyOutAudioTrackCondition());
                break;
            }
            case 20076: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenSubtitleGreyOutSubtitleCondition());
                break;
            }
            case 20117: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 20188: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenChildLockGreyout52Condition());
                break;
            }
            case 20302: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenColourSop2Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenContrastSop2Condition());
                ((RotaryActionWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenBrightnessSop2Condition());
                ((SubmenuWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenSubtitleSop2featureCondition());
                ((SubmenuWidget)hMIViewArray[4]).setVisible(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenAudioTrackSop2featureCondition());
                break;
            }
            case 20341: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 20353: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenDeleteFilesGreyOutCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenEntertainmentLoweringHideCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdSetupMainScreenEntertainmentLoweringGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDvdaFuncMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenMixGreyOutMixModeCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20031: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenBackwardGreyOutDvdaNextCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenPreviousDisablePrevTrackCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenRptGreyOutRptCondition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenInfoGreyOutInfoCondition());
                ((ButtonWidget)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenMixGreyOutMixModeCondition());
                ((ButtonWidget)hMIViewArray[5]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenNextGreyOutNextTrackCondition());
                ((ButtonWidget)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenForwardGreyOutSeekForwardCondition());
                ((ButtonWidget)hMIViewArray[7]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenPlayGreyOutPPlayPauseCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20080: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenInfoGreyOutInfoCondition());
                break;
            }
            case 20082: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenMixGreyOutMixModeCondition());
                break;
            }
            case 20083: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenNextGreyOutNextTrackCondition());
                break;
            }
            case 20084: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenPlayGreyOutPPlayPauseCondition());
                break;
            }
            case 20085: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenPreviousDisablePrevTrackCondition());
                break;
            }
            case 20087: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenRptGreyOutRptCondition());
                break;
            }
            case 20088: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenBackwardGreyOutDvdaNextCondition());
                break;
            }
            case 20089: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvDvdaFuncMainScreenForwardGreyOutSeekForwardCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDvdaMain1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((ChoiceImageCellWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[6]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDvdaMain2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((ChoiceImageCellWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[6]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvDvdaRptScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[4]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvFileinfo1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20286: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvFileinfo1ScreenTrackHide4Condition());
                break;
            }
            case 20290: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvFileinfo1ScreenPlaytimeHide8Condition());
                break;
            }
            case 20291: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvFileinfo1ScreenBitrateHide9Condition());
                break;
            }
            case 20292: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvFileinfo1ScreenSamplingrateHide10Condition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvFileinfo2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20286: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvFileinfo2ScreenTrackHide4Condition());
                break;
            }
            case 20290: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvFileinfo2ScreenPlaytimeHide8Condition());
                break;
            }
            case 20291: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvFileinfo2ScreenBitrateHide9Condition());
                break;
            }
            case 20292: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvFileinfo2ScreenSamplingrateHide10Condition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvFileinfo3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvFileinfoWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvImportScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWLabelNoHddLabelCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWNoHddCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateMediaMvImportScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateMediaMvImportScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateMediaMvImportScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateMediaMvImportScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20178: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvImportScreenFolderTransferFOlderDepthVisibleCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvImportNospaceScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWLabelNoHddLabelCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWNoHddCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((ChoiceImageCellWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvImportPassRunningScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvImportPassRunningScreenSkNWLabelNoHddLabelCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvImportPassRunningScreenSkNWNoHddCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((ChoiceImageCellWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvImportRunScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWLabelNoHddLabelCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWNoHddCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((ChoiceImageCellWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvImportRun2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWLabelNoHddLabelCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWNoHddCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((ChoiceImageCellWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvImportRun3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWLabelNoHddLabelCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWNoHddCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((ChoiceImageCellWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvImportSelect1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWLabelNoHddLabelCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvImportSelect1ScreenSkNWNoHddCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((ChoiceImageCellWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvLoadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvVideoFullscrDiscScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvVideoFuncMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20031: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenBackwardGreyOutBackwardCondition());
                ((ButtonWidget)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenPreviousGreyOutPrevCondition());
                ((ButtonWidget)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenExitGreyOutExitCondition());
                ((ButtonWidget)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenMenuGreyOut4Condition());
                ((ButtonWidget)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenCameraGreyoutCondition());
                ((ButtonWidget)hMIViewArray[5]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenNextGreyOut3Condition());
                ((ButtonWidget)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenForwardGreyOut2Condition());
                ((ButtonWidget)hMIViewArray[7]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenPlayGreyOut1Condition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20224: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenBackwardGreyOutBackwardCondition());
                break;
            }
            case 20226: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenCameraGreyoutCondition());
                break;
            }
            case 20227: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenForwardGreyOut2Condition());
                break;
            }
            case 20228: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenMenuGreyOut4Condition());
                break;
            }
            case 20229: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenNextGreyOut3Condition());
                break;
            }
            case 20230: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenPlayGreyOut1Condition());
                break;
            }
            case 20231: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenPreviousGreyOutPrevCondition());
                break;
            }
            case 20247: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaMvVideoFuncMainScreenExitGreyOutExitCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvVideoMain1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaMvVideoMain2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSelectTempScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSetupDeleteWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSetupEntabsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 100022: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateMediaSetupEntabsScreenInputLevelGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSetupNtDeleteConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSetupNtDeleteListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSetupNtDeleteSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSetupNtPlayScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSlideShowOptionsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[4]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaSourcesMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTempBtAvrcpErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTempDeleteCheckScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTempHddImportCheckScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTempHddImportERRUnexpectedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTempHddImportErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTempHddImportSuccessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTvDisclaimerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelMemoryOnlyTVCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWLabelHideifnohddnotvorTVCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[6]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateCdaFuncMainScreenSkNWNohddforimportCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTvFuncDNoPictureScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTvFuncEpgMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTvFuncEpgStationScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTvFuncTtNoPictureScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionmediaTvNormSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaUnavailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionpictureSetBrightnessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionpictureSetColourScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionpictureSetContrastScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionpictureSetTintScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontempTvEwsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontempTvEwsPrefecturesScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontvFuncMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20192: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateTvFuncMainScreenEpgGreyout43Condition());
                break;
            }
            case 20213: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateTvFuncMainScreenTtGreyout47Condition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontvFuncMainChinaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20192: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateTvFuncMainChinaScreenEpgGreyout43Condition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontvFuncMainJapanScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20192: {
                ((ButtonWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateTvFuncMainJapanScreenEpgGreyout43Condition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontvMediaAudioSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontvMemoryLoadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontvMemorySaveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontvPlayScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateTvPlayScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateTvPlayScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateTvPlayScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateTvPlayScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontvPlayRadioScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateTvPlayRadioScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateTvPlayRadioScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateTvPlayRadioScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateTvPlayRadioScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontvSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ActionWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateTvSelectScreenAsiaUpdateListHUVariantAsiaCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontvSetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((ComboBoxWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateTvSetupMainScreenTtZoomHUVariantAsiaCondition());
                ((ComboBoxWidget)hMIViewArray[3]).setVisible(!MediaScreenFactory.evaluateTvSetupMainScreenTraceChannelHUVariantAsiaCondition());
                ((RotaryActionWidget)hMIViewArray[4]).setVisible(!MediaScreenFactory.evaluateTvSetupMainScreenTintInvisibleinjpCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 20063: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!MediaScreenFactory.evaluateTvSetupMainScreenTintGreyout42Condition());
                break;
            }
            case 20357: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateTvSetupMainScreenDebugJumpToTTShowCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontvSetupMemoryConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontvSetupMemoryListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontvSetupMemorySelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!MediaScreenFactory.evaluateDELETEMEREFTEMPLATEScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontvUpdateScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateCdaFuncMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!MediaScreenFactory.evaluateCdaMainScreenSkSWLabelHideForAuxCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!MediaScreenFactory.evaluateCdaMainScreenSkSWDisableForAUxCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateCdaFuncMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!MediaScreenFactory.evaluateCdaFuncMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionvideoPlayDvdvScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(MediaScreenFactory.evaluateVideoPlayDvdvScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (MediaScreenFactory.evaluateVideoPlayDvdvScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (MediaScreenFactory.evaluateVideoPlayDvdvScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (MediaScreenFactory.evaluateVideoPlayDvdvScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 20065: {
                ((DecoratorWidget)hMIViewArray[0]).setVisible(!MediaScreenFactory.evaluateVideoPlayDvdvScreenDecoratorHideIfBlockedCondition());
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[45];
    }
}

