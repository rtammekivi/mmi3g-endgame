package de.audi.tghu.tone.app.volume.popup;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.PartialPopupWidget;
import de.audi.tghu.hmi.view.PlayBarCellWidget;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;

public class VolumePopupScreen {
    private static final int[] BACKGROUND = new int[]{8604, 8605, 8606, 8607, 8608, 8609, 8610, 8611, 8612};
    private static final int[] BASIC_BACKGROUND = new int[]{8604, 8605, 8606, 8607, 8608, 8609, 8610, 8611, 8612, 8620, 8621, 8622, 8623, 8624, 8625, 8626, 8627, 8628, 8630, 8631, 8632, 8633, 8634, 8635, 8636, 8637, 8638};

    public static Screen create(AbstractScreenFactory screenFactory) {
        boolean basic = VolumePopup.BASIC;
        int[] titles = new int[VolumePopupTexts.UNAVAILABLE - VolumePopupTexts.FIRST];
        for (int i = 0; i < titles.length; ++i) {
            titles[i] = VolumePopupTexts.FIRST + i;
        }
        ChoiceLabelCellWidget title = new ChoiceLabelCellWidget();
        title.setAlignment(2, 0, 0, -1);
        title.setContent(titles);
        title.setModelID(SystemModelBank.VOLUME_POPUP_TITLE_CHOICE);
        LabelCellWidget unavailable = new LabelCellWidget();
        unavailable.setAlignment(2, 0, 0, -1);
        unavailable.setTextId(VolumePopupTexts.UNAVAILABLE);
        ContainerCellWidget titleRow = VolumePopupScreen.row(basic ? 11 : 18, basic);
        titleRow.add(title);
        titleRow.add(unavailable);
        ImageCellWidget speaker = VolumePopupScreen.icon(9127);
        PlayBarCellWidget bar = new PlayBarCellWidget(basic ? 137 : 273);
        bar.setFillOffset(basic ? 1 : 2, basic ? 1 : 2);
        bar.setBitmapFormat(Bitmap.ALPHA);
        bar.setBitmaps(new int[]{8614, 8615, 8616, 8617, 8618, 8619});
        bar.setModelID(SystemModelBank.VOLUME_POPUP_RANGE);
        LabelCellWidget number = new LabelCellWidget();
        number.setAlignment(3, 0, 0, -1);
        number.setFixedWidth(basic ? 26 : 46);
        number.setModelID(SystemModelBank.VOLUME_POPUP_RANGE);
        ImageCellWidget mute = VolumePopupScreen.icon(9128);
        mute.setAlignment(2, 0, basic ? 7 : 8, -1);
        ContainerCellWidget levelRow = VolumePopupScreen.row(basic ? 32 : 63, basic);
        levelRow.add(speaker);
        levelRow.add(bar);
        levelRow.add(number);
        levelRow.add(mute);
        PartialPopupWidget popup;
        if (basic) {
            popup = new PartialPopupWidget(VolumePopup.SCREEN_ID, 0, 176, 400, 63, 20, 3000);
            popup.setFadeType(18);
            popup.setMasks(new float[]{1.0f, 0.1882f, 0.0f});
        } else {
            popup = new PartialPopupWidget(VolumePopup.SCREEN_ID, 0, 352, 800, 126, 40, 3000);
        }
        popup.setScreenFactory(screenFactory);
        popup.setPriority(1200);
        popup.setBitmaps(basic ? BASIC_BACKGROUND : BACKGROUND);
        popup.setFonts(new ATIPFont[]{((HMITerminalImpl)HMITerminalRegistry.getTerminal(0)).getFontLoader().getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, basic ? 16 : 28)});
        popup.setPaints(new SolidPaint[]{new SolidPaint(0xFF000000), new SolidPaint(-1), new SolidPaint(0x4DFFFFFF), new SolidPaint(-1)});
        popup.setViews(new HMIView[]{bar, number, title});
        popup.setConditionWidgets(new int[]{SystemModelBank.VOLUME_POPUP_RANGE, SystemModelBank.VOLUME_POPUP_TITLE_CHOICE, SystemModelBank.VOLUME_POPUP_DISABLED_CHOICE}, new AbstractWidget[][]{{number, mute}, {number, mute}, {title, unavailable, speaker, bar, number, mute}});
        popup.add(titleRow);
        popup.add(levelRow);
        return popup;
    }

    public static void executeCondition(int n, HMIView[] views) {
        if (n == SystemModelBank.VOLUME_POPUP_DISABLED_CHOICE) {
            boolean disabled = VolumePopupScreen.choice(n) == 1;
            ((AbstractWidget)views[0]).setVisible(!disabled);
            ((AbstractWidget)views[1]).setVisible(disabled);
            for (int i = 2; i < views.length; ++i) {
                ((AbstractWidget)views[i]).setEnabled(!disabled);
            }
        } else {
            boolean muted = ((RangeModelGUI)(VolumePopupScreen.model(SystemModelBank.VOLUME_POPUP_RANGE))).getValue() == 0 && VolumePopupScreen.choice(SystemModelBank.VOLUME_POPUP_TITLE_CHOICE) == 0;
            ((AbstractWidget)views[0]).setVisible(!muted);
            ((AbstractWidget)views[1]).setVisible(muted);
        }
    }

    private static Object model(int n) {
        return Framework.getHMIService().getModel(n);
    }

    private static int choice(int n) {
        return ((ChoiceModelGUI)(VolumePopupScreen.model(n))).getValue();
    }

    private static ContainerCellWidget row(int y, boolean basic) {
        ContainerCellWidget row = new ContainerCellWidget(0, y, basic ? 400 : 800, basic ? 23 : 45);
        row.setAlignment(2, 0, 0, 0);
        row.setCellSpacing(basic ? 8 : 15);
        return row;
    }

    private static ImageCellWidget icon(int bitmap) {
        ImageCellWidget icon = new ImageCellWidget();
        icon.setAlignment(2, 0, 0, -1);
        icon.setColorStateChange();
        icon.setBitmapFormat(Bitmap.ALPHA);
        icon.setBitmaps(new int[]{bitmap});
        return icon;
    }
}
