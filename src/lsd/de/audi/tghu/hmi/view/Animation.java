// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.Reader;
import java.io.BufferedReader;
import java.io.FileReader;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import java.util.ArrayList;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.base.Framework;
import de.audi.tghu.fwhmi.TghuEventQueue2;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.timer.WatchDog;
import de.audi.atip.timer.Timer;
import de.audi.atip.log.LogChannel;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.hmi.view.IAnimation;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManagerAnimate;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.WidgetConstants;

public abstract class Animation implements TimerListener, IAnimation, WidgetConstants, AnimationListener
{
    private static final int MAX_ALLOWED_ANIMATION_STEPS = 1000;
    private static final int MAX_ALLOWED_PARENT_HIERARCHY_SIZE = 1000;
    private static final int MINIMUM_DELAY = 30;
    private static final int SCREEN_CHANGE_TIMEOUT = 5000;
    private static final boolean showAnimationStatistics;
    private static final float PAGEFLIP_BORDER_TOLERANCE = 5.0f;
    public static LogChannel logAnimation;
    protected AnimationListener listener;
    protected Timer animationTimer;
    private Timer animationErrorTimer;
    protected float value;
    private float oldValue;
    private float factor;
    private float start;
    protected float target;
    protected float[] stopOvers;
    protected int nestedIndex;
    private float minStep;
    private float maxStep;
    private int algorithm;
    protected int type;
    protected boolean isAnimating;
    protected float progress;
    protected boolean fadeIn;
    protected long timerStart;
    protected long timerEnd;
    protected long animationStart;
    protected int animationSteps;
    protected int minDelay;
    protected int maxDelay;
    protected AnimationController controller;
    protected Animation nestedAnimation;
    protected AbstractWidget repaintTarget;
    protected boolean animateFast;
    protected boolean pageFlipErrorOccured;
    protected boolean isControllerAnimation;
    private WatchDog animationWatchDog;
    
    public Animation() {
        this.nestedIndex = -1;
        this.animateFast = false;
        this.isControllerAnimation = false;
        this.animationTimer = new Timer("Animationtimer", 10, Animation.logAnimation, new TimerSyncer(this), 1L, true);
    }
    
    protected void initializeAnimation(final float start, final float[] stopOvers, final float target, final int type, final boolean fadeIn, final AbstractWidget repaintTarget) {
        this.algorithm = 1;
        final float[] animationParameters = this.getAnimationParameters(type, this.nestedIndex, this.animateFast);
        this.factor = animationParameters[0];
        this.value = start;
        this.oldValue = start;
        this.start = start;
        this.target = target;
        this.stopOvers = stopOvers;
        this.minStep = animationParameters[1];
        float n = animationParameters[2];
        if (n == 0.0f) {
            n = 2.0f;
        }
        this.maxStep = Math.abs(target - start) / n;
        this.type = type;
        this.repaintTarget = repaintTarget;
        this.pageFlipErrorOccured = false;
        this.fadeIn = fadeIn;
        this.progress = 0.0f;
        this.animationSteps = 0;
        if (this.type == 11) {
            this.checkMaxStepPageFlipInfinite();
        }
        this.calculateDelays();
        int n2 = (int)animationParameters[5];
        if (n2 <= 0) {
            n2 = 1;
        }
        this.animationTimer.setDelay(n2);
    }
    
    private void checkMaxStepPageFlipInfinite() {
        final float maxStep = (float)(this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop());
        if (this.maxStep > maxStep) {
            this.maxStep = maxStep;
        }
    }
    
    public void cancelTimer(final Timer timer) {
        Animation.logAnimation.log(1000000, "Animation#cancelTimer animation should already be finished, listener be informed and deactivated");
    }
    
    protected void deactivateAnimation() {
        if (this.type == 19) {
            this.setGroupOpacityEnabled(false);
        }
        if (!this.isControllerAnimation) {
            this.controller.deactivateAnimation(this.type, this);
        }
        this.pageFlipErrorOccured = false;
        this.animateFast = false;
        this.nestedIndex = -1;
        this.isAnimating = false;
        this.isControllerAnimation = false;
    }
    
    protected void activateAnimation() {
        if (this.type == 19) {
            this.setGroupOpacityEnabled(true);
        }
        if (!this.isControllerAnimation) {
            this.controller.activateAnimation(this.type, this);
        }
        this.isAnimating = true;
    }
    
    public void changeType(final int type) {
        this.deactivateAnimation();
        this.type = type;
        this.activateAnimation();
    }
    
