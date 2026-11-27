// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.modelaccess.LabelModelGUI;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import java.util.ArrayList;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Bitmap;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.Statistics;

public class DecoratorWidget extends AbstractWidget implements AnimationListener
{
    private static final int IMAGE_VIEWER_DEPTH = 555;
    private static final int TEXT_VIEWER_DEPTH = 777;
    private static final int ANIMATION_TESTER_DEPTH = 999;
    private static final int STATISTIC_DEPTH = 666;
    private static final String SD_CARD_IMAGE_PATH1 = "/mnt/sdcard10t6/testbild.png";
    private static final String SD_CARD_IMAGE_PATH2 = "/mnt/sdcard20t6/testbild.png";
    private static final String SD_CARD_TEXT_PATH = "/mnt/sdcard10t6/fonttest.txt";
    private Bitmap customBitmap;
    private String bitmapPath;
    private TextElement[] textElements;
    private ArrayList createdFonts;
    private Animation testAnimation;
    private boolean moveToTheRight;
    private int counterSwitchContext;
    protected boolean fadeOnAppChange;
    protected int selectedIndex;
    private float scaleFactorX;
    private float scaleFactorY;
    private float rotationAngle;
    private int rotationPivotX;
    private int rotationPivotY;
    protected boolean autoScale;
    
    public DecoratorWidget() {
        this.customBitmap = null;
        this.bitmapPath = null;
        this.textElements = null;
        this.createdFonts = null;
        this.moveToTheRight = true;
        this.counterSwitchContext = 0;
        this.fadeOnAppChange = false;
        this.selectedIndex = 0;
        this.scaleFactorX = 1.0f;
        this.scaleFactorY = 1.0f;
        this.rotationAngle = 0.0f;
        this.rotationPivotX = 0;
        this.rotationPivotY = 0;
        this.autoScale = false;
        super.depth = 100;
    }
    
    public DecoratorWidget(final int n, final int n2, final int n3, final int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }
    
    protected final int getCompositeCount() {
        return 1;
    }
    
    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        if (super.depth == 555) {
            this.loadBitmapFromSD();
        }
        else if (super.depth == 777) {
            this.loadTextFromSD();
        }
        else if (super.depth == 999 && System.getProperty("showTestAnimation") != null) {
            this.testAnimation = hmiTerminalImpl.getAnimationController().getAnimation();
            this.testAnimation.addListener(this);
            this.testAnimation.startDynamicAnimation(0.0f, 100.0f, 8, true, this);
        }
        else if (super.model != null) {
            this.updateValue();
        }
        if (this.fadeOnAppChange) {
            hmiTerminalImpl.getAnimationController().registerWidget(this, 4);
        }
        if (super.multicolorBitmaps != null) {
            final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
        this.setCompositeDirty(0);
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
    }
    
    private void loadTextFromSD() {
        this.createdFonts = new ArrayList();
        InputStreamReader inputStreamReader = null;
        String string = null;
        try {
            char[] cArray = new char[2048];
            FileInputStream fileInputStream = new FileInputStream(SD_CARD_TEXT_PATH);
            inputStreamReader = new InputStreamReader(fileInputStream);
            int n = 0;
            int i = 0;
            int n2 = 0;
            while (n != -1) {
                if (i >= cArray.length) {
                    break;
                }
                n = inputStreamReader.read(cArray, i, cArray.length - i);
                i += n;
                n2 += n;
            }
            if (n2 + 1 > cArray.length) {
                AbstractWidget.logChannel.log(10000, "DecoratorWidget#loadTextFromSD text too long - only %1 characters allowed - cutting output to %1", (long)cArray.length);
                n2 = cArray.length - 1;
            }
            string = new String(cArray, 0, n2 + 1);
        }
        catch (FileNotFoundException fileNotFoundException) {
            AbstractWidget.logChannel.log(10000, "DecoratorWidget#loadTextFromSD file: %1 not found - text cannot be read", (Object)SD_CARD_TEXT_PATH, (Throwable)fileNotFoundException);
        }
        catch (IOException iOException) {
            AbstractWidget.logChannel.log(10000, "DecoratorWidget#loadTextFromSD IOException when trying to read file: %1 - text cannot be read", (Object)SD_CARD_TEXT_PATH, (Throwable)iOException);
        }
        finally {
            if (inputStreamReader != null) {
                try {
                    inputStreamReader.close();
                }
                catch (IOException iOException) {
                    iOException.printStackTrace();
                }
            }
        }
        if (string != null) {
            this.parseFile(string);
        } else {
            AbstractWidget.logChannel.log(10000, "DecoratorWidget#loadTextFromSD nothing to parse");
        }
    }
    
