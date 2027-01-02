// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.hmi.event.SDSEvent;
import fi.hybrid.a2dg.Transform;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TouchEvent;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.event.KeyEvent;
import fi.hybrid.a2dg.Graphics2D;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.atip.hmi.model.HMIModel;
import fi.hybrid.hwg.Font;
import fi.hybrid.a2dg.SolidPaint;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.HMITerminal;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.DisplayControllerWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManagerAnimate;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SDSEventListener;
import de.audi.tghu.hmi.view.TextReplacement;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;

public class ScreenWidget extends AbstractWidget implements Screen, TimerListener
{
    public static final int PROCESS_NOTHING = 0;
    public static final int PROCESS_INC_MENU_ENTER = 1;
    public static final int PROCESS_KEY_BACK = 2;
    private static final int DEFAULT_COLOR_SCHEME = 0;
    public static final int LOCK_ALL = 0;
    public static final int LOCK_DDS_ONLY = 1;
    public static final int LOCK_DDS_HK_RETURN = 2;
    protected HMIView[] views;
    private int defaultSKKeyCode;
    protected int id;
    protected int position;
    protected int priority;
    protected int[] replacementIDs;
    protected AbstractWidget[][] conditionWidgets;
    protected AbstractWidget[] replacementWidgets;
    private int listenKeyCode;
    private int colorModelId;
    private int colorScheme;
    private boolean locked;
    private int lockMode;
    private int[] states;
    private int screenType;
    private Timer idleTimer;
    private int idleTime;
    private int idleTimerModelID;
    private DisplayControllerWidget displayController;
    private long lastModelUpdateTime;
    private boolean errorOccured;
    private boolean rcEnabled;
    private static final int UPDATE_DELTA_TIME = 100;
    private static final LogChannel screenLogChannel;
    
    public ScreenWidget() {
        this.defaultSKKeyCode = -1;
        this.replacementIDs = null;
        this.conditionWidgets = null;
        this.replacementWidgets = null;
        this.listenKeyCode = -1;
        this.colorModelId = 0;
        this.colorScheme = 0;
        this.locked = false;
        this.lockMode = 0;
        this.states = null;
        this.screenType = 0;
        this.idleTimer = null;
        this.idleTime = 0;
        this.idleTimerModelID = -1;
        this.lastModelUpdateTime = 0L;
        this.errorOccured = false;
        this.rcEnabled = false;
        super.role |= 0x10000;
        this.setBounds(0, 0, 800, 480);
    }
    
    public ScreenWidget(final int id) {
        this.defaultSKKeyCode = -1;
        this.replacementIDs = null;
        this.conditionWidgets = null;
        this.replacementWidgets = null;
        this.listenKeyCode = -1;
        this.colorModelId = 0;
        this.colorScheme = 0;
        this.locked = false;
        this.lockMode = 0;
        this.states = null;
        this.screenType = 0;
        this.idleTimer = null;
        this.idleTime = 0;
        this.idleTimerModelID = -1;
        this.lastModelUpdateTime = 0L;
        this.errorOccured = false;
        this.rcEnabled = false;
        this.id = id;
        super.role |= 0x10000;
        this.setBounds(0, 0, 800, 480);
    }
    
    public int[] getConditionIDs() {
        return super.conditionIDs;
    }
    
    public void setConditionModelIds(final int[] conditionIDs) {
        super.conditionIDs = conditionIDs;
    }
    
    public void setConditionWidgets(final int[] conditionIDs, final AbstractWidget[][] conditionWidgets) {
        super.conditionIDs = conditionIDs;
        this.conditionWidgets = conditionWidgets;
    }
    
    public int getDefaultSKKeyCode() {
        return this.defaultSKKeyCode;
    }
    
    public void setDefaultSK(final int defaultSKKeyCode) {
        this.defaultSKKeyCode = defaultSKKeyCode;
    }
    
    public void setID(final int id) {
        this.id = id;
    }
    
    public void setTerminal(final HMITerminal hmiTerminal) {
        super.terminal = (HMITerminalImpl)hmiTerminal;
    }
    
    public HMITerminal getTerminal() {
        return super.terminal;
    }
    
    public void setState(final int[] states) {
        this.states = states;
    }
    
    public int getID() {
        return this.id;
    }
    
    public void setKeyCode(final int listenKeyCode) {
        this.listenKeyCode = listenKeyCode;
    }
    