    public void fireTimer(final Timer timer) {
        try {
            if (timer == this.animationErrorTimer) {
                final StringBuffer sb = new StringBuffer("Animation timed out!!!:");
                sb.append(" Type: " + this.type);
                sb.append(" AnimationStart: " + this.animationStart);
                sb.append(" StartValue: " + this.start);
                sb.append(" CurrentValue: " + this.value);
                this.doErrorHandling(new RuntimeException(sb.toString()));
                return;
            }
            if (this.isAnimating) {
                if (this.type != 8) {
                    switch (this.algorithm) {
                        case 1: {
                            this.approachDynamic();
                            break;
                        }
                        default: {
                            Animation.logAnimation.log(10000000, "Animation#fireTimer no approach for type: %1", this.algorithm);
                            break;
                        }
                    }
                }
                this.calculateProgress();
                this.doAnimate();
            }
        }
        catch (final Exception ex) {
            this.doErrorHandling(ex);
        }
    }
    
    private void doErrorHandling(final Exception ex) {
        if (this.isScreenChangeType(this.type)) {
            try {
                this.doErrorHandlingForScreenChange();
                this.manageRepaint();
            }
            catch (final RuntimeException ex2) {
                Animation.logAnimation.log(10000, "Animation: error handling errohandling for screenchange: %1, ex: %2", this.type, ex);
            }
        }
        this.deactivateAnimation();
        if (this.listener != null) {
            this.listener.animationFinished(this.type);
        }
        if (this.isScreenChangeType(this.type)) {
            ((TghuEventQueue2)TghuEventQueue2.getInstance2()).unBlockScreenChangeDisturbingKeys();
            ((TghuEventQueue2)TghuEventQueue2.getInstance2()).unBlockHardkeys();
        }
        Animation.logAnimation.log(10000, "Animation: error during animation with type: %1, ex: %2", this.type, ex);
        Framework.getErrorManager().handleError(ex, "Error during animation with tpye: " + this.type, 0, 0, 0);
    }
    
    protected void doErrorHandlingForScreenChange() {
    }
    
    protected boolean isScreenChangeType(final int n) {
        switch (n) {
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24: {
                return true;
            }
            default: {
                return false;
            }
        }
    }
    
    protected void doAnimate() {
        this.controller.getTerminal().getHWGManager().makeContextCurrent();
        ++this.animationSteps;
        if (Math.abs(this.value - this.target) < 1.0E-7f) {
            this.doSpecializedAnimation();
            this.stopSpecializedAnimation();
            if (Animation.showAnimationStatistics && (this.type == 0 || this.type == 11)) {
                this.showAnimationStatistics(false);
            }
            this.finishAnimation();
            if (!this.isAnimating && Animation.showAnimationStatistics && this.type != 0 && this.type != 11) {
                this.showAnimationStatistics(true);
            }
        }
        else {
            this.resetTimerDelay();
            this.restartTimer();
            this.doSpecializedAnimation();
            this.manageRepaint();
        }
    }
    
    private void resetTimerDelay() {
        if (this.animationSteps == 1) {
            this.animationTimer.setDelay(this.minDelay);
        }
    }
    
    private void manageRepaint() {
        this.paintRegisteredTargets();
        if (this.controller.drawForAnimation(this)) {
            this.paintAndDrawStandardTarget();
        }
        else {
            this.paintStandardTarget();
        }
    }
    
    private void paintStandardTarget() {
        AbstractWidget abstractWidget;
        if (this.repaintTarget != null) {
            abstractWidget = this.repaintTarget;
            int n = 0;
            while (abstractWidget.parent != null) {
                abstractWidget = abstractWidget.parent;
                if (++n > 1000) {
                    Animation.logAnimation.log(10000, "Animation#paintStandardTarget tried to find screen for repainttarget: %1 more than 1000 times", this.repaintTarget);
                    final ScreenWidget screenWidget = (ScreenWidget)this.controller.getWidget(5);
                    if (screenWidget != null) {
                        Animation.logAnimation.log(10000, "Animation#paintStandardTarget id of current connected screen is: %1 ", screenWidget.getID());
                        screenWidget.paint();
                    }
                    return;
                }
            }
            Animation.logAnimation.log(10000000, "Animation#manageRepaint only painting for repaintTarget %1", abstractWidget);
            ((Screen)abstractWidget).paint();
        }
        else {
            final ScreenWidget screenWidget2 = (ScreenWidget)this.controller.getWidget(5);
            if (screenWidget2 != null) {
                Animation.logAnimation.log(10000000, "Animation#manageRepaint only painting for repaintTarget %1", screenWidget2);
                screenWidget2.paint();
            }
            else {
                Animation.logAnimation.log(10000, "Animation#manageRepaint no repaintTarget available");
            }
        }
    }
    
    private void paintAndDrawStandardTarget() {
        if (this.repaintTarget != null) {
            Animation.logAnimation.log(10000000, "Animation#manageRepaint drawing and painting for repaintTarget %1", this.repaintTarget);
            this.repaintTarget.triggerRepaint();
        }
        else {
            final ScreenWidget screenWidget = (ScreenWidget)this.controller.getWidget(5);
            if (screenWidget != null) {
                Animation.logAnimation.log(10000000, "Animation#manageRepaint drawing and painting for repaintTarget %1", screenWidget);
                screenWidget.triggerRepaint();
            }
            else {
                Animation.logAnimation.log(10000, "Animation#manageRepaint no repaintTarget available");
            }
        }
    }
    
