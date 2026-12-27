/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.HMITerminal;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.SDSEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.PopinListener;
import de.audi.atip.hmi.view.PopinScreen;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.TextReplacement;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;
import de.audi.atip.hmi.view.Screen;

public class ScreenWidgetPopin
extends AbstractWidget
implements PopinScreen,
AnimationListener {
    private static final int OVERLENGTH_IMAGES = 10;
    private int deltaTurnOver = -1;
    private int shadowHeightFondImage = 2;
    private int shadowWidthFondImage = 26;
    private int moveBackgroundImageY = 12;
    public static final int TYPE_CLIMA_DRIVER = 0;
    public static final int TYPE_CLIMA_PASSENGER = 1;
    public static final int TYPE_CLIMA_DRIVER_REAR = 2;
    public static final int TYPE_CLIMA_PASSENGER_REAR = 3;
    private static final int BORDER_EAST = 1;
    private static final int BORDER_WEST = 3;
    private static final int COMPOSITE_INDEX_POPIN_ROOT = 0;
    private static final int COMPOSITE_INDEX_POPIN_BACKGROUND_IMAGE = 1;
    private static final int COMPOSITE_INDEX_POPIN_FOND = 2;
    private int animationPositionHide = 0;
    private int animationPositionShow = 250;
    private int animationPositionTurnover = 270;
    protected HMIView[] views;
    protected int id;
    protected int priority;
    private int[] replacementIDs = null;
    private AbstractWidget[] replacementWidgets = null;
    private AbstractWidget[][] conditionWidgets = null;
    private int border = 3;
    private boolean shown = false;
    private Animation animation = null;
    private int type = 0;
    private PopinListener popinListener = null;
    private int compositeRegistrationID = -1;
    private TextElement fondText = null;
    private int fondTextID = -1;
    private static boolean hideAtStart = true;
    private boolean connected = false;

    public ScreenWidgetPopin() {
        this.role = this.role | 0x2000;
    }

    public ScreenWidgetPopin(int n, int n2, int n3, int n4, int n5) {
        this.role = this.role | 0x2000;
        this.id = n;
        this.setBounds(n2, n3, n4, n5);
    }

    public int getCompositeCount() {
        return 3;
    }

    public int[] getConditionIDs() {
        return this.conditionIDs;
    }

    public void setConditionWidgets(int[] nArray, AbstractWidget[][] abstractWidgetArray) {
        this.conditionIDs = nArray;
        this.conditionWidgets = abstractWidgetArray;
    }

    public void setID(int n) {
        this.id = n;
    }

    public void setTerminal(HMITerminal hMITerminal) {
        this.terminal = (HMITerminalImpl)hMITerminal;
    }

    public HMITerminal getTerminal() {
        return this.terminal;
    }

    public void setState(int[] nArray) {
    }

    public int getID() {
        return this.id;
    }

    public void setPriority(int n) {
        this.priority = n;
    }

    public int getPriority() {
        return this.priority;
    }

    public int[] getReplacementIDs() {
        return this.replacementIDs;
    }

    public void setReplacementWidgets(int[] nArray, AbstractWidget[] abstractWidgetArray) {
        this.replacementIDs = nArray;
        this.replacementWidgets = abstractWidgetArray;
    }

    public void setScreenFactory(AbstractScreenFactory abstractScreenFactory) {
        this.screenFactory = abstractScreenFactory;
    }

    public AbstractScreenFactory getScreenFactory() {
        return this.screenFactory;
    }

    public void setViews(HMIView[] hMIViewArray) {
        this.views = hMIViewArray;
    }

    public HMIView[] getViews() {
        return this.views;
    }

    public void connected(boolean bl) {
        AbstractWidget.logChannel.log(10000000, "ScreenWidgetPopin#connected is called, screen id: %2 reinit: %1", bl, (long)this.id);
        HWGManager hWGManager = this.terminal.getHWGManager();
        hWGManager.makeContextCurrent();
        if (this.deltaTurnOver == -1) {
            this.deltaTurnOver = this.terminal.getLayout().getDistance(37);
            this.setType(this.type);
        }
        this.executeAllConditions();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width, this.height);
        }
        this.compositeRegistrationID = hWGManager.registerContainerComposite(-1, this.composites[0], 5);
        if (hideAtStart) {
            this.composites[0].setPosition(this.animationPositionHide, this.y);
        }
        this.setCompositesDirty(true);
        this.connected = true;
        if (this.children != null) {
            AbstractWidget abstractWidget = null;
            int n = this.children.size();
            for (int i = 0; i < n; ++i) {
                abstractWidget = (AbstractWidget)this.children.get(i);
                if (abstractWidget != null) {
                    if (abstractWidget.isInstance(128)) {
                        abstractWidget.setParent(this);
                    }
                    abstractWidget.connected(this.terminal, this.screenFactory, bl);
                }
            }
        }
    }

    public boolean isConnected() {
        return this.connected;
    }

    public static void hideAtStart(boolean bl) {
        hideAtStart = bl;
    }

    public void disconnecting() {
        AbstractWidget.logChannel.log(10000000, "ScreenWidget#disconnecting is called, screen id: %1 ", (long)this.id);
        HWGManager hWGManager = this.terminal.getHWGManager();
        hWGManager.makeContextCurrent();
        if (this.terminal.getAnimationController().isPaintTargetRegistered(this)) {
            this.terminal.getAnimationController().deregisterPaintTarget(this);
            AbstractWidget.logChannel.log(10000000, "ScreenWidgetPopin#disconnecting still registered for repainting, deregistering now: %1 ", (Object)this);
        }
        hWGManager.deRegisterContainerComposite(-1, this.compositeRegistrationID);
        this.compositeRegistrationID = -1;
        this.freeComposites();
        if (this.fondText != null) {
            hWGManager.destroyDrawable(this.fondText);
            this.fondText = null;
        }
        this.connected = false;
        this.propagateDisconnecting();
    }

    public void paint() {
        AbstractWidget.logChannel.log(10000000, "ScreenWidgetPopin#paint is called, screen id: %1 ", (long)this.id);
        this.managePaint(this.terminal.getRedrawContext());
    }

    public void keyPressed(KeyEvent keyEvent) {
    }

    public void keyReleased(KeyEvent keyEvent) {
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        this.checkMissingPaint();
        AbstractWidget.logChannelEvent.log(10000000, "ScreenWidgetPopin#processModelUpdateEvent id: %1 modelId: %2 ", (long)modelUpdateEvent.getID(), (long)modelUpdateEvent.getModelId());
        int n = modelUpdateEvent.getModelId();
        int n2 = 0;
        boolean bl = false;
        if (this.views != null) {
            AbstractWidget abstractWidget = null;
            for (int i = 0; i < this.views.length; ++i) {
                abstractWidget = (AbstractWidget)this.views[i];
                if (n == abstractWidget.getModelID()) {
                    abstractWidget.processModelUpdateEvent(modelUpdateEvent);
                    bl = true;
                }
            }
        }
        if (this.conditionIDs != null) {
            for (int i = 0; i < this.conditionIDs.length; ++i) {
                n2 = this.conditionIDs[i];
                if (n2 < n) {
                    continue;
                }
                if (n == n2) {
                    this.screenFactory.executeCondition(n, this.id, this.conditionWidgets[i]);
                    bl = true;
                    break;
                }
                AbstractWidget.logChannel.log(1000000, "ScreenWidgetPopin#processModelUpdateEvent There's no conditions which has model with model id %1 as source", (long)n);
                break;
            }
        }
        if (this.replacementIDs != null) {
            for (int i = 0; i < this.replacementIDs.length; ++i) {
                n2 = this.replacementIDs[i];
                if (n2 < n) {
                    continue;
                }
                if (n == n2) {
                    ((TextReplacement)((Object)this.replacementWidgets[i])).processTextReplacementUpdateEvent();
                    bl = true;
                } else {
                    AbstractWidget.logChannel.log(1000000, "ScreenWidgetPopin#processModelUpdateEvent There's no text replacement which has model with model id %1 as source", (long)n);
                    break;
                }
            }
        }
        if (bl) {
            this.doCheckedRepaint();
        }
    }

    public boolean survivesScreenChange() {
        return false;
    }

    public void screenChanged() {
    }

    protected void doCheckedRepaint() {
        if (this.terminal.getAnimationController().isAnimationRunning()) {
            this.terminal.getAnimationController().registerPaintTarget(this);
        } else {
            this.triggerRepaint();
        }
    }

    private void checkMissingPaint() {
        if (this.terminal.getAnimationController().isPaintTargetRegistered(this)) {
            this.paint();
            this.terminal.getAnimationController().deregisterPaintTarget(this);
        }
    }

    public void render(RedrawContext redrawContext) {
        redrawContext.setCompositeID(this.compositeRegistrationID);
        if (this.compositeDirty[0]) {
            this.composites[0].clearDrawables();
            this.renderBackground();
            if (this.type == 2 || this.type == 3) {
                this.renderFondInfo(redrawContext);
            }
            this.compositeDirty[0] = false;
        }
    }

    private void renderFondInfo(final RedrawContext redrawContext) {
        final Bitmap bitmap = this.getBitmap(1);
        if (super.composites[2] == null) {
            super.composites[2] = super.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
        }
        else {
            super.composites[2].clearDrawables();
        }
        super.composites[2].addDrawable(bitmap, 50);
        if (this.fondText == null) {
            String text;
            if (this.fondTextID != -1) {
                text = super.screenFactory.getText(this.fondTextID);
            }
            else {
                text = "Text missing";
            }
            this.fondText = super.terminal.getHWGManager().getTextElement(redrawContext.getCurrentFont(), text, -16777216);
            final int n = super.terminal.getStringUtility().calculateBaselineY(bitmap.getHeight() - this.shadowHeightFondImage, redrawContext.getCurrentFont(), 5) + this.shadowHeightFondImage;
            int n2;
            if (this.type == 2) {
                n2 = (bitmap.getWidth() - 10 - this.shadowWidthFondImage) / 2 - this.fondText.getWidth() / 2 + 10;
            }
            else {
                n2 = (bitmap.getWidth() - 10 - this.shadowWidthFondImage) / 2 - this.fondText.getWidth() / 2 + this.shadowWidthFondImage;
            }
            this.fondText.setPosition(n2, n);
        }
        super.composites[2].addDrawable(this.fondText, 0);
        if (this.type == 2) {
            super.composites[2].setPosition(-1, 0);
        }
        else {
            super.composites[2].setPosition(super.width - bitmap.getWidth(), 0);
        }
        super.composites[0].addDrawable(super.composites[2], 100);
    }

    private void renderBackground() {
        Bitmap bitmap = this.getBitmap(0);
        if (this.composites[1] == null) {
            this.composites[1] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
        } else {
            this.composites[1].clearDrawables();
        }
        this.composites[1].addDrawable(bitmap, 0);
        this.composites[1].setPosition(0, this.moveBackgroundImageY);
        this.composites[0].addDrawable(this.composites[1], 100);
    }

    public void afterPaint(RedrawContext redrawContext) {
    }

    private void executeAllConditions() {
        if (this.conditionIDs != null) {
            for (int i = 0; i < this.conditionIDs.length; ++i) {
                this.screenFactory.executeCondition(this.conditionIDs[i], this.id, this.conditionWidgets[i]);
            }
        }
    }

    public void processSDSEvent(SDSEvent sDSEvent) {
    }

    public void triggerRepaint() {
        this.paint();
        HWGManager hWGManager = this.terminal.getHWGManager();
        hWGManager.draw();
        hWGManager.swapBuffers();
    }

    public void setLocked(boolean bl) {
    }

    public int getTerminalID() {
        return 0;
    }

    public void setType(int n) {
        this.type = n;
        switch (n) {
            default: {
                AbstractWidget.logChannel.log(10000, "ScreenWidgetPopin#setType unknown popin type: %1", (long)n);
            }
            case 0: 
            case 2: {
                this.border = 3;
                this.animationPositionHide = -this.width;
                this.animationPositionShow = -10;
                this.animationPositionTurnover = this.animationPositionShow + this.deltaTurnOver;
                break;
            }
            case 1: 
            case 3: {
                this.border = 1;
                this.animationPositionHide = this.x + this.width;
                this.animationPositionShow = this.x + 10;
                this.animationPositionTurnover = this.animationPositionShow - this.deltaTurnOver;
            }
        }
    }

    public void showPopin(PopinListener popinListener, boolean bl) {
        if (this.shown) {
            AbstractWidget.logChannel.log(10000000, "ScreenWidgetPopin#showPopin popin is already shown");
            return;
        }
        this.shown = true;
        if (bl) {
            this.popinListener = popinListener;
            if (this.animation == null) {
                this.animation = this.terminal.getAnimationController().getAnimation();
                this.animation.addListener(this);
            }
            if (this.animation.isAnimating()) {
                this.animation.setTarget(this.animationPositionShow);
            } else {
                this.animation.startDynamicAnimationDirectionChange(this.animationPositionHide, new float[]{this.animationPositionTurnover}, this.animationPositionShow, 17, false, this);
            }
        } else if (this.animation != null && this.animation.isAnimating()) {
            AbstractWidget.logChannel.log(10000, "ScreenWidgetPopin#showPopin is called not animated but popin is currently animating");
            this.animation.setTarget(this.animationPositionShow);
        } else {
            this.composites[0].setPosition(this.animationPositionShow, this.y);
            this.triggerRepaint();
        }
    }

    public void hidePopin(PopinListener popinListener, boolean bl) {
        if (!this.shown) {
            AbstractWidget.logChannel.log(10000000, "ScreenWidgetPopin#hidePopin popin is already hidden");
            return;
        }
        this.shown = false;
        this.popinListener = popinListener;
        if (bl) {
            if (this.animation == null) {
                this.animation = this.terminal.getAnimationController().getAnimation();
                this.animation.addListener(this);
            }
            if (this.animation.isAnimating()) {
                this.animation.setTarget(this.animationPositionHide);
            } else {
                this.animation.startDynamicAnimation(this.animationPositionShow, this.animationPositionHide, 17, false, this);
            }
        } else if (this.animation != null && this.animation.isAnimating()) {
            AbstractWidget.logChannel.log(10000, "ScreenWidgetPopin hide is called not animated but popin is currently animating");
            this.animation.setTarget(this.animationPositionHide);
        } else {
            this.composites[0].setPosition(this.animationPositionHide, this.y);
        }
    }

    public void animate(int n, float f) {
        if (n == 17) {
            this.composites[0].setPosition((int)(f + 0.5f), this.y);
        }
    }

    public void animationFinished(int n) {
        if (n == 17) {
            if (this.shown) {
                if (this.popinListener != null) {
                    this.popinListener.showAnimationFinished(this.id);
                    this.popinListener = null;
                } else {
                    AbstractWidget.logChannel.log(100000, "ScreenWidgetPopin#animationFinished no popinListener available, cannot notify anybody about shown popin");
                }
            } else if (this.popinListener != null) {
                this.popinListener.hideAnimationFinished(this.id);
                this.popinListener = null;
            } else {
                AbstractWidget.logChannel.log(100000, "ScreenWidgetPopin#animationFinished no popinListener available, cannot notify anybody about hidden popin");
            }
        }
    }

    public int getEventProcessing() {
        return 0;
    }

    public void setFondTextID(int n) {
        this.fondTextID = n;
    }

    public void setMoveBackgroundImageY(int n) {
        this.moveBackgroundImageY = n;
    }

    public void setShadowHeightFondImage(int n) {
        this.shadowHeightFondImage = n;
    }

    public void setDeltaTurnOver(int n) {
        this.deltaTurnOver = n;
    }

    public void setShadowWidthFondImage(int n) {
        this.shadowWidthFondImage = n;
    }
}