    public void setRemoteControlled(final boolean rcEnabled) {
        this.rcEnabled = rcEnabled;
    }
    
    public void setPriority(final int priority) {
        this.priority = priority;
    }
    
    public int getPriority() {
        return this.priority;
    }
    
    public int[] getReplacementIDs() {
        return this.replacementIDs;
    }
    
    public void setReplacementWidgets(final int[] replacementIDs, final AbstractWidget[] replacementWidgets) {
        this.replacementIDs = replacementIDs;
        this.replacementWidgets = replacementWidgets;
    }
    
    public void setScreenFactory(final AbstractScreenFactory screenFactory) {
        super.screenFactory = screenFactory;
    }
    
    public AbstractScreenFactory getScreenFactory() {
        return super.screenFactory;
    }
    
    public void setViews(final HMIView[] views) {
        this.views = views;
    }
    
    public HMIView[] getViews() {
        return this.views;
    }
    
    public int getContextColor() {
        if (this.paints == null) {
            return -1;
        }
        final int n = (this.colorScheme << 2) + 1;
        return Theme.graphics(this.paints[(n < this.paints.length) ? n : 1].getColor());
    }
    
    /** The black screens (display off, sleep) and bare pop-ups have no frame and stay as they are. */
    private boolean hasFrame() {
        if (this.children != null) {
            for (int i = 0; i < this.children.size(); ++i) {
                if (this.children.get(i) instanceof AbstractFishcanWidget) {
                    return true;
                }
            }
        }
        return false;
    }

    private boolean isOpaque() {
        switch (this.screenType) {
            case 0:
            case 2:
            case 3:
            case 6: {
                return this.displayController == null || this.displayController.getModelContextID() == 0;
            }
        }
        return false;
    }

    /** Section whose background this screen gets, -1 when a map, video or browser shows through it. */
    int getBackgroundSection() {
        if ((!Theme.isEnabled() && !Theme.isLight()) || !this.hasFrame() || !this.isOpaque()) {
            return -1;
        }
        if (Theme.isLight()) {
            return 0;
        }
        if (this.paints == null || this.paints.length < 2) {
            return -1;
        }
        final int n = (this.colorScheme << 2) + 1;
        return Theme.section(this.paints[(n < this.paints.length) ? n : 1].getColor());
    }

    public void connected(boolean z) {
        try {
            screenLogChannel.log(10000000, "ScreenWidget#connected is called, screen id: %2 reinit: %1", z, this.id);
            HWGManager hWGManager = this.terminal.getHWGManager();
            hWGManager.makeContextCurrent();
            hWGManager.newScreenConnected(this);
            this.terminal.getAnimationController().newScreenConnected(this);
            executeAllConditions();
            this.colorScheme = 0;
            if (this.colorModelId > 0) {
                if (AbstractWidget.hmiService != null) {
                    HMIModel model = AbstractWidget.hmiService.getModel(this.colorModelId);
                    if (model != null && 2 == model.getModelType()) {
                        this.colorScheme = ((ChoiceModelGUI) model).getValue();
                    } else {
                        screenLogChannel.log(10000, "ScreenWidget#connected color model is null or has wrong model type - cannot set correct color scheme. colorModel is %1", model);
                    }
                } else {
                    screenLogChannel.log(10000, "ScreenWidget#connected hmiService is null");
                }
            }
            if (this.idleTimerModelID != -1 && this.idleTimer == null && this.idleTime > 0) {
                this.idleTimer = new Timer(this.idleTime, true, new TimerSyncer(this));
                this.idleTimer.restart();
            }
            RedrawContext redrawContext = this.terminal.getRedrawContext();
            redrawContext.setPaints(null);
            redrawContext.setFonts(null);
            redrawContext.setColorScheme(this.colorScheme);
            if (this.children != null) {
                WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
                widgetPersistenceManager.setScreenState(this.states);
                AbstractWidget abstractWidget = null;
                int size = this.children.size();
                for (int i = 0; i < size; i++) {
                    abstractWidget = (AbstractWidget) this.children.get(i);
                    if (abstractWidget != null) {
                        if (abstractWidget.isInstance(128)) {
                            abstractWidget.setParent(this);
                        }
                        abstractWidget.connected(this.terminal, this.screenFactory, z);
                    }
                }
            }
            this.errorOccured = false;
        } catch (Exception e) {
            AbstractWidget.logChannel.log(10000, "ScreenWidget#connected error ocurred in screen with ID %1", this.id);
            this.terminal.getHWGManager().doErrorHandling(e, this.id);
            this.errorOccured = true;
        }
    }
    