    private void paintRegisteredTargets() {
        final ArrayList registeredPaintTargets = this.controller.getRegisteredPaintTargets();
        final int size = registeredPaintTargets.size();
        if (size > 0) {
            Screen screen;
            AbstractWidget abstractWidget = this.repaintTarget;
            if (abstractWidget != null) {
                int n = 0;
                while (abstractWidget.parent != null) {
                    abstractWidget = abstractWidget.parent;
                    if (++n > 1000) {
                        Animation.logAnimation.log(10000, "Animation#paintRegisteredTargets tried to find screen for repainttarget: %1 more than 1000 times", this.repaintTarget);
                        final ScreenWidget screenWidget = (ScreenWidget)this.controller.getWidget(5);
                        if (screenWidget != null) {
                            Animation.logAnimation.log(10000, "Animation#paintRegisteredTargets id of current connected screen is: %1 ", screenWidget.getID());
                            screenWidget.paint();
                        }
                        return;
                    }
                }
            }
            else {
                abstractWidget = this.controller.getWidget(5);
            }
            for (int i = 0; i < size; ++i) {
                screen = (Screen)registeredPaintTargets.get(i);
                if (abstractWidget != null) {
                    if (screen != abstractWidget) {
                        Animation.logAnimation.log(10000000, "Animation#paintRegisteredTargets painting: %1", screen);
                        screen.paint();
                    }
                }
                else {
                    Animation.logAnimation.log(10000000, "Animation#paintRegisteredTargets painting: %1", screen);
                    screen.paint();
                }
            }
            this.controller.clearRegisteredPaintTargets();
        }
    }
    
    private void restartTimer() {
        this.timerStart = System.currentTimeMillis();
        this.animationTimer.restart();
    }
    
    private void finishAnimation() {
        if (this.animationWatchDog != null) {
            this.animationWatchDog.cancel();
        }
        if (this.isScreenChangeType(this.type) || this.type == 3 || this.type == 17 || this.type == 62) {
            this.manageRepaint();
            this.deactivateAnimation();
            if (this.listener != null) {
                this.listener.animationFinished(this.type);
            }
        }
        else {
            this.deactivateAnimation();
            if (this.listener != null) {
                this.listener.animationFinished(this.type);
            }
            this.manageRepaint();
        }
    }
    
    protected abstract void doSpecializedAnimation();
    
    protected abstract void stopSpecializedAnimation();
    
    protected void doPageFlipAnimation() {
        if (this.target - this.start > 0.0f) {
            this.doPageFlipUp();
        }
        else {
            this.doPageFlipDown();
        }
        this.oldValue = this.value;
        if (this.pageFlipErrorOccured) {
            this.stopAnimation();
        }
    }
    
    private void doPageFlipDown() {
        final int round = Math.round(this.value - this.oldValue);
        boolean b = false;
        final HWGManager hwgManager = this.controller.getTerminal().getHWGManager();
        final Drawable[] pageFlipComposites = hwgManager.getPageFlipComposites();
        Composite drawable = null;
        int n = 0;
        Composite composite = null;
        final int menuLineWidth = this.controller.getTerminal().getLayout().getMenuLineWidth();
        for (int i = 0; i < pageFlipComposites.length; ++i) {
            drawable = (Composite)pageFlipComposites[i];
            drawable.setPosition(drawable.getPosX(), drawable.getPosY() + round);
            if (((Composite)drawable).getWidth() >= menuLineWidth && drawable.getPosY() + ((Composite)drawable).getHeight() <= 0) {
                ++n;
            }
            else if (drawable.getPosY() >= this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop()) {
                b = true;
            }
            if (composite == null) {
                composite = (Composite)drawable;
            }
            else if (drawable.getPosY() + ((Composite)drawable).getHeight() >= composite.getPosY() + composite.getHeight()) {
                composite = (Composite)drawable;
            }
        }
        for (int j = 0; j < n; ++j) {
            ((IMenuManagerAnimate)this.controller.getWidget(0)).releasePreviousLine();
        }
        if (!b && composite != null) {
            this.renderNextLines(composite, hwgManager.getLayout().getRowOverall());
        }
    }
    
