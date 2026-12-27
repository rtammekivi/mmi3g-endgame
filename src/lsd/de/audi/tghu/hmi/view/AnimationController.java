/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.IAnimation;
import de.audi.atip.hmi.view.IAnimationController;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractFishcanWidget;
import de.audi.tghu.hmi.view.AbstractScrollBarWidget;
import de.audi.tghu.hmi.view.AbstractStatusBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.DisplayControllerWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManagerAnimate;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.ScreenWidget;
import java.util.ArrayList;

public abstract class AnimationController
implements IAnimationController {
    protected static final String TEXT_UNKNOWN_SCREENTYPE = "UNKNOWN SCREENTYPE";
    protected static final String TEXT_REARVIEW = "REARVIEW";
    protected static final String TEXT_VIDEO = "VIDEO";
    protected static final String TEXT_TV = "TV";
    protected static final String TEXT_BROWSER = "BROWSER";
    protected static final String TEXT_MAP = "MAP";
    protected static final String TEXT_HMI_ONLY = "HMI_ONLY";
    public static final int WIDGET_MENU = 0;
    public static final int WIDGET_CURSORBAR = 1;
    public static final int WIDGET_FISHCAN = 2;
    public static final int WIDGET_STATUSBAR = 3;
    public static final int WIDGET_FADING = 4;
    public static final int WIDGET_SCREEN = 5;
    public static final int WIDGET_SCROLLBAR = 6;
    public static final int WIDGET_BUTTON_CONTAINER = 7;
    protected static final int[] noAnimationNeeded = new int[]{25, 25};
    private final int menuClippingWidth = 700;
    public final ArrayList[] actualAnimations = new ArrayList[63];
    protected ArrayList fadingWidgets = new ArrayList(10);
    private int borderPageFlipTop;
    private int borderPageFlipBottom;
    private HMITerminalImpl terminal;
    protected ScreenWidget screen;
    protected AbstractFishcanWidget fishcan;
    protected IMenuManagerAnimate menu;
    protected AbstractStatusBarWidget statusBar;
    protected AbstractCursorBarWidget cursorBar;
    protected AbstractScrollBarWidget scrollBar;
    private ArrayList animations = new ArrayList(10);
    private boolean hmiFadedIn = true;
    private ArrayList priorityQueue = new ArrayList();
    private ArrayList registeredPaintTargets = new ArrayList();

    public AnimationController() {
    }

    private void registerMenu(IMenuManagerAnimate iMenuManagerAnimate) {
        this.menu = iMenuManagerAnimate;
        this.borderPageFlipTop = iMenuManagerAnimate.getY();
        Layout layout = this.terminal.getLayout();
        int n = layout.getRowOverall();
        int n2 = iMenuManagerAnimate.getVisibleRows() * n - (n - layout.getRowHeight());
        this.borderPageFlipBottom = this.borderPageFlipTop + n2;
    }

    public void startWaitAnimation() {
        if (this.cursorBar != null) {
            this.cursorBar.startWaitAnimation(0);
        } else {
            Animation.logAnimation.log(10000000, "Animation#startWaitAnimation no cursor to fade");
        }
    }

    public void stopWaitAnimation() {
        this.stopAnimation(8);
        if (this.cursorBar != null) {
            this.cursorBar.setCompositesDirty(true);
        }
    }

    public void prepareAnimation(int n) {
        switch (n) {
            case 0: 
            case 11: {
                this.stopAnimation(1);
                break;
            }
            default: {
                Animation.logAnimation.log(10000000, "Animation#prepareAnimation nothing to prepare for type: %1", (long)n);
            }
        }
    }

    public void prepareMenuClipping(int n) {
        if (this.menu == null || this.cursorBar == null) {
            Animation.logAnimation.log(10000, "Animation#prepareMenuClipping can't compute clipping without menu or cursorbar");
            this.terminal.getHWGManager().setMenuClipping(200, 100.0f, 400.0f, 400, n);
            return;
        }
        this.terminal.getHWGManager().setMenuClipping(this.menu.getX() + this.cursorBar.getCursorWidth(), this.borderPageFlipTop, this.borderPageFlipBottom, 700, n);
    }

    private void stopAnimation(final int n) {
        if (this.isAnimationRunning(n)) {
            final ArrayList list = this.actualAnimations[n];
            final Animation[] array = new Animation[list.size()];
            list.toArray(array);
            for (int i = 0; i < array.length; ++i) {
                array[i].stopAnimation();
            }
        }
    }

    protected ArrayList getRunningAnimation(int n) {
        if (this.isAnimationRunning(n)) {
            return this.actualAnimations[n];
        }
        return null;
    }

    public void newScreenConnected(ScreenWidget screenWidget) {
        if (this.isHidingNeededForStandardComposite(screenWidget)) {
            this.hideStandardComposite();
        }
        this.screen = screenWidget;
        this.deregisterWidgets();
    }

    protected void deregisterWidgets() {
        this.fishcan = null;
        this.menu = null;
        this.cursorBar = null;
        this.statusBar = null;
        this.scrollBar = null;
        this.fadingWidgets.clear();
    }

    private void hideStandardComposite() {
        this.terminal.getHWGManager().setOpacity(0, 0.0f);
        this.setHMIFadedIn(false);
    }

    public void start() {
        this.screen = null;
        for (int i = 0; i < this.actualAnimations.length; ++i) {
            this.actualAnimations[i] = new ArrayList();
        }
    }

    public void stop() {
        this.screen = null;
        for (int i = 0; i < this.actualAnimations.length; ++i) {
            this.actualAnimations[i] = null;
        }
        this.clearAnimationCache();
    }

    public void stopAllAnimations(boolean bl) {
        for (int i = 0; i < this.actualAnimations.length; ++i) {
            if (bl && (i == 17 || i == 62)) continue;
            this.stopAnimation(i);
        }
    }

    public boolean isAnimationRunning(int n) {
        if (n == 4) {
            return this.isScreenChangeAnimationRunning();
        }
        return this.actualAnimations[n].size() > 0;
    }

    private boolean isScreenChangeAnimationRunning() {
        if (this.actualAnimations[19].size() > 0) {
            return true;
        }
        if (this.actualAnimations[20].size() > 0) {
            return true;
        }
        if (this.actualAnimations[22].size() > 0) {
            return true;
        }
        if (this.actualAnimations[23].size() > 0) {
            return true;
        }
        if (this.actualAnimations[24].size() > 0) {
            return true;
        }
        if (this.actualAnimations[4].size() > 0) {
            return true;
        }
        return false;
    }

    public boolean isAnimationRunning() {
        for (int i = 0; i < this.actualAnimations.length; ++i) {
            if (!(this.actualAnimations[i].size() <= 0)) {
                return true;
            }
        }
        return false;
    }

    public Animation getAnimation() {
        if (!this.animations.isEmpty()) {
            return (Animation)this.animations.remove(0);
        }
        Animation animation = this.createAnimation();
        animation.setController(this);
        return animation;
    }

    private void clearAnimationCache() {
        this.animations.clear();
    }

    public IAnimation getIAnimation() {
        if (!this.animations.isEmpty()) {
            return (Animation)this.animations.remove(0);
        }
        Animation animation = this.createAnimation();
        animation.setController(this);
        return animation;
    }

    public void releaseAnimation(IAnimation iAnimation) {
        this.releaseAnimation((Animation)iAnimation);
    }

    public void releaseAnimation(Animation animation) {
        animation.removeListener();
        if (animation.isAnimating()) {
            animation.stopAnimation();
        }
        this.animations.add(animation);
    }

    protected abstract Animation createAnimation();

    public HMITerminalImpl getTerminal() {
        return this.terminal;
    }

    public int getBorderPageFlipTop() {
        return this.borderPageFlipTop;
    }

    public int getBorderPageFlipBottom() {
        return this.borderPageFlipBottom;
    }

    public void deactivateAnimation(int n, Animation animation) {
        this.actualAnimations[n].remove(animation);
        this.priorityQueue.remove(animation);
    }

    public void activateAnimation(int n, Animation animation) {
        if (this.actualAnimations[n].contains(animation)) {
            Animation.logAnimation.log(10000, "AnimationController#activateAnimation animation with type %1 is already acitvated, setTarget should be called instead", (long)animation.getType());
            return;
        }
        this.actualAnimations[n].add(animation);
        int n2 = animation.minDelay;
        int n3 = this.priorityQueue.size();
        for (int i = 0; i < n3; ++i) {
            if (!(n2 >= ((Animation)this.priorityQueue.get((int)i)).minDelay)) {
                this.priorityQueue.add(i, animation);
                break;
            }
        }
        if (n3 == this.priorityQueue.size()) {
            this.priorityQueue.add(animation);
        }
        Animation.logAnimation.log(10000000, "AnimationController#activateAnimation shortest delay is %1 ", (long)((Animation)this.priorityQueue.get((int)0)).minDelay);
    }

    public ArrayList getFadingWidgets() {
        return this.fadingWidgets;
    }

    public void setTerminal(HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
    }

    public void setHMIFadedIn(boolean bl) {
        this.hmiFadedIn = bl;
    }

    protected boolean isHMIFadedIn() {
        return this.hmiFadedIn;
    }

    protected abstract boolean isHidingNeededForStandardComposite(ScreenWidget var1);

    protected void logScreenChangeEngine(int[] nArray, Screen screen, Screen screen2, int n, int[] nArray2) {
        LogChannel logChannel = Animation.logAnimation;
        if (logChannel != null) {
            String string = Animation.getAnimationName(nArray[0]);
            String string2 = Animation.getAnimationName(nArray[1]);
            String string3 = Animation.getAnimationName(n);
            int n2 = Framework.getHMIService().getDisplayManager().getCurrentContextID(this.getTerminal().getTerminalID());
            int n3 = screen.getID();
            String string4 = this.getScreenTypeName(((ScreenWidget)screen).getScreenType());
            DisplayControllerWidget displayControllerWidget = ((ScreenWidget)screen).getDisplayController();
            int n4 = screen2.getID();
            String string5 = this.getScreenTypeName(((ScreenWidget)screen2).getScreenType());
            DisplayControllerWidget displayControllerWidget2 = ((ScreenWidget)screen2).getDisplayController();
            String string6 = Animation.getAnimationName(nArray2[0]);
            String string7 = Animation.getAnimationName(nArray2[1]);
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes calculated new animationtypes");
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes modelledAnimationType for currentScreen: %1", (Object)string);
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes modelledAnimationType for targetScreen: %1", (Object)string2);
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes current screen-leave-type: %1", (Object)string3);
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes currentContext: %1", (long)n2);
            if (this.isHMIFadedIn()) {
                logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes HMI is faded in");
            } else {
                logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes HMI is not faded in");
            }
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes currentScreenID: %1", (long)n3);
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes currentScreenType: %1", (Object)string4);
            if (displayControllerWidget != null) {
                logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes currentScreen has displayController with contextID: %1", (long)displayControllerWidget.getModelContextID());
            } else {
                logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes currentScreen has no displayController, its context must be HMI_ONLY");
            }
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes targetScreenID: %1", (long)n4);
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes targetScreenType: %1", (Object)string5);
            if (displayControllerWidget2 != null) {
                logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes targetScreen has displayController with contextID: %1", (long)displayControllerWidget2.getModelContextID());
            } else {
                logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes targetScreen has no displayController, its context must be HMI_ONLY");
            }
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes ########computedAnimationType for currentScreen: %1", (Object)string6);
            logChannel.log(10000000, "AnimationControllerEvolution#getScreenChangetypes ########computedAnimationType for targetScreen: %1", (Object)string7);
        }
    }

    protected boolean checkParameters(int[] nArray, Screen screen, Screen screen2, int n) {
        if (this.screen != null && screen == null) {
            Animation.logAnimation.log(10000000, "AnimationControllerEvolution#checkParameters currentScreen is null");
            return false;
        }
        if (screen2 == null) {
            Animation.logAnimation.log(10000000, "AnimationControllerEvolution#checkParameters targetScreen is null");
            return false;
        }
        if (nArray == null || nArray.length != 2) {
            Animation.logAnimation.log(10000000, "AnimationControllerEvolution#checkParameters modelledTypes == null or length != 2");
            return false;
        }
        if (!this.isValidScreenChangeType(nArray[0]) || !this.isValidScreenChangeType(nArray[1])) {
            Animation.logAnimation.log(10000000, "AnimationControllerEvolution#checkParameters unknown screenchangetypes for modelled animations");
            return false;
        }
        if (!this.isValidScreenChangeType(n)) {
            Animation.logAnimation.log(10000000, "AnimationControllerEvolution#checkParameters type for currentScreenLeaveAnimation is unknown");
            return false;
        }
        return true;
    }

    private boolean isValidScreenChangeType(int n) {
        switch (n) {
            case 25: {
                return true;
            }
            case 24: {
                return true;
            }
            case 19: {
                return true;
            }
            case 20: {
                return true;
            }
            case 21: {
                return true;
            }
            case 22: {
                return true;
            }
            case 23: {
                return true;
            }
        }
        return false;
    }

    protected String getScreenTypeName(int n) {
        switch (n) {
            case 0: {
                return TEXT_HMI_ONLY;
            }
            case 1: {
                return TEXT_MAP;
            }
            case 4: {
                return TEXT_BROWSER;
            }
            case 2: {
                return TEXT_TV;
            }
            case 3: {
                return TEXT_VIDEO;
            }
            case 5: {
                return TEXT_REARVIEW;
            }
        }
        return TEXT_UNKNOWN_SCREENTYPE;
    }

    public boolean drawForAnimation(Animation animation) {
        if (this.priorityQueue.size() > 0) {
            if (this.priorityQueue.get(0) == animation) {
                Animation.logAnimation.log(10000000, "AnimationController#drawForAnimation draw needed %1 ", (Object)animation);
                return true;
            }
            Animation.logAnimation.log(10000000, "AnimationController#drawForAnimation draw not needed %1 ", (Object)animation);
            return false;
        }
        Animation.logAnimation.log(10000000, "AnimationController#drawForAnimation draw needed %1 ", (Object)animation);
        return true;
    }

    public void registerPaintTarget(Screen screen) {
        if (!this.registeredPaintTargets.contains(screen)) {
            this.registeredPaintTargets.add(screen);
        } else {
            Animation.logAnimation.log(10000000, "AnimationController#registerPaintTarget paintTarget was already registered, should not happen %1 ", (Object)screen);
        }
    }

    public boolean isPaintTargetRegistered(Screen screen) {
        return this.registeredPaintTargets.contains(screen);
    }

    public void deregisterPaintTarget(Screen screen) {
        this.registeredPaintTargets.remove(screen);
    }

    public ArrayList getRegisteredPaintTargets() {
        return this.registeredPaintTargets;
    }

    public void clearRegisteredPaintTargets() {
        this.registeredPaintTargets.clear();
    }

    public void registerWidget(AbstractWidget abstractWidget, int n) {
        switch (n) {
            case 1: {
                this.cursorBar = (AbstractCursorBarWidget)abstractWidget;
                break;
            }
            case 3: {
                this.statusBar = (AbstractStatusBarWidget)abstractWidget;
                break;
            }
            case 2: {
                this.fishcan = (AbstractFishcanWidget)abstractWidget;
                break;
            }
            case 0: {
                this.registerMenu((IMenuManagerAnimate)((Object)abstractWidget));
                break;
            }
            case 4: {
                this.fadingWidgets.add(abstractWidget);
                break;
            }
            case 6: {
                this.scrollBar = (AbstractScrollBarWidget)abstractWidget;
                break;
            }
            default: {
                Animation.logAnimation.log(100000, "AnimationController#registerWidget unknown widgetType: %1", (long)n);
            }
        }
    }

    public AbstractWidget getWidget(int n) {
        switch (n) {
            case 1: {
                return this.cursorBar;
            }
            case 3: {
                return this.statusBar;
            }
            case 2: {
                return this.fishcan;
            }
            case 0: {
                return (AbstractWidget)((Object)this.menu);
            }
            case 5: {
                return this.screen;
            }
            case 6: {
                return this.scrollBar;
            }
        }
        Animation.logAnimation.log(100000, "AnimationController#getWidget unknown widgetType: %1", (long)n);
        return null;
    }
}