    public void disconnecting() {
        try {
            ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#disconnecting is called, screen id: %1 ", this.id);
            if (this.idleTimer != null) {
                this.idleTimer.cancel();
                this.idleTimer = null;
            }
            if (super.terminal.getAnimationController().isPaintTargetRegistered(this)) {
                super.terminal.getAnimationController().deregisterPaintTarget(this);
                ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#disconnecting still registered for repainting, deregistering now: %1", this);
            }
            final HWGManager hwgManager = super.terminal.getHWGManager();
            hwgManager.makeContextCurrent();
            super.terminal.getAnimationController().stopAllAnimations(true);
            hwgManager.clearStandardContainerComposites();
            super.terminal.getWidgetPersistenceManager().storeBegin();
            super.disconnecting();
            this.setLocked(false);
            this.errorOccured = false;
        }
        catch (final Exception ex) {
            AbstractWidget.logChannel.log(10000, "ScreenWidget#disconnecting error ocurred in screen with ID %1", this.id);
            super.terminal.getHWGManager().doErrorHandling(ex, this.id);
            this.errorOccured = true;
        }
    }
    
    public void paint() {
        ((FwHMI)AbstractWidget.hmiService).logTimestamp("ScreenWidget#paint starting");
        try {
            if (this.errorOccured) {
                AbstractWidget.logChannel.log(10000, "ScreenWidget#paint not painting, error ocurred in screen with ID %1", this.id);
            }
            else {
                this.managePaint(super.terminal.getRedrawContext());
            }
        }
        catch (final Exception ex) {
            this.errorOccured = true;
            ScreenWidget.screenLogChannel.log(1000, "ScreenWidget#paint - illegal state exception - maybe target was bound - try to release target", ex);
            try {
                Graphics2D.getInstance().releaseTarget();
            }
            catch (final IllegalStateException ex2) {
                ScreenWidget.screenLogChannel.log(1000, "ScreenWidget#paint - releaseTarget call failed - (maybe no target was bound, or other problems during release occured)", ex);
            }
            super.terminal.getHWGManager().doErrorHandling(ex, this.id);
        }
        ((FwHMI)AbstractWidget.hmiService).logTimestamp("ScreenWidget#paint finished");
    }
    
    public void keyPressed(final KeyEvent keyEvent) {
        if (!this.errorOccured) {
            try {
                ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyPressed is called - locked is %1", this.locked);
                this.checkMissingPaint();
                if (this.idleTimer != null) {
                    this.idleTimer.restart();
                }
                final int keyCode = keyEvent.getKeyCode();
                if (this.locked) {
                    ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyPressed event keyCode: %1 received while screen is locked - event ignored", keyCode);
                    switch (this.lockMode) {
                        case 0: {
                            keyEvent.consume();
                            break;
                        }
                        case 2: {
                            if (keyCode == 17 || keyCode == 15) {
                                keyEvent.consume();
                                break;
                            }
                            this.processKeyPressed(keyEvent);
                            break;
                        }
                        case 1: {
                            if (keyCode == 17) {
                                keyEvent.consume();
                                break;
                            }
                            this.processKeyPressed(keyEvent);
                            break;
                        }
                        default: {
                            ScreenWidget.screenLogChannel.log(100000, "ScreenWidget#keyPressed unknown lockMode event keyCode: %1 received, lockMode: ", keyCode, this.lockMode);
                            this.processKeyPressed(keyEvent);
                            break;
                        }
                    }
                }
                else {
                    this.processKeyPressed(keyEvent);
                }
            }
            catch (final Exception ex) {
                AbstractWidget.logChannel.log(10000, "ScreenWidget#keyPressed error ocurred in screen with ID %1", this.id);
                super.terminal.getHWGManager().doErrorHandling(ex, this.id);
                this.errorOccured = true;
            }
        }
    }
    