    private void renderNextLines(final Composite composite, final int n) {
        float n2 = (float)composite.getPosY();
        float n3 = (float)composite.getHeight();
        final RedrawContext redrawContext = this.controller.getTerminal().getRedrawContext();
        if (Math.abs(this.target - this.value) <= n) {
            while (n2 + n3 < this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop()) {
                if (n2 + n3 < -n) {
                    n3 = ((IMenuManagerAnimate)this.controller.getWidget(0)).renderNextLine(n2 + n3, false);
                }
                else {
                    n3 = ((IMenuManagerAnimate)this.controller.getWidget(0)).renderNextLine(n2 + n3, true);
                    this.controller.getWidget(5).managePaint(redrawContext);
                }
                if (n3 < 1.0E-7f) {
                    break;
                }
                n2 += n3;
            }
        }
        else {
            while (n2 < this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop()) {
                if (n2 + n3 < -n) {
                    n3 = ((IMenuManagerAnimate)this.controller.getWidget(0)).renderNextLine(n2 + n3, false);
                }
                else {
                    n3 = ((IMenuManagerAnimate)this.controller.getWidget(0)).renderNextLine(n2 + n3, true);
                    this.controller.getWidget(5).managePaint(redrawContext);
                }
                if (n3 < 1.0E-7f) {
                    break;
                }
                n2 += n3;
            }
        }
    }
    
    private void doPageFlipUp() {
        final int round = Math.round(this.value - this.oldValue);
        boolean b = false;
        final HWGManager hwgManager = this.controller.getTerminal().getHWGManager();
        final Drawable[] pageFlipComposites = hwgManager.getPageFlipComposites();
        Composite drawable = null;
        int n = 0;
        Composite composite = null;
        final int menuLineWidth = this.controller.getTerminal().getLayout().getMenuLineWidth();
        for (int i = 0; i < pageFlipComposites.length; ++i) {
            drawable = (Composite)pageFlipComposites[i];
            drawable.setPosition(drawable.getPosX(), drawable.getPosY() + round);
            if (((Composite)drawable).getWidth() >= menuLineWidth && drawable.getPosY() >= this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop()) {
                ++n;
            }
            else if (drawable.getPosY() + ((Composite)drawable).getHeight() <= 0) {
                b = true;
            }
            if (composite == null) {
                composite = (Composite)drawable;
            }
            else if (drawable.getPosY() < composite.getPosY()) {
                composite = (Composite)drawable;
            }
        }
        for (int j = 0; j < n; ++j) {
            ((IMenuManagerAnimate)this.controller.getWidget(0)).releaseNextLine();
        }
        if (!b && composite != null) {
            this.renderPreviousLines(composite, hwgManager.getLayout().getRowOverall());
        }
    }
    
    private void renderPreviousLines(final Composite composite, final int n) {
        float n2 = (float)composite.getPosY();
        float n3 = (float)composite.getHeight();
        final RedrawContext redrawContext = this.controller.getTerminal().getRedrawContext();
        if (Math.abs(this.target - this.value) <= n) {
            while (n2 > 0.0f) {
                if (n2 > this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop() + n) {
                    n3 = ((IMenuManagerAnimate)this.controller.getWidget(0)).renderPreviousLine(n2, false);
                }
                else {
                    n3 = ((IMenuManagerAnimate)this.controller.getWidget(0)).renderPreviousLine(n2, true);
                    this.controller.getWidget(5).managePaint(redrawContext);
                }
                if (n3 < 1.0E-7f) {
                    break;
                }
                n2 -= n3;
            }
        }
        else {
            while (n2 + n3 > 0.0f) {
                if (n2 > this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop() + n) {
                    n3 = ((IMenuManagerAnimate)this.controller.getWidget(0)).renderPreviousLine(n2, false);
                }
                else {
                    n3 = ((IMenuManagerAnimate)this.controller.getWidget(0)).renderPreviousLine(n2, true);
                    this.controller.getWidget(5).managePaint(redrawContext);
                }
                if (n3 < 1.0E-7f) {
                    break;
                }
                n2 -= n3;
            }
        }
    }
    
    protected void stopPageFlipAnimation() {
        if (this.isAnimating && this.controller.getWidget(0) != null) {
            if (this.pageFlipErrorOccured) {
                Animation.logAnimation.log(10000, "Animation#stopPageFlipAnimation error occured, stopping animation now");
            }
            else {
                this.releaseDispensablePageflipComposites();
                this.manageRepaint();
            }
            this.deactivateAnimation();
            ((IMenuManagerAnimate)this.controller.getWidget(0)).animationStopped(this.type);
        }
    }
    
    private void releaseDispensablePageflipComposites() {
        final Drawable[] pageFlipComposites = this.controller.getTerminal().getHWGManager().getPageFlipComposites();
        Composite composite = null;
        final int n = this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop();
        final int menuLineWidth = this.controller.getTerminal().getLayout().getMenuLineWidth();
        for (int i = 0; i < pageFlipComposites.length; ++i) {
            composite = (Composite)pageFlipComposites[i];
            if (composite.getWidth() >= menuLineWidth) {
                if (composite.getPosY() >= n - 5.0f) {
                    ((IMenuManagerAnimate)this.controller.getWidget(0)).releaseNextLine();
                }
                else if (composite.getPosY() + composite.getHeight() <= 5.0f) {
                    ((IMenuManagerAnimate)this.controller.getWidget(0)).releasePreviousLine();
                }
            }
        }
    }
    