    private void parseFile(final String s) {
        int n = 1;
        int index = 0;
        int n2 = 0;
        for (int i = 0; i < 8; ++i) {
            index = s.indexOf(10, index);
            if (index == -1) {
                break;
            }
            ++index;
            ++n;
        }
        this.textElements = new TextElement[n];
        int j = 0;
        while (j < 8) {
            index = s.indexOf(10, n2);
            if (index == -1) {
                if (n2 != s.length()) {
                    this.parseLine(j, s.substring(n2, s.length()));
                    break;
                }
                break;
            }
            else {
                this.parseLine(j, s.substring(n2, index));
                n2 = index + 1;
                ++j;
            }
        }
    }
    
    private void parseLine(int n, String string) {
        int n2 = 0;
        int n3 = 0;
        String string2 = "";
        int n4 = 0;
        int n5 = 10;
        String string3 = "";
        if (string.length() > 5) {
            try {
                for (int i = 0; i < 4; ++i) {
                    n2 = string.indexOf(47, n3);
                    if (n2 == -1) {
                        n2 = string.length();
                    }
                    String string4 = string.substring(n3, n2);
                    switch (i) {
                        case 0: {
                            string2 = string4;
                            break;
                        }
                        case 1: {
                            n4 = Integer.parseInt(string4);
                            break;
                        }
                        case 2: {
                            n5 = Integer.parseInt(string4);
                            break;
                        }
                        case 3: {
                            string3 = string4.trim();
                            break;
                        }
                        default:
                    }
                    n3 = n2 + 1;
                }
                try {
                    Font font = this.terminal.getHWGManager().getGraphicsHWG().createFont(string2, n4, n5);
                    this.createdFonts.add(font);
                    this.textElements[n] = this.terminal.getHWGManager().getTextElement(font, string3, -1);
                }
                catch (IllegalArgumentException illegalArgumentException) {
                    AbstractWidget.logChannel.log(10000, "DecoratorWidget#parseLine error while creating font. Name: %1 Style: %2 Size: %3 ", (Object)string2, (long)n4, (long)n5);
                    AbstractWidget.logChannel.log(10000, "DecoratorWidget#parseLine error while creating font ignoring line: %1 ", (long)n);
                }
            }
            catch (NumberFormatException numberFormatException) {
                AbstractWidget.logChannel.log(10000, "DecoratorWidget#parseLine error while paring line number %1 - illegal format. Stacktrace: ", (long)n, (Throwable)numberFormatException);
            }
        }
    }
    
    private void loadBitmapFromSD() {
        this.customBitmap = this.getCustomBitmap("/mnt/sdcard10t6/testbild.png");
        if (this.customBitmap == null) {
            this.customBitmap = this.getCustomBitmap("/mnt/sdcard20t6/testbild.png");
        }
        if (this.customBitmap == null) {
            AbstractWidget.logChannel.log(10000, "DecoratorWidget#connected unable to find bitmap: %1\nor %2\nor bitmap has wrong type.", "/mnt/sdcard10t6/testbild.png", "/mnt/sdcard20t6/testbild.png");
        }
    }
    
    public void disconnecting() {
        this.freeComposites();
        if (super.depth == 555) {
            this.freeBitmap();
        }
        if (super.depth == 777 && this.textElements != null) {
            final HWGManager hwgManager = super.terminal.getHWGManager();
            for (int i = 0; i < this.textElements.length; ++i) {
                if (this.textElements[i] != null) {
                    hwgManager.destroyDrawable(this.textElements[i]);
                }
            }
            this.textElements = null;
            if (this.createdFonts != null) {
                for (int size = this.createdFonts.size(), j = 0; j < size; ++j) {
                    final Font font = (Font)this.createdFonts.get(j);
                    if (font != null) {
                        hwgManager.getGraphicsHWG().destroyFont(font);
                    }
                }
                this.createdFonts = null;
            }
        }
        if (super.depth == 999 && System.getProperty("showTestAnimation") != null) {
            this.testAnimation.stopAnimation();
            super.terminal.getAnimationController().releaseAnimation(this.testAnimation);
            this.testAnimation = null;
            this.counterSwitchContext = 0;
        }
        this.propagateDisconnecting();
    }
    