    private void processKeyPressed(final KeyEvent keyEvent) {
        ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#processKeyPressed is called - locked is %1", this.locked);
        final int keyCode = keyEvent.getKeyCode();
        super.keyPressed(keyEvent);
        if (keyEvent.isConsumed() && (keyCode == 17 || keyCode == 15)) {
            this.doCheckedRepaint();
        }
        else if (this.listenKeyCode != 0 && ((keyCode == 17 && (this.listenKeyCode & 0x1) != 0x0) || (keyCode == 15 && (this.listenKeyCode & 0x2) != 0x0)) && this.hasState(36)) {
            if (super.model != null) {
                final int modelType = super.model.getModelType();
                if (modelType == 1 || modelType == 2) {
                    keyEvent.consume();
                    final ButtonModelGUI buttonModelGUI = (ButtonModelGUI)super.model;
                    buttonModelGUI.keyPressed();
                    buttonModelGUI.keyTyped();
                }
                else {
                    ScreenWidget.screenLogChannel.log(100000000, "ScreenWidget#keyPressed wrong model type: %1 ", super.model.getModelType());
                }
            }
            else if (super.event != 0) {
                keyEvent.consume();
                this.fireSMEvent(0, super.event);
            }
            else {
                ScreenWidget.screenLogChannel.log(100000000, "ScreenWidget#keyPressed(1) event keyCode: %1 is not consumed by widgets ", keyCode);
            }
        }
        else {
            ScreenWidget.screenLogChannel.log(100000000, "ScreenWidget#keyPressed(2) event keyCode: %1 is not consumed by widgets ", keyCode);
        }
    }
    
    public void keyReleased(final KeyEvent keyEvent) {
        if (!this.errorOccured) {
            try {
                ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyReleased is called - locked is %1", this.locked);
                this.checkMissingPaint();
                final int keyCode = keyEvent.getKeyCode();
                if (this.locked && (keyCode == 17 || keyCode == 15)) {
                    keyEvent.consume();
                    ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyReleased event keyCode: %1 received while screen is locked - event ignored", keyCode);
                }
                else {
                    super.keyReleased(keyEvent);
                    if (keyEvent.isConsumed() && (keyCode == 17 || keyCode == 15)) {
                        this.doCheckedRepaint();
                    }
                    else {
                        ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyReleased evt is NOT consumed after widgets - NO repaint is triggered");
                    }
                }
            }
            catch (final Exception ex) {
                AbstractWidget.logChannel.log(10000, "ScreenWidget#keyReleased error ocurred in screen with ID %1", this.id);
                super.terminal.getHWGManager().doErrorHandling(ex, this.id);
                this.errorOccured = true;
            }
        }
    }
    
    public void keyTurned(final WheelButtonEvent wheelButtonEvent) {
        if (!this.errorOccured) {
            try {
                ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyTurned is called - locked is %1", this.locked);
                this.checkMissingPaint();
                if (this.idleTimer != null) {
                    this.idleTimer.restart();
                }
                if (!this.locked) {
                    super.keyTurned(wheelButtonEvent);
                    if (wheelButtonEvent.isConsumed()) {
                        this.doCheckedRepaint();
                    }
                    else {
                        ScreenWidget.screenLogChannel.log(1000000, "ScreenWidget#keyTurned evt is NOT consumed after widgets - repaint is NOT triggered");
                    }
                }
                else {
                    ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyTurned event received while screen is locked - event ignored");
                }
            }
            catch (final Exception ex) {
                AbstractWidget.logChannel.log(10000, "ScreenWidget#keyTurned error ocurred in screen with ID %1", this.id);
                super.terminal.getHWGManager().doErrorHandling(ex, this.id);
                this.errorOccured = true;
            }
        }
    }
    
    public void keyMoved(final JoystickEvent joystickEvent) {
        if (!this.errorOccured) {
            try {
                ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyReleased is called - locked is %1", this.locked);
                this.checkMissingPaint();
                if (!this.locked) {
                    super.keyMoved(joystickEvent);
                    if (joystickEvent.isConsumed()) {
                        this.doCheckedRepaint();
                    }
                    else {
                        ScreenWidget.screenLogChannel.log(1000000, "ScreenWidget#keyMoved evt is NOT consumed after widgets - repaint is NOT triggered");
                    }
                }
                else {
                    ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#keyMoved event received while screen is locked - event ignored");
                }
            }
            catch (final Exception ex) {
                AbstractWidget.logChannel.log(10000, "ScreenWidget#keyMoved error ocurred in screen with ID %1", this.id);
                super.terminal.getHWGManager().doErrorHandling(ex, this.id);
                this.errorOccured = true;
            }
        }
    }
    