    protected void approachDynamic() {
        this.timerEnd = System.currentTimeMillis();
        if (!this.isScreenChangeType(this.type) && this.timerEnd - this.timerStart + 20L + this.maxDelay > this.getAnimationParameters(this.type, this.nestedIndex, this.animateFast)[4]) {
            this.value = this.target;
        }
        else if (this.timerEnd - this.timerStart < this.maxDelay || this.isScreenChangeType(this.type)) {
            this.value = this.calculateNewValue(this.value);
        }
        else {
            this.regainTime();
        }
        if (this.type == 0 || this.type == 11) {
            this.adjustValueForPageflip();
        }
    }
    
    private void adjustValueForPageflip() {
        this.value = (float)Math.round(this.value);
        if (this.type == 11) {
            final float n = (float)(this.controller.getBorderPageFlipBottom() - this.controller.getBorderPageFlipTop());
            if (Math.abs(this.value - this.oldValue) > n) {
                if (this.target - this.value > 0.0f) {
                    this.value = this.oldValue + n;
                }
                else {
                    this.value = this.oldValue - n;
                }
            }
        }
    }
    
    private void regainTime() {
        final float n = (this.timerEnd - this.timerStart) / (float)this.maxDelay;
        final int n2 = (int)n;
        for (int i = 0; i < n2; ++i) {
            this.value = this.calculateNewValue(this.value);
        }
        if (Math.abs(this.value - this.target) > 1.0E-7f) {
            final float newValue = this.calculateNewValue(this.value);
            this.value = this.value + ((n - n2) * (newValue - this.value));
        }
    }
    
    protected float calculateNewValue(float f) {
        float f2 = f;
        float f3 = this.target - f;
        int n = 1;
        float f4 = f3;
        if (f3 < 0.0f) {
            n = -1;
            f4 = Math.abs(f3);
        }
        if (f4 > 1.0E-7f) {
            f4 = Math.abs(f3 /= this.factor);
            if (f4 > this.maxStep) {
                f3 = (float)n * this.maxStep;
            } else if (f4 < this.minStep) {
                f3 = (float)n * this.minStep;
            }
            if (Math.abs(f - this.start) < 1.0E-7f) {
                f3 = (float)n * this.minStep;
            }
            f2 += f3;
            if (this.start < this.target) {
                if (f2 > this.target) {
                    f2 = this.target;
                }
            } else if (f2 < this.target) {
                f2 = this.target;
            }
        }
        return f2;
    }
    
    public void startDynamicAnimation(final float n, final float n2, final int n3, final boolean b, final AbstractWidget abstractWidget) {
        this.initializeAnimation(n, null, n2, n3, b, abstractWidget);
        this.startAnimation();
    }
    
    public void startDynamicAnimationDirectionChange(final float n, final float[] array, final float n2, final int n3, final boolean b, final AbstractWidget abstractWidget) {
        this.initializeAnimation(n, array, n2, n3, b, abstractWidget);
        this.isControllerAnimation = true;
        this.startNestedAnimationDirectionChange();
    }
    
    private void startAnimation() {
        this.restartTimer();
        this.animationStart = this.timerStart;
        this.activateAnimation();
        if (this.watchDogNeeded()) {
            if (this.animationWatchDog == null) {
                this.animationErrorTimer = new Timer("AnimationErrorTimer", 10, Animation.logAnimation, new TimerSyncer(this), 1L, true);
                this.animationWatchDog = Framework.getErrorManager().createWatchDog(5000L, new AnimationTimeoutAlarm(), "Animation timed out!", 0, 3, 0);
            }
            else {
                this.animationWatchDog.restart();
            }
        }
    }
    
    private boolean watchDogNeeded() {
        return this.isScreenChangeType(this.type);
    }
    
    protected void setGroupOpacityEnabled(final boolean b) {
        this.controller.getTerminal().getHWGManager().setGroupOpacityEnabled(0, b);
        this.controller.getTerminal().getHWGManager().setGroupOpacityEnabled(1, b);
    }
    
    private void startNestedAnimationDirectionChange() {
        if (this.nestedAnimation == null) {
            this.nestedAnimation = this.controller.getAnimation();
            this.nestedAnimation.addListener(this);
        }
        this.animationStart = System.currentTimeMillis();
        this.activateAnimation();
        this.nestedIndex = 0;
        this.nestedAnimation.setNestedIndex(this.nestedIndex);
        this.nestedAnimation.startDynamicAnimation(this.start, this.stopOvers[this.nestedIndex], this.type, this.fadeIn, this.repaintTarget);
    }
    
