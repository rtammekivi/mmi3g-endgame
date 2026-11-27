/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.renderer;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.development.config.RendererConfigFactory;
import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.manager.ResMan;
import de.audi.tghu.development.renderer.ScreenRenderer;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import fi.hybrid.a2dg.SolidPaint;
import java.io.InputStream;

public class DevelopmentScreenFactory
extends AbstractScreenFactory {
    private static ATIPFont font1;
    private static ATIPFont[] fontArray1;
    private SolidPaint paint1;
    private SolidPaint paint2;
    private SolidPaint paint3;
    private SolidPaint paint4;
    private SolidPaint[] paintArray1;
    private static final String[] textsDeutsch;
    private static final String[] textsEnglisch;
    private String[] currentTexts = textsDeutsch;
    private static final String[] images;
    private static final int SIZE = 2;
    private static final int MODULE_ID = 16;
    private static ATIPFont fontLatin;
    private static DevelopmentScreenFactory screenFactory;

    private DevelopmentScreenFactory() {
        super(16, 2);
    }

    public static DevelopmentScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new DevelopmentScreenFactory();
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

    public String getText(int n) {
        return this.currentTexts[n - 167000];
    }

    public void setLanguage(int n) {
        if (n == 0) {
            this.currentTexts = textsDeutsch;
            return;
        }
        if (n == 1) {
            this.currentTexts = textsEnglisch;
            return;
        }
    }

    public String getName() {
        return "HMIDevelopment";
    }

    public InputStream getImageInputStream(int n) {
        try {
            return this.getClass().getClassLoader().getResource("images/" + images[n - 168000]).openStream();
        }
        catch (Exception exception) {
            Framework.getLogChannel("ScreenFactory").log(10000, "Error getting image input stream for image id " + n + ": " + exception.getMessage(), (Throwable)exception);
            return null;
        }
    }

    protected Screen createScreen(int n) {
        switch (n) {
            case 160001: {
                return this.mainScreen();
            }
        }
        return this.createDefaultScreen(n);
    }

    private Screen mainScreen() {
        ScreenRenderer screenRenderer = ScreenRenderer.getInstance();
        screenRenderer.setModelID(161000);
        ScreenWidget screenWidget = new ScreenWidget(160001);
        HMITerminalImpl hMITerminalImpl = ResMan.getInstance().getTerminal();
        RendererConfigIFC rendererConfigIFC = RendererConfigFactory.getRendererConfig(hMITerminalImpl);
        font1 = hMITerminalImpl.getFontLoader().getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, rendererConfigIFC.getFONT_SIZE());
        fontArray1 = new ATIPFont[]{font1};
        fontLatin = hMITerminalImpl.getFontLoader().getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, rendererConfigIFC.getFONT_SIZE());
        screenWidget.setFonts(fontArray1);
        this.paint1 = ResMan.getInstance().newSolidPaint(0, -16777216, true);
        this.paint2 = ResMan.getInstance().newSolidPaint(0, -65536, true);
        this.paint3 = ResMan.getInstance().newSolidPaint(0, -8355712, true);
        this.paint4 = ResMan.getInstance().newSolidPaint(0, -1, true);
        this.paintArray1 = new SolidPaint[]{this.paint1, this.paint2, this.paint3, this.paint4};
        screenWidget.setPaints(this.paintArray1);
        screenWidget.add(screenRenderer);
        screenWidget.setViews(new HMIView[]{screenRenderer});
        return screenWidget;
    }

    public ATIPFont getFont() {
        return fontLatin;
    }

    static {
        textsDeutsch = new String[0];
        textsEnglisch = new String[0];
        images = new String[0];
        fontLatin = null;
    }
}

