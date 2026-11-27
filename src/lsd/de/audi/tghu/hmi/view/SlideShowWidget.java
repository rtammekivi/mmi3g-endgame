/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;
import de.audi.tghu.hmi.view.WidgetStorageObject;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.TextElement;
import java.io.File;

public class SlideShowWidget
extends AbstractWidget
implements TimerListener {
    public static final int MODE_MANUAL = 0;
    public static final int MODE_TIMER_3S = 1;
    public static final int MODE_TIMER_5S = 2;
    public static final int MODE_TIMER_10S = 3;
    public static final int MODE_TIMER_15S = 4;
    private static final String SD_CARD_0 = "/fs/sd0";
    private static final String SD_CARD_1 = "/fs/sd1";
    private static final String PNG_FILENAME_EXTENSION = ".png";
    private String[] fileNames = null;
    private int fileNameCounter = 0;
    private int currentImageIndex = 0;
    private Bitmap currentBitmap = null;
    private TextElement[] textElements = null;
    private Timer slideShowTimer = null;
    private int mode = 1;

    public SlideShowWidget() {
    }

    public SlideShowWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.fileNames = null;
        this.updateValue();
        this.initializeSlideShowTimer();
        this.parseSDCards();
        if (bl) {
            this.currentImageIndex = 0;
        } else {
            this.restoreState();
        }
        this.setCompositesDirty(true);
        if (this.mode != 0) {
            this.restartTimer();
        }
    }

    public void disconnecting() {
        if (this.slideShowTimer != null) {
            this.slideShowTimer.cancel();
        }
        this.freeBitmap();
        this.freeComposites();
        this.freeTextElements();
        this.storeState();
        this.propagateDisconnecting();
    }

    private void storeState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObject widgetStorageObject = widgetPersistenceManager.getStorageObject();
        String string = null;
        if (this.fileNames != null && 0 <= this.currentImageIndex && this.currentImageIndex < this.fileNameCounter && this.fileNames[this.currentImageIndex] != null) {
            string = this.fileNames[this.currentImageIndex];
        }
        if (widgetStorageObject == null) {
            widgetStorageObject = new WidgetStorageObject(string, this.currentImageIndex);
        } else {
            widgetStorageObject.setValue(this.currentImageIndex);
            widgetStorageObject.setString(string);
        }
        widgetPersistenceManager.store(widgetStorageObject);
    }

    private void restoreState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObject widgetStorageObject = widgetPersistenceManager.read();
        if (widgetStorageObject != null) {
            this.currentImageIndex = widgetStorageObject.getValue();
            if (0 <= this.currentImageIndex && this.currentImageIndex < this.fileNameCounter && this.fileNames[this.currentImageIndex] != null) {
                String string = widgetStorageObject.getString();
                if (string == null || !this.fileNames[this.currentImageIndex].equals(string)) {
                    this.currentImageIndex = 0;
                }
            } else {
                this.currentImageIndex = 0;
            }
        } else {
            AbstractWidget.logChannel.log(1000000, "SlideShowWidget#restoreState trying to read storageObject but storage object is null (maybe a down transition problem ?)");
        }
    }

    private void initializeSlideShowTimer() {
        long l = 0L;
        switch (this.mode) {
            case 1: {
                l = 3000L;
                break;
            }
            case 2: {
                l = 5000L;
                break;
            }
            case 3: {
                l = 10000L;
                break;
            }
            case 4: {
                l = 15000L;
                break;
            }
            case 0: 
            default: {
                l = 0L;
            }
        }
        if (l > 0L) {
            if (this.slideShowTimer == null) {
                this.slideShowTimer = new Timer(l, true, new TimerSyncer(this));
            } else {
                this.slideShowTimer.setDelay(l);
            }
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        switch (keyEvent.getKeyCode()) {
            case 17: {
                keyEvent.consume();
                if (this.currentImageIndex < this.fileNameCounter - 1) {
                    ++this.currentImageIndex;
                } else {
                    this.currentImageIndex = 0;
                }
                this.manageRendering();
                break;
            }
            case 12: {
                keyEvent.consume();
                if (this.currentImageIndex < this.fileNameCounter - 1) {
                    ++this.currentImageIndex;
                } else {
                    this.currentImageIndex = 0;
                }
                this.manageRendering();
                this.triggerRepaint();
                break;
            }
            case 10: {
                keyEvent.consume();
                if (this.currentImageIndex > 0) {
                    --this.currentImageIndex;
                } else {
                    this.currentImageIndex = this.fileNameCounter - 1;
                }
                if (this.currentImageIndex < 0) {
                    this.currentImageIndex = 0;
                }
                this.manageRendering();
                this.triggerRepaint();
                break;
            }
            default:
        }
    }

    private void manageRendering() {
        this.setCompositesDirty(true);
        if (this.mode != 0) {
            this.restartTimer();
        }
    }

    public void render(RedrawContext redrawContext) {
        this.compositeID = redrawContext.getCompositeID();
        this.initializeDefaultComposite(redrawContext, this.depth);
        this.composites[0].clearDrawables();
        if (this.fileNames == null || this.fileNameCounter == 0) {
            this.showErrorMessage(redrawContext);
            return;
        }
        if (0 <= this.currentImageIndex && this.currentImageIndex < this.fileNameCounter && this.fileNames[this.currentImageIndex] != null) {
            this.showImage(redrawContext, this.fileNames[this.currentImageIndex]);
        }
    }

    private void showErrorMessage(RedrawContext redrawContext) {
        if (this.textElements == null) {
            this.textElements = new TextElement[4];
        }
        if (this.textElements[0] == null) {
            this.textElements[0] = this.terminal.getHWGManager().getTextElement(redrawContext.getCurrentFont(), "", -1);
            this.textElements[0].setPosition(90, 200);
        }
        if (this.textElements[1] == null) {
            this.textElements[1] = this.terminal.getHWGManager().getTextElement(redrawContext.getCurrentFont(), "", -1);
            this.textElements[1].setPosition(90, 250);
        }
        this.textElements[0].setString("Es konnten keine .png-Bilddateien");
        this.textElements[1].setString("auf der SD-Karte gefunden werden");
        this.composites[0].addDrawable(this.textElements[0], 10);
        this.composites[0].addDrawable(this.textElements[1], 10);
    }

    private void showImage(RedrawContext redrawContext, String string) {
        this.freeBitmap();
        try {
            AbstractWidget.logChannel.log(10000000, "SlideShowWidget#showImage show image with filename: %1");
            this.currentBitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(1, string, false);
            this.currentBitmap.setPosition(this.composites[0].getWidth() / 2 - this.currentBitmap.getWidth() / 2, this.composites[0].getHeight() / 2 - this.currentBitmap.getHeight() / 2);
            this.composites[0].addDrawable(this.currentBitmap, 10);
        }
        catch (Exception exception) {
            AbstractWidget.logChannel.log(10000, "SlideShowWidget#showImage loading of bitmap: %1 failed", (Object)string, (Throwable)exception);
        }
    }

    private void freeBitmap() {
        if (this.currentBitmap != null) {
            if (this.composites[0] != null) {
                this.composites[0].clearDrawables();
            }
            this.terminal.getHWGManager().destroyDrawable(this.currentBitmap);
            this.currentBitmap = null;
        }
    }

    private void freeTextElements() {
        if (this.textElements != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.textElements.length; ++i) {
                if (this.textElements[i] != null) {
                    hWGManager.destroyDrawable(this.textElements[i]);
                    this.textElements[i] = null;
                }
            }
        }
    }

    private void parseSDCards() {
        File file = new File(SD_CARD_0);
        if (file.exists()) {
            this.parseImageFileNames(SD_CARD_0);
        }
        if (this.fileNames == null && (file = new File(SD_CARD_1)).exists()) {
            this.parseImageFileNames(SD_CARD_1);
        }
    }

    private void parseImageFileNames(String string) {
        File file = new File(string);
        this.fileNames = null;
        this.fileNameCounter = 0;
        String string2 = PNG_FILENAME_EXTENSION;
        if (file.exists() && file.isDirectory()) {
            File[] fileArray = file.listFiles();
            if (fileArray != null) {
                this.fileNames = new String[fileArray.length];
                for (int i = 0; i < this.fileNames.length; ++i) {
                    String string3 = fileArray[i].getName();
                    if (string3.endsWith(string2)) {
                        this.fileNames[this.fileNameCounter++] = string + "/" + string3;
                    }
                }
            } else {
                AbstractWidget.logChannel.log(100000, "SlideShowWidget#getImageFileNames currentFiles is null, cannot parse for images");
            }
        } else {
            AbstractWidget.logChannel.log(10000, "SlideShowWidget#getImageFileNames path: %1 is no directory, cannot parse for images");
        }
    }

    public void cancelTimer(Timer timer) {
        AbstractWidget.logChannel.log(10000000, "SlideShowWidget#cancelTimer cancel timer called");
    }

    public void fireTimer(Timer timer) {
        AbstractWidget.logChannel.log(10000000, "SlideShowWidget#fireTimer called");
        if (timer == this.slideShowTimer) {
            if (this.currentImageIndex < this.fileNameCounter - 1) {
                ++this.currentImageIndex;
            } else {
                this.currentImageIndex = 0;
            }
            this.setCompositesDirty(true);
            this.triggerRepaint();
            this.restartTimer();
        } else {
            AbstractWidget.logChannel.log(1000000, "SlideShowWidget#fireTimer timer which called this widget is not supported fired timer: %1 , expected Timer: %2", (Object)timer, (Object)this.slideShowTimer);
        }
    }

    private void restartTimer() {
        if (this.slideShowTimer != null) {
            this.slideShowTimer.restart();
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue();
                break;
            }
            case 2: {
                break;
            }
            default: {
                AbstractWidget.logChannel.log(1000000, "SlideShowWidget#processModelUpdateEvent unsupported update type: %1 ", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    private void updateValue() {
        if (this.model != null && this.model.getModelType() == 2) {
            int n = ((ChoiceModelGUI)this.model).getValue();
            if (0 <= n && n <= 4) {
                this.mode = n;
            } else {
                AbstractWidget.logChannel.log(10000, "SlideShowWidget#updateValue mode: %1 out of range: %2 - set manual mode", (long)n);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "SlideShowWidget#updateValue no model or model with wrong type connected. Model: %1", (Object)this.model);
        }
    }
}