    protected void calculateDelays() {
        final float[] animationParameters = this.getAnimationParameters(this.type, this.nestedIndex, this.animateFast);
        final float n = animationParameters[3];
        final float n2 = animationParameters[4];
        int n3 = 0;
        float n4 = this.start;
        while (Math.abs(n4 - this.target) > 1.0E-7f) {
            ++n3;
            n4 = this.calculateNewValue(n4);
            if (n3 > 1000) {
                Animation.logAnimation.log(10000, "Animation#calcutlateDelays more than 1000 steps for animation with type: %1, start: %2, target: %3", this.type, this.start, this.target);
                Animation.logAnimation.log(10000, "Animation#calcutlateDelays more than 1000 steps  factor: %1, minStep: %2, maxStepFactor: %3", this.factor, this.minStep, this.maxStep);
                Animation.logAnimation.log(10000, "Animation#calcutlateDelays more than 1000 steps  minDuration: %1, maxDuration: %2", n, n2);
                break;
            }
        }
        if (n3 > 1) {
            this.minDelay = (int)(n - 20.0f - animationParameters[5]) / (n3 - 1);
            this.maxDelay = (int)(n2 - 20.0f - animationParameters[5]) / (n3 - 1);
        }
        else {
            this.minDelay = (int)(n - 20.0f);
            this.maxDelay = (int)(n2 - 20.0f);
        }
        this.checkDelays();
    }
    
    protected void checkDelays() {
        if (this.minDelay < 30) {
            this.minDelay = 30;
        }
        if (this.maxDelay < this.minDelay) {
            this.maxDelay = this.minDelay + 10;
        }
    }
    
    public void startScreenChangeAnimation(final int n, final boolean b) {
        Animation.logAnimation.log(1000000, "Animation#startScreenChangeAnimation nothing is done if this method is not overwritten");
    }
    
    public void setScreenChangeType(final int n) {
        Animation.logAnimation.log(1000000, "Animation#setScreenChangeType nothing is done if this method is not overwritten");
    }
    
    public void stopAnimation() {
        if (this.animationTimer != null && this.animationTimer.isRunning()) {
            this.animationTimer.cancel();
        }
        if (this.type == 0 || this.type == 11) {
            this.stopPageFlipAnimation();
        }
        if (this.type == 1) {
            ((IMenuManagerAnimate)this.controller.getWidget(0)).animationStopped(1);
        }
        this.deactivateAnimation();
        if (this.listener != null) {
            this.listener.animationFinished(this.type);
        }
        if (!this.controller.isAnimationRunning()) {
            this.checkMissingPaintAndDraw();
        }
    }
    
    private void checkMissingPaintAndDraw() {
        ArrayList arrayList = this.controller.getRegisteredPaintTargets();
        int n = arrayList.size();
        boolean bl = this.controller.getTerminal().getHWGManager().isDrawMissing();
        if (n > 0) {
            this.paintRegisteredTargets();
            bl = true;
        }
        if (bl) {
            this.paintAndDrawStandardTarget();
        }
    }
    
    public void finishAnimationSynchronously() {
        if (this.isAnimating) {
            this.value = this.target;
            this.calculateProgress();
            this.doAnimate();
        }
    }
    
    public boolean isAnimating() {
        return this.isAnimating;
    }
    
    public void setTarget(final float target) {
        this.target = target;
        this.start = this.value;
        this.oldValue = this.value;
        if (this.nestedAnimation != null && this.nestedAnimation.isAnimating()) {
            this.nestedAnimation.setTarget(target, this.animateFast);
        }
        else {
            final float[] animationParameters = this.getAnimationParameters(this.type, -1, this.animateFast);
            this.maxStep = Math.abs(target - this.start) / animationParameters[2];
            this.calculateDelays();
            this.animationTimer.setDelay(this.minDelay);
        }
    }
    
    public void setTarget(final float target, final boolean animateFast) {
        this.animateFast = animateFast;
        this.setTarget(target);
    }
    
    public void setFading(final boolean fadeIn) {
        this.fadeIn = fadeIn;
    }
    
    public float getTarget() {
        return this.target;
    }
    
    protected void calculateProgress() {
        switch (this.type) {
            case 8: {
                this.progress = 0.0f;
                break;
            }
            default: {
                if (Math.abs(this.value - this.target) < 1.0E-7f) {
                    this.progress = 1.0f;
                    break;
                }
                this.progress = (Math.abs(this.target - this.start) - Math.abs(this.target - this.value)) / Math.abs(this.target - this.start);
                break;
            }
        }
    }
    
    public float getProgress() {
        if (this.nestedIndex != -1) {
            if (Math.abs(this.value - this.target) < 1.0E-7f) {
                this.progress = 1.0f;
            } else {
                float[] fArray = this.getAnimationParameters(this.type, -1, false);
                float f = fArray[3];
                long l = System.currentTimeMillis();
                long l2 = l - this.animationStart;
                this.progress = (float)l2 / f;
                if (this.progress > 1.0f) {
                    this.progress = 1.0f;
                }
            }
        }
        return this.progress;
    }
    
    public void addListener(final AnimationListener listener) {
        this.listener = listener;
    }
    
    public void removeListener() {
        this.listener = null;
    }
    