    private void freeBitmap() {
        if (this.customBitmap != null) {
            super.terminal.getHWGManager().getGraphicsHWG().destroyDrawable(this.customBitmap);
            this.customBitmap = null;
        }
    }
    
    public void setFadingWidget(final boolean fadeOnAppChange) {
        this.fadeOnAppChange = fadeOnAppChange;
    }
    
    public void setVisible(final boolean visible) {
        super.setVisible(visible);
        if (super.composites[0] != null) {
            if (visible) {
                super.terminal.getHWGManager().addDrawable(super.composites[0], super.depth, super.compositeID);
            }
            else {
                super.terminal.getHWGManager().releaseDrawable(super.composites[0], super.compositeID);
            }
        }
        this.setCompositeDirty(0);
    }
    
    public void setEnabled(final boolean enabled) {
        super.setEnabled(enabled);
        this.setCompositeDirty(0);
    }
    
    public void setHighlighted(final boolean highlighted) {
        super.setHighlighted(highlighted);
        this.setCompositeDirty(0);
    }
    
    public void render(RedrawContext redrawContext) {
        this.compositeID = redrawContext.getCompositeID();
        if (this.depth == 555) {
            this.renderImageViewerImage(redrawContext);
        } else if (this.depth == 777) {
            this.renderTextViewer(redrawContext);
        } else if (this.compositeDirty[0]) {
            if (this.depth == 999 && System.getProperty("showTestAnimation") == null) {
                AbstractWidget.logChannel.log(1000000, "DecoratorWidget#render animation will only be shown if property 'showTestAnimation' is set");
            } else {
                Composite composite = this.initializeDefaultComposite(redrawContext, this.depth);
                composite.clearDrawables();
                composite.setPosition(this.x, this.y);
                if (this.bitmapPath != null) {
                    this.renderCustomBitmap(composite, redrawContext);
                } else {
                    Bitmap bitmap = this.getCurrentBitmap();
                    composite.addDrawable(bitmap, 10);
                    composite.setScale(this.scaleFactorX, this.scaleFactorY);
                    composite.setRotation(this.rotationAngle, this.rotationPivotX, this.rotationPivotY);
                }
            }
        }
    }
    
    private void renderImageViewerImage(final RedrawContext redrawContext) {
        final Composite initializeDefaultComposite = this.initializeDefaultComposite(redrawContext, 50);
        initializeDefaultComposite.clearDrawables();
        if (this.customBitmap != null) {
            initializeDefaultComposite.addDrawable(this.customBitmap, 10);
        }
        else {
            AbstractWidget.logChannel.log(10000, "DecoratorWidget#render bitmap from SD card is null - render nothing");
        }
    }
    
    private void renderTextViewer(final RedrawContext redrawContext) {
        final Composite initializeDefaultComposite = this.initializeDefaultComposite(redrawContext, 50);
        final int n = super.terminal.getLayout().getRowOverall();
        int rowOverall = n;
        if (this.textElements != null) {
            for (int i = 0; i < this.textElements.length; ++i) {
                if (this.textElements[i] != null) {
                    this.textElements[i].setPosition(10, rowOverall);
                    initializeDefaultComposite.addDrawable(this.textElements[i], 10);
                    rowOverall += n;
                }
            }
        }
    }
    
    protected Bitmap getCurrentBitmap() {
        Bitmap bitmap;
        if (this.isChained()) {
            bitmap = this.getBitmap(this.selectedIndex + this.getCurrentVisState());
        }
        else {
            bitmap = this.getBitmap(this.selectedIndex);
        }
        return bitmap;
    }
    