    private void doCheckedRepaint() {
        if (super.terminal.getAnimationController().isAnimationRunning()) {
            super.terminal.getAnimationController().registerPaintTarget(this);
        }
        else {
            this.triggerRepaint();
        }
    }
    
    private void checkMissingPaint() {
        if (super.terminal.getAnimationController().isPaintTargetRegistered(this)) {
            this.paint();
            super.terminal.getAnimationController().deregisterPaintTarget(this);
            super.terminal.getHWGManager().setDrawMissing(true);
        }
    }
    
    public void touchScreenReleased(final TouchEvent touchEvent) {
        ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#touchScreenReleased is called - locked is %1", this.locked);
        this.checkMissingPaint();
        if (this.idleTimer != null) {
            this.idleTimer.restart();
        }
        final int code = touchEvent.getCode();
        if (this.locked && (code == 17 || code == 15)) {
            touchEvent.consume();
            ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#touchScreenReleased event keyCode: %1 received while screen is locked - event ignored", code);
        }
        else {
            super.touchScreenReleased(touchEvent);
        }
        if (touchEvent.isConsumed()) {
            this.doCheckedRepaint();
        }
    }
    
    public void touchScreenPressed(final TouchEvent touchEvent) {
        ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#touchScreenPressed is called - locked is %1", this.locked);
        this.checkMissingPaint();
        if (this.idleTimer != null) {
            this.idleTimer.restart();
        }
        final int code = touchEvent.getCode();
        if (this.locked && (code == 17 || code == 15)) {
            touchEvent.consume();
            ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#touchScreenPressed event keyCode: %1 received while screen is locked - event ignored", code);
        }
        else {
            super.touchScreenPressed(touchEvent);
        }
        if (touchEvent.isConsumed()) {
            this.doCheckedRepaint();
        }
    }
    
    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (!this.errorOccured) {
            try {
                screenLogChannel.log(10000000, "ScreenWidget#processModelUpdateEvent is called - locked is %1", this.locked);
                this.checkMissingPaint();
                int n = modelUpdateEvent.getModelId();
                screenLogChannel.log(10000000, "ScreenWidget#processModelUpdateEvent id: %1 modelId: %2 ", (long)modelUpdateEvent.getID(), (long)n);
                boolean bl = false;
                if (modelUpdateEvent.getModelType() == 100) {
                    ModelUpdateEvent[] modelUpdateEventArray = modelUpdateEvent.getNestedEvents();
                    for (int i = 0; i < modelUpdateEventArray.length; ++i) {
                        bl |= this.propagateModelUpdateEvent(modelUpdateEventArray[i]);
                    }
                } else {
                    bl = this.propagateModelUpdateEvent(modelUpdateEvent);
                }
                if (bl) {
                    if (this.terminal.getAnimationController().isAnimationRunning()) {
                        screenLogChannel.log(10000000, "ScreenWidget#processModelUpdateEvent register screen as repaint target");
                        this.terminal.getAnimationController().registerPaintTarget(this);
                    } else {
                        long l = System.currentTimeMillis() - this.lastModelUpdateTime;
                        if (l > 100L || !this.nextEventWillTriggerRepaint()) {
                            this.triggerRepaint();
                            if (AbstractModel.statistics != null) {
                                AbstractModel.statistics.countRedraw(n);
                            }
                            this.lastModelUpdateTime = System.currentTimeMillis();
                        } else {
                            this.paint();
                        }
                    }
                } else {
                    screenLogChannel.log(10000000, "ScreenWidget#processModelUpdateEvent updateEvent with ID: %1 has not been processed", (long)n);
                }
            }
            catch (Exception exception) {
                AbstractWidget.logChannel.log(10000, "ScreenWidget#processModelUpdateEvent error ocurred in screen with ID %1", (long)this.id);
                this.terminal.getHWGManager().doErrorHandling(exception, this.id);
                this.errorOccured = true;
            }
        }
    }
    
    protected boolean propagateModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent == null) {
            screenLogChannel.log(10000, "ScreenWidget#propagateModelUpdateEvent modelUpdateEvent is: %1", (Object)modelUpdateEvent);
            return false;
        }
        boolean bl = false;
        int n = 0;
        int n2 = modelUpdateEvent.getModelId();
        if (this.views != null) {
            AbstractWidget abstractWidget = null;
            for (int i = 0; i < this.views.length; ++i) {
                abstractWidget = (AbstractWidget)this.views[i];
                if (!(n2 != abstractWidget.getModelID() || abstractWidget == this)) {
                    abstractWidget.processModelUpdateEvent(modelUpdateEvent);
                    bl = true;
                }
            }
        }
        if (this.conditionIDs != null) {
            for (int i = 0; i < this.conditionIDs.length; ++i) {
                n = this.conditionIDs[i];
                if (n < n2) {
                    continue;
                }
                if (n2 == n) {
                    this.screenFactory.executeCondition(n2, this.id, this.conditionWidgets[i]);
                    bl = true;
                    break;
                }
                screenLogChannel.log(10000000, "ScreenWidget#propagateModelUpdateEvent There's no conditions which has model with model id %1 as source", (long)n2);
                break;
            }
        }
        if (this.replacementIDs != null) {
            for (int i = 0; i < this.replacementIDs.length; ++i) {
                n = this.replacementIDs[i];
                if (n < n2) {
                    continue;
                }
                if (n2 == n) {
                    ((TextReplacement)((Object)this.replacementWidgets[i])).processTextReplacementUpdateEvent();
                    bl = true;
                    continue;
                }
                screenLogChannel.log(10000000, "ScreenWidget#propagateModelUpdateEvent There's no text replacement which has model with model id %1 as source", (long)n2);
                break;
            }
        }
        return bl;
    }
    
    private boolean nextEventWillTriggerRepaint() {
        final ATIPEvent peekEvent = EventQueue.getInstance().peekEvent();
        boolean b = false;
        if (peekEvent instanceof ModelUpdateEvent) {
            final ModelUpdateEvent modelUpdateEvent = (ModelUpdateEvent)peekEvent;
            if (modelUpdateEvent.getModelType() == 100) {
                final ModelUpdateEvent[] nestedEvents = modelUpdateEvent.getNestedEvents();
                for (int i = 0; i < nestedEvents.length; ++i) {
                    if (this.nextEventWillBeProcessed(nestedEvents[i].getModelId())) {
                        b = true;
                        break;
                    }
                }
            }
            else if (this.nextEventWillBeProcessed(modelUpdateEvent.getModelId())) {
                b = true;
            }
        }
        return b;
    }
    
    private boolean nextEventWillBeProcessed(int n) {
        int n2 = 0;
        boolean bl = false;
        if (this.views != null) {
            AbstractWidget abstractWidget = null;
            for (int i = 0; i < this.views.length; ++i) {
                abstractWidget = (AbstractWidget)this.views[i];
                if (!(n != abstractWidget.getModelID() || abstractWidget == this)) {
                    bl = true;
                    break;
                }
            }
        }
        if (!bl && this.conditionIDs != null) {
            for (int i = 0; i < this.conditionIDs.length; ++i) {
                n2 = this.conditionIDs[i];
                if (n2 < n) {
                    continue;
                }
                if (n == n2) {
                    bl = true;
                }
                break;
            }
        }
        if (!bl && this.replacementIDs != null) {
            for (int i = 0; i < this.replacementIDs.length; ++i) {
                n2 = this.replacementIDs[i];
                if (n2 < n) {
                    continue;
                }
                if (n == n2) {
                    bl = true;
                }
                break;
            }
        }
        return bl;
    }
    
    public void render(final RedrawContext redrawContext) {
        final Graphics2D instance = Graphics2D.getInstance();
        Transform transform = instance.getTransform();
        if (transform == null) {
            transform = new Transform();
            instance.setTransform(transform);
        }
        transform.setIdentity();
        redrawContext.setCompositeID(0);
    }
    
    public void afterPaint(final RedrawContext redrawContext) {
    }
    
    private void executeAllConditions() {
        if (super.conditionIDs != null) {
            for (int i = 0; i < super.conditionIDs.length; ++i) {
                try {
                    super.screenFactory.executeCondition(super.conditionIDs[i], this.id, this.conditionWidgets[i]);
                }
                catch (final NullPointerException ex) {
                    ScreenWidget.screenLogChannel.log(1000, "ScreenWidget#executeAllConditions problems executing condition for model id: %1 screenID: %2", super.conditionIDs[i], this.id);
                }
            }
        }
    }
    
    public void processSDSEvent(final SDSEvent sdsEvent) {
        if (!this.errorOccured) {
            try {
                ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#processSDSEvent is called - locked is %1", this.locked);
                final IMenuManagerAnimate menu = super.terminal.getAnimationController().menu;
                if (menu != null && menu instanceof SDSEventListener) {
                    ((SDSEventListener)menu).processSDSEvent(sdsEvent);
                }
                if (!sdsEvent.isConsumed()) {
                    sdsEvent.consume();
                    ScreenWidget.screenLogChannel.log(10000, "ScreenWidget#processSDSEvent sdsEvent has not been processed by widgets");
                    if (AbstractWidget.sdsService != null) {
                        AbstractWidget.sdsService.sendResult(sdsEvent.getCommandId(), GCFContainer.SDS_ERROR.id);
                    }
                    else {
                        ScreenWidget.screenLogChannel.log(10000, "ScreenWidget#processSDSEvent try to acknowledge sdsEvent but sdsService not present. Cannot sendResult");
                    }
                }
            }
            catch (final Exception ex) {
                AbstractWidget.logChannel.log(10000, "ScreenWidget#processSDSEvent error ocurred in screen with ID %1", this.id);
                super.terminal.getHWGManager().doErrorHandling(ex, this.id);
                this.errorOccured = true;
            }
        }
    }
    
    public void setColorModelId(final int colorModelId) {
        this.colorModelId = colorModelId;
    }
    
    public void triggerRepaint() {
        ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#triggerRepaint is called");
        try {
            if (this.errorOccured) {
                AbstractWidget.logChannel.log(10000, "ScreenWidget#triggerRepaint not repainting, error ocurred in screen with ID %1", this.id);
            }
            else {
                super.terminal.getRootWindow().repaint();
            }
        }
        catch (final Exception ex) {
            ScreenWidget.screenLogChannel.log(10000, "ScreenWidget#triggerRepaint error ocurred in screen with ID %1", this.id);
            if (super.terminal != null) {
                final HWGManager hwgManager = super.terminal.getHWGManager();
                if (hwgManager != null) {
                    hwgManager.doErrorHandling(ex, this.id);
                }
                else {
                    ScreenWidget.screenLogChannel.log(10000, "ScreenWidget#triggerRepaint hwgManager in terminal: %1 is null screenID: %1", super.terminal.getTerminalID(), this.id);
                }
            }
            else {
                ScreenWidget.screenLogChannel.log(10000, "ScreenWidget#triggerRepaint terminal is null in screen with ID: %1", this.id);
            }
            this.errorOccured = true;
        }
    }
    
    public void setLocked(final boolean locked) {
        ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#setLocked locked is called - locked: %1", locked);
        this.locked = locked;
        if (locked) {
            super.terminal.getAnimationController().startWaitAnimation();
        }
        else {
            super.terminal.getAnimationController().stopWaitAnimation();
        }
    }
    
    public void setLockMode(final int lockMode) {
        this.lockMode = lockMode;
    }
    
    public int getTerminalID() {
        return 0;
    }
    
    public DisplayControllerWidget getDisplayController() {
        return this.displayController;
    }
    
    public void setDisplayController(DisplayControllerWidget displayControllerWidget) {
        this.displayController = displayControllerWidget;
        this.add(displayControllerWidget);
    }
    
    public int getScreenType() {
        return this.screenType;
    }
    
    public void setScreenType(final int screenType) {
        this.screenType = screenType;
    }
    
    public void setIdleTimer(final int idleTimerModelID, final int idleTime) {
        this.idleTimerModelID = idleTimerModelID;
        this.idleTime = idleTime;
    }
    
    public int getEventProcessing() {
        return 0;
    }
    
    public void fireTimer(final Timer timer) {
        ScreenWidget.screenLogChannel.log(10000000, "ScreenWidget#fireTimer is called - idleTimerModelID: %1", this.idleTimerModelID);
        if (this.idleTimerModelID != -1) {
            final ButtonModelGUI buttonModelGUI = (ButtonModelGUI)AbstractWidget.hmiService.getModel(this.idleTimerModelID);
            if (buttonModelGUI != null && buttonModelGUI.getModelType() == 1) {
                buttonModelGUI.keyPressed();
                buttonModelGUI.keyTyped();
            }
        }
    }
    
    public void cancelTimer(final Timer timer) {
    }
    
    static {
        screenLogChannel = Framework.getLogChannel("Fw.Widgets.Screen");
    }
}