    protected void animateListener() {
        if (this.listener != null) {
            this.listener.animate(this.type, this.value);
        }
        else {
            Animation.logAnimation.log(10000000, "Animation#animateListener no listener for animation registered");
        }
    }
    
    public void setController(final AnimationController controller) {
        this.controller = controller;
    }
    
    public void readAnimationParametersFromFile() {
        String string = this.getConfigFileName();
        if (string == null) {
            logAnimation.log(100000, "readAnimationParametersFromFile animationParametersFile could not be found!");
            return;
        }
        logAnimation.log(10000000, "Animation#readAnimationParametersFromFile animationParametersFile: %1 ", (Object)string);
        try {
            BufferedReader bufferedReader = new BufferedReader(new FileReader(string));
            String string2;
            int n = 46;
            int n3;
            String string3;
            int n2 = 61;
            int n4;
            String string4;
            float f;
            try {
                string2 = bufferedReader.readLine();
                while (string2 != null) {
                    if (string2.trim().length() > 0) {
                        n3 = string2.indexOf(n);
                        try {
                            string3 = string2.substring(0, n3);
                            n4 = string2.indexOf(n2);
                            string4 = string2.substring(n3 + 1, n4);
                            string4 = string4.trim();
                            f = Float.parseFloat(string2.substring(n4 + 1));
                            this.setAnimationParameter(string3, string4, f);
                        }
                        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
                            System.out.println("NextLine = " + string2);
                            indexOutOfBoundsException.printStackTrace();
                        }
                    }
                    string2 = bufferedReader.readLine();
                }
                logAnimation.log(10000000, "Animation#readAnimationParametersFromFile animationParameters read successfully!");
            }
            catch (IOException iOException) {
                logAnimation.log(10000000, "Animation#readAnimationParametersFromFile couldn't read parameters");
            }
        }
        catch (FileNotFoundException fileNotFoundException) {
            logAnimation.log(10000000, "Animation#readAnimationParametersFromFile couldn't find parameters file");
        }
    }
    
    protected abstract String getConfigFileName();
    
    public abstract void setAnimationParameters(final int p0, final float[] p1);
    
    protected abstract float[] getAnimationParameters(final int p0, final int p1, final boolean p2);
    
    private void setAnimationParameter(String string, String string2, float f) {
        int n2;
        int n;
        int n3 = -1;
        if (string.equalsIgnoreCase("FishcanMove")) {
            n2 = 20;
        } else if (string.equalsIgnoreCase("ComboBoxCursor")) {
            n2 = 3;
        } else if (string.equalsIgnoreCase("ComboBoxMorphing")) {
            n2 = 2;
        } else if (string.equalsIgnoreCase("CursorBar")) {
            n2 = 1;
        } else if (string.equalsIgnoreCase("Pageflip")) {
            n2 = 0;
        } else if (string.equalsIgnoreCase("MixedListShow")) {
            n2 = 9;
        } else if (string.equalsIgnoreCase("MixedListUpdate")) {
            n2 = 10;
        } else if (string.equalsIgnoreCase("RotaryCursor")) {
            n2 = 6;
        } else if (string.equalsIgnoreCase("SpellerCursor")) {
            n2 = 5;
        } else if (string.equalsIgnoreCase("ScreenFading")) {
            n2 = 7;
        } else if (string.equalsIgnoreCase("FadeStandard")) {
            n2 = 18;
        } else if (string.equalsIgnoreCase("ImportProgress")) {
            n2 = 15;
        } else if (string.equalsIgnoreCase("PopinKlimaHide")) {
            n2 = 17;
        } else if (string.equalsIgnoreCase("PopinKlimaShow")) {
            n2 = 17;
            n3 = 0;
        } else if (string.equalsIgnoreCase("PopinKlimaShowOvershot")) {
            n2 = 17;
            n3 = 1;
        } else {
            logAnimation.log(10000000, "Animation#setAnimationParameter unknown animationType %1", (Object)string);
            return;
        }
        if (string2.equalsIgnoreCase("Factor")) {
            n = 0;
        } else if (string2.equalsIgnoreCase("MinStep")) {
            n = 1;
        } else if (string2.equalsIgnoreCase("MaxStep")) {
            n = 2;
        } else if (string2.equalsIgnoreCase("MinDuration")) {
            n = 3;
        } else if (string2.equalsIgnoreCase("MaxDuration")) {
            n = 4;
        } else {
            logAnimation.log(10000000, "Animation#setAnimationParameter unknown parameter %1", (Object)string2);
            return;
        }
        this.getAnimationParameters((int)n2, (int)n3, (boolean)false)[n] = f;
        if (n2 == 0) {
            this.getAnimationParameters((int)11, (int)n3, (boolean)false)[n] = f;
        }
    }
    
    public void animate(final int n, final float value) {
        this.value = value;
        this.animateListener();
    }
    
    public void animationFinished(final int n) {
        if (this.stopOvers != null && this.nestedIndex > -1 && this.nestedIndex < this.stopOvers.length && Math.abs(this.value - this.stopOvers[this.nestedIndex]) < 1.0E-7f) {
            ++this.nestedIndex;
            this.nestedAnimation.setNestedIndex(this.nestedIndex);
            if (this.nestedIndex < this.stopOvers.length) {
                this.nestedAnimation.startDynamicAnimation(this.value, this.stopOvers[this.nestedIndex], this.type, this.fadeIn, this.repaintTarget);
            }
            else {
                this.nestedAnimation.startDynamicAnimation(this.value, this.target, this.type, this.fadeIn, this.repaintTarget);
            }
        }
        else {
            this.deactivateAnimation();
            if (this.listener != null) {
                this.listener.animationFinished(this.type);
            }
        }
    }
    
    protected void setNestedIndex(final int nestedIndex) {
        this.nestedIndex = nestedIndex;
    }
    
    protected void doWaitFading() {
        if (!this.controller.isAnimationRunning(4)) {
            float f = 0.0f;
            if (this.animationSteps < 6) {
                f = 1.0f - (float)this.animationSteps * 0.2f;
            } else {
                f = 0.0f;
                this.value = this.target;
            }
            this.listener.animate(this.type, f);
        }
    }
    
    public int getType() {
        return this.type;
    }
    
    public void setType(final int type) {
        this.type = type;
    }
    
    protected void handlePageFlipError() {
        this.pageFlipErrorOccured = true;
        Animation.logAnimation.log(10000, "Animation#handlePageFlipError error occured, will stop animation as soon as possible");
    }
    
    protected void showAnimationStatistics(boolean bl) {
        if (!this.isAnimating) {
            String[] stringArray = new String[3];
            stringArray[0] = Animation.getAnimationName(this.type);
            long l = System.currentTimeMillis() - this.animationStart;
            stringArray[1] = "total time: " + l + "ms steps: " + this.animationSteps;
            float f = (float)this.animationSteps / ((float)(System.currentTimeMillis() - this.animationStart) / 1000.0f);
            stringArray[2] = "updates per second: " + f;
            this.controller.getTerminal().getStatistics().showStatistics(2, stringArray, bl);
        }
    }
    
    public static String getAnimationName(int n) {
        String string;
        switch (n) {
            case 0: {
                string = "pageflip animation";
                break;
            }
            case 1: {
                string = "cursor animation";
                break;
            }
            case 2: {
                string = "combobox morphing animation";
                break;
            }
            case 3: {
                string = "combobox cursor animation";
                break;
            }
            case 4: {
                string = "screen change animation";
                break;
            }
            case 5: {
                string = "speller cursor animation";
                break;
            }
            case 6: {
                string = "rotary cursor animation";
                break;
            }
            case 7: {
                string = "screen fading animation";
                break;
            }
            case 8: {
                string = "wait fading animation";
                break;
            }
            case 9: {
                string = "mixed list show animation";
                break;
            }
            case 10: {
                string = "mixed list update animation";
                break;
            }
            case 11: {
                string = "pageflip animation infinite";
                break;
            }
            case 13: {
                string = "sidebar morphing animation";
                break;
            }
            case 14: {
                string = "sidebar cursor animation";
                break;
            }
            case 15: {
                string = "import progress animation";
                break;
            }
            case 17: {
                string = "popin klima animation";
                break;
            }
            case 18: {
                string = "dafe standard animation";
                break;
            }
            case 19: {
                string = "crossfading animation";
                break;
            }
            case 20: {
                string = "fishcan move only animation";
                break;
            }
            case 21: {
                string = "fishcan move + crossfading animation";
                break;
            }
            case 22: {
                string = "fishcan move + backgroundfading animation";
                break;
            }
            case 23: {
                string = "fishcan move + crossfading + backgroundfading animation";
                break;
            }
            case 24: {
                string = "screen change fake animation";
                break;
            }
            case 25: {
                string = "screen change no animation";
                break;
            }
            case 26: {
                string = "scrollbar animation";
                break;
            }
            case 27: {
                string = "wizard pageflip animation";
                break;
            }
            case 28: {
                string = "dialog vertical animation";
                break;
            }
            case 29: {
                string = "dialog horizontal animation";
                break;
            }
            case 30: {
                string = "wizard highlight animation";
                break;
            }
            case 31: {
                string = "drawer open animation";
                break;
            }
            case 62: {
                string = "partial popup fading animation";
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "HWGManager#getAnimationName unknown animationtype %1", (long)n);
                string = "Unknown animationtype";
            }
        }
        return string;
    }
    
    static {
        showAnimationStatistics = (System.getProperty("showAnimationStatistics") != null);
        Animation.logAnimation = Framework.getLogChannel("Fw.Animation");
    }
    
    private class AnimationTimeoutAlarm implements Runnable
    {
        public void run() {
            Animation.this.animationErrorTimer.start();
        }
    }
}