    private void renderCustomBitmap(Composite composite, RedrawContext redrawContext) {
        this.freeBitmap();
        this.customBitmap = this.getCustomBitmap(this.bitmapPath);
        if (this.customBitmap != null) {
            composite.addDrawable(this.customBitmap, 10);
            if (this.autoScale) {
                float f = 1.0f;
                Layout layout = this.terminal.getLayout();
                float f2 = layout.getDistance(1);
                float f3 = layout.getDistance(2);
                float f4 = 1.0f;
                float f5 = 1.0f;
                float f6 = this.customBitmap.getWidth();
                float f7 = this.customBitmap.getHeight();
                if (f6 > f2) {
                    f4 = f2 / f6;
                }
                if (f7 > f3) {
                    f5 = f3 / f7;
                }
                f = f4 < f5 ? f4 : f5;
                this.customBitmap.setScale(f, f);
                this.customBitmap.setPosition((int)(f2 / 2.0f - f6 * f / 2.0f + 0.5f), (int)(f3 / 2.0f - f7 * f / 2.0f + 0.5f));
            }
        }
    }
    
    private Bitmap getCustomBitmap(String string) {
        try {
            Bitmap bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(1, string, false);
            return bitmap;
        }
        catch (IOException iOException) {
            AbstractWidget.logChannel.log(10000, "DecoratorWidget#getCustomBitmap unable to find bitmap at path: %1 \nor bitmap has wrong type. ", (Object)string);
            return null;
        }
    }
    
    public void processModelUpdateEvent(final ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "DecoratorWidget#processModelUpdateEvent unknown updateType: %1", modelUpdateEvent.getUpdateType());
                break;
            }
        }
    }
    
    protected void updateValue() {
        if (this.model != null) {
            if (this.model.getModelType() == 3) {
                if (this.depth == 666) {
                    String string = ((LabelModelGUI)((Object)this.model)).getText();
                    int n = string.indexOf(45);
                    int n2 = 6;
                    try {
                        n2 = Integer.parseInt(string.substring(0, n));
                    }
                    catch (NumberFormatException numberFormatException) {
                        n2 = 6;
                    }
                    String string2 = string.substring(n + 1);
                    int n3 = this.terminal.getLayout().getDistance(1);
                    Statistics statistics = this.terminal.getStatistics();
                    Font font = statistics.getStatisticFont();
                    String[] stringArray = this.terminal.getStringUtility().wrapText(string2, font, n3, n3);
                    statistics.showStatistics(n2, stringArray, false);
                } else {
                    this.bitmapPath = ((LabelModelGUI)((Object)this.model)).getText();
                    this.setCompositeDirty(0);
                }
            } else {
                AbstractWidget.logChannel.log(10000, "DecoratorWidget#updateValue unknown model type: %1 ", (long)this.model.getModelType());
            }
        }
    }
    
    public void setAutoScale(final boolean autoScale) {
        this.autoScale = autoScale;
    }
    
    public void animate(int n, float f) {
        if (this.depth == 999) {
            ScreenWidget screenWidget;
            if (this.moveToTheRight) {
                this.x += 5;
                if (this.x > 800) {
                    this.moveToTheRight = false;
                }
            } else {
                this.x -= 5;
                if (this.x <= 0) {
                    this.moveToTheRight = true;
                }
            }
            if (this.composites[0] != null) {
                this.composites[0].setPosition(this.x, this.y);
            }
            if ((screenWidget = (ScreenWidget)this.terminal.getAnimationController().getWidget(5)).getScreenType() == 1) {
                if (this.counterSwitchContext % 3 == 0) {
                    if (this.counterSwitchContext % 6 == 0) {
                        AbstractWidget.hmiService.getDisplayManager().switchContext(0, this.terminal.getTerminalID());
                    } else {
                        AbstractWidget.hmiService.getDisplayManager().switchContext(1, this.terminal.getTerminalID());
                    }
                }
                ++this.counterSwitchContext;
            }
        }
    }
    
    public void animationFinished(final int n) {
    }
    
    public void setScaleFactor(final float scaleFactorX, final float scaleFactorY) {
        this.scaleFactorX = scaleFactorX;
        this.scaleFactorY = scaleFactorY;
    }
    
    public void setRotationAngle(final float rotationAngle) {
        this.rotationAngle = rotationAngle;
    }
    
    public void setRotationPivot(final int rotationPivotX, final int rotationPivotY) {
        this.rotationPivotX = rotationPivotX;
        this.rotationPivotY = rotationPivotY;
    }
}
