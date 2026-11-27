// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.renderer;

import de.audi.tghu.development.util.DirectoryScanner;
import fi.hybrid.hwg.Drawable;
import java.io.IOException;
import java.io.File;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.tghu.development.manager.LogMan;
import de.audi.tghu.development.manager.ResMan;
import fi.hybrid.hwg.Bitmap;
import de.audi.tghu.development.model.ScreenModel;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.Composite;
import de.audi.tghu.development.renderer.ScreenInfo;
import de.audi.tghu.development.renderer.ScreenRenderer;

public class SlideShowScreen
{
    private Composite fullScreen;
    private Graphics hwg;
    private ScreenRenderer screenRenderer;
    private ScreenModel screenModel;
    private static SlideShowScreen slideShowScreen;
    private static final String SRC_PATH = "sdcard*/slideshow/*.png";
    private int fCurrentIdx;
    private String[] fImages;
    int numberOfImages;
    private Bitmap hgBitmap;
    
    public static SlideShowScreen getInstance(final ScreenRenderer screenRenderer) {
        if (SlideShowScreen.slideShowScreen == null) {
            SlideShowScreen.slideShowScreen = new SlideShowScreen(screenRenderer);
        }
        return SlideShowScreen.slideShowScreen;
    }
    
    private SlideShowScreen(final ScreenRenderer screenRenderer) {
        this.fullScreen = null;
        this.hwg = ResMan.getInstance().getHWG();
        this.screenRenderer = null;
        this.screenModel = null;
        this.fCurrentIdx = 0;
        this.fImages = null;
        this.hgBitmap = null;
        this.screenRenderer = screenRenderer;
    }
    
    public void initialize() throws Exception {
        this.screenModel = new SlideShowScreenModel(8999);
        this.fullScreen = this.screenRenderer.getFullScreen();
        this.screenModel.setScreenName("SlideShow");
        if (this.hgBitmap != null) {
            LogMan.log("SlideShowScreen: hgBitmap not null on entry!");
            this.hgBitmap = null;
        }
        final int n = (this.screenRenderer.screenStack.size() == 0) ? 0 : ((ScreenInfo)this.screenRenderer.screenStack.peek()).screenId;
        if (n == this.screenModel.getScreenId()) {
            return;
        }
        if (this.screenRenderer.currentScreen != null) {
            this.screenRenderer.currentScreen.model.leave();
            this.screenRenderer.screenStack.push(this.screenRenderer.currentScreen);
        }
        synchronized (this.screenRenderer.screenInfoMutex) {
            this.screenRenderer.currentScreen = new ScreenInfo(this.screenModel);
        }
    }
    
    public ScreenModel getScreenModel() {
        return this.screenModel;
    }
    
    public void keyPressed(final KeyEvent keyEvent) {
        LogMan.log(9, "KeyEvent in SlideShowScreen: " + keyEvent.getKeyCode());
        switch (keyEvent.getKeyCode()) {
            case 9:
            case 10: {
                LogMan.log(9, "showPreviousImage()");
                this.showPreviousImage();
                break;
            }
            case 11:
            case 12: {
                LogMan.log(9, "showNextImage()");
                this.showNextImage();
                break;
            }
        }
    }
    
    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        String string = wheelButtonEvent.getDirection() == 0 ? "right" : "left";
        LogMan.log(9, "KeyTurned in SlideShowScreen: " + wheelButtonEvent.getClickCount() + " times " + string);
    }
    
    private void showImage(final int n) throws IOException {
        synchronized (this) {
            if (this.fImages == null || n < 0 || n >= this.fImages.length) {
                return;
            }
            final File file = new File(this.fImages[n]);
            LogMan.log("loading image from " + file.getAbsolutePath() + "...");
            if (file.exists() && file.canRead()) {
                this.createBitmap(file.getAbsolutePath());
            }
        }
    }
    
    private void createBitmap(String str) throws IOException {
        destroyBitmap();
        synchronized (this) {
            this.hgBitmap = this.hwg.createBitmap(1, str, false);
            this.hgBitmap.setPosition(0, 0);
            this.screenRenderer.getFullScreen().addDrawable(this.hgBitmap, 0);
        }
    }
    
    public void destroyBitmap() {
        LogMan.log("SlideShow.destroyBitmap();");
        synchronized (this) {
            if (this.hgBitmap != null) {
                LogMan.log("SlideShow.destroyBitmap() -> remove from drawable and destroy");
                this.fullScreen.removeDrawable(this.hgBitmap);
                this.hwg.destroyDrawable(this.hgBitmap);
                this.hgBitmap = null;
            }
        }
    }
    
    private void scanSDCard() throws IOException {
        this.fImages = null;
        final String[] sliedshowImages = this.getSliedshowImages("sdcard*/slideshow/*.png");
        if (sliedshowImages == null) {
            this.screenRenderer.createErrorScreen("abort - no SDCard found", null);
            return;
        }
        this.fImages = sliedshowImages;
        this.numberOfImages = this.fImages.length;
        this.fCurrentIdx = 0;
    }
    
    private String[] getSliedshowImages(String string) {
        DirectoryScanner directoryScanner = new DirectoryScanner();
        directoryScanner.setBasedir("/mnt");
        directoryScanner.setCaseSensitive(true);
        directoryScanner.setIncludes(new String[]{string});
        directoryScanner.setExcludes(new String[0]);
        directoryScanner.scan();
        String[] stringArray = directoryScanner.getIncludedFiles();
        String[] stringArray2 = new String[stringArray.length];
        for (int i = 0; i < stringArray.length; ++i) {
            String string2 = stringArray[i];
            File file = new File(directoryScanner.getBasedir(), string2);
            stringArray2[i] = file.getAbsolutePath();
        }
        if (stringArray.length > 0) {
            return stringArray2;
        }
        return null;
    }
    
    private void showNextImage() {
        synchronized (this) {
            ++this.fCurrentIdx;
            this.fCurrentIdx %= this.numberOfImages;
            try {
                this.showImage(this.fCurrentIdx);
            }
            catch (final IOException ex) {
                this.screenRenderer.createErrorScreen("cannot load image", ex);
            }
        }
    }
    
    private void showPreviousImage() {
        synchronized (this) {
            --this.fCurrentIdx;
            if (this.fCurrentIdx < 0) {
                this.fCurrentIdx = this.numberOfImages - 1;
            }
            try {
                this.showImage(this.fCurrentIdx);
            }
            catch (final IOException ex) {
                this.screenRenderer.createErrorScreen("cannot load image", ex);
            }
        }
    }
    
    static {
        SlideShowScreen.slideShowScreen = null;
    }
    
    class SlideShowScreenModel extends ScreenModel
    {
        public SlideShowScreenModel(final int n) {
            super(n);
        }
        
        public void enter() throws Exception {
            super.enter();
            LogMan.log("Enter SlideShowScreen");
            try {
                SlideShowScreen.this.fCurrentIdx = 0;
                SlideShowScreen.this.scanSDCard();
                SlideShowScreen.this.showImage(SlideShowScreen.this.fCurrentIdx);
                SlideShowScreen.this.screenRenderer.showFullScreen(true);
            }
            catch (final Throwable t) {
                SlideShowScreen.this.screenRenderer.createErrorScreen("Enter SlideShow faild!", t);
            }
        }
        
        public void leave() throws Exception {
            SlideShowScreen.this.destroyBitmap();
            SlideShowScreen.this.screenRenderer.showFullScreen(false);
            LogMan.log("Leave SlideShowScreen");
            super.leave();
        }
    }
}
