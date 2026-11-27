// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import fi.hybrid.hwg.Bitmap;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.TouchEvent;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Composite;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Font;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import java.util.ArrayList;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.sds.SDSService;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.event.TouchEventListener;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractSoftKeyWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.WidgetConstants;
import de.audi.tghu.hmi.view.WidgetsActivator;

public abstract class AbstractWidget implements WidgetConstants, KeyListener, TouchEventListener, HMIView
{
    public static LogChannel logChannel;
    public static LogChannel logChannelEvent;
    protected static final int STATE_INITIAL = 103;
    public static HMIService hmiService;
    protected static KbdService kbdService;
    protected static SDSService sdsService;
    protected static WidgetsActivator widgetsActivator;
    protected AbstractScreenFactory screenFactory;
    protected AbstractWidget parent;
    protected ArrayList children;
    protected HMIModelGUI model;
    protected int[][] multicolorBitmaps;
    protected int[] bitmapIndices;
    protected int[] conditionIDs;
    protected Font[] fonts;
    protected SolidPaint[] paints;
    protected Composite[] composites;
    protected boolean[] compositeDirty;
    protected float opacity;
    protected boolean hasChainedChildren;
    protected int chainedActions;
    protected int chainedTriggers;
    protected int event;
    protected int height;
    protected int modelID;
    protected int role;
    protected int widgetState;
    protected int width;
    protected int x;
    protected int y;
    protected HMITerminalImpl terminal;
    protected int compositeID;
    protected int depth;
    
    public AbstractWidget() {
        this.screenFactory = null;
        this.children = null;
        this.model = null;
        this.multicolorBitmaps = null;
        this.bitmapIndices = null;
        this.conditionIDs = null;
        this.fonts = null;
        this.paints = null;
        this.composites = null;
        this.compositeDirty = null;
        this.opacity = 1.0f;
        this.hasChainedChildren = false;
        this.chainedActions = 0;
        this.chainedTriggers = 0;
        this.event = 0;
        this.height = 0;
        this.modelID = 0;
        this.role = 0;
        this.widgetState = 103;
        this.width = 0;
        this.x = 0;
        this.y = 0;
        this.compositeID = -1;
        final int compositeCount = this.getCompositeCount();
        if (compositeCount > 0) {
            this.composites = new Composite[compositeCount];
            this.compositeDirty = new boolean[compositeCount];
        }
    }
    
    protected int getCompositeCount() {
        return 0;
    }
    
    public void setActive(final boolean b) {
        this.widgetState = (b ? (this.widgetState | 0x20) : (this.widgetState & 0xFFFFFFDF));
    }
    
    public boolean isActive() {
        return (this.widgetState & 0x20) != 0x0;
    }
    
    public void setBitmaps(final int[] bitmapIndices) {
        this.bitmapIndices = bitmapIndices;
    }
    
    public void setMulticolorBitmaps(final int[][] multicolorBitmaps) {
        this.multicolorBitmaps = multicolorBitmaps;
    }
    
    public void setBounds(final int x, final int y, final int width, final int height) {
        this.x = x;
        this.y = y;
        this.width = width;
        this.height = height;
    }
    
    public void setChained(final boolean b) {
        this.role = (b ? (this.role | 0x10) : (this.role & 0xFFFFFFEF));
    }
    
    public boolean isChained() {
        return (this.role & 0x10) != 0x0;
    }
    
    public void setChainedAction(final int chainedTriggers, final int chainedActions) {
        this.chainedTriggers = chainedTriggers;
        this.chainedActions = chainedActions;
        this.setChained(true);
    }
    
    public void setChainedChildren(final boolean hasChainedChildren) {
        this.hasChainedChildren = hasChainedChildren;
    }
    
    public void setInvalid(final boolean b) {
        this.widgetState = (b ? (this.widgetState | 0x40) : (this.widgetState & 0xFFFFFFBF));
    }
    
    public boolean isInvalid() {
        return (this.widgetState & 0x40) != 0x0;
    }
    
    protected Composite initializeDefaultComposite(final RedrawContext redrawContext, final int n) {
        if (this.composites[0] == null) {
            final HWGManager hwgManager = this.terminal.getHWGManager();
            this.composites[0] = hwgManager.getComposite(this.width, this.height);
            hwgManager.addDrawable(this.composites[0], n, redrawContext.getCompositeID());
        }
        final Composite composite = this.composites[0];
        composite.setPosition(this.x, this.y);
        composite.setOpacity(this.opacity);
        return composite;
    }
    
    protected void resetComposites() {
        if (this.composites != null) {
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    this.composites[i].clearDrawables();
                    this.composites[i] = null;
                }
            }
        }
    }
    
    protected void freeComposites() {
        if (this.composites != null) {
            final HWGManager hwgManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    this.composites[i].clearDrawables();
                    hwgManager.destroyDrawable(this.composites[i]);
                    this.composites[i] = null;
                }
            }
        }
    }
    
    public void setCompositesDirty(final boolean invalid) {
        if (this.compositeDirty != null) {
            for (int i = 0; i < this.compositeDirty.length; ++i) {
                this.compositeDirty[i] = invalid;
            }
        }
        this.setInvalid(invalid);
    }
    
    public void setCompositeDirty(int n) {
        if (this.compositeDirty != null && this.compositeDirty.length > n) {
            this.compositeDirty[n] = true;
            this.setInvalid(true);
        }
    }
    
    public void setEnabled(final boolean b) {
        this.widgetState = (b ? (this.widgetState | 0x4) : (this.widgetState & 0xFFFFFFFB));
        if (this.hasChainedChildren) {
            this.notifyChained(1);
        }
    }
    
    public boolean isEnabled() {
        return (this.widgetState & 0x4) != 0x0;
    }
    
    public void setEvent(final int event) {
        this.event = event;
    }
    
    public void setFonts(final Font[] fonts) {
        this.fonts = fonts;
    }
    
    public void setFonts(final ATIPFont[] array) {
        if (array != null) {
            this.fonts = new Font[array.length];
            for (int i = 0; i < array.length; ++i) {
                if (array[i] != null) {
                    this.fonts[i] = array[i].getFont();
                }
                else {
                    AbstractWidget.logChannel.log(10000, "AbstractWidget#setFonts ATIPFont at index %1 is null", i);
                }
            }
        }
        else {
            AbstractWidget.logChannel.log(10000, "AbstractWidget#setFonts ATIPFonts[] is null");
        }
    }
    
    public static void setHMIService(final HMIService hmiService) {
        AbstractWidget.hmiService = hmiService;
    }
    
    public static void setLogChannel(final LogChannel logChannel) {
        AbstractWidget.logChannel = logChannel;
    }
    
    public static void setEventLogChannel(final LogChannel logChannelEvent) {
        AbstractWidget.logChannelEvent = logChannelEvent;
    }
    
    public void setHeight(final int height) {
        this.height = height;
    }
    
    public int getHeight() {
        return this.height;
    }
    
    public void setHighlighted(final boolean b) {
        this.widgetState = (b ? (this.widgetState | 0x8) : (this.widgetState & 0xFFFFFFF7));
        if (this.hasChainedChildren) {
            this.notifyChained(2);
        }
    }
    
    public boolean isHighlighted() {
        return (this.widgetState & 0x8) != 0x0;
    }
    
    public static void setKbdService(final KbdService kbdService) {
        AbstractWidget.kbdService = kbdService;
    }
    
    public static void setSDSService(final SDSService sdsService) {
        AbstractWidget.sdsService = sdsService;
    }
    
    protected int getCurrentVisState() {
        int n = 2;
        if ((this.widgetState & 0x4) != 0x0 && (this.widgetState & 0x20) != 0x0) {
            if ((this.widgetState & 0x8) != 0x0) {
                n = 3;
            }
            else {
                n = 1;
            }
        }
        return n;
    }
    
    public boolean isInstance(int n) {
        int n2 = this.role & n;
        return n2 == n;
    }
    
    public void setModel(final HMIModelGUI model) {
        this.model = model;
    }
    
    public void setModelID(final int modelID) {
        this.modelID = modelID;
    }
    
    public int getModelID() {
        return this.modelID;
    }
    
    public void setOnScreen(final boolean b) {
        this.widgetState = (b ? (this.widgetState | 0x2) : (this.widgetState & 0xFFFFFFFD));
    }
    
    public boolean isOnScreen() {
        return (this.widgetState & 0x2) != 0x0;
    }
    
    public void setPaints(final SolidPaint[] paints) {
        this.paints = paints;
    }
    
    public void setParent(final AbstractWidget parent) {
        this.parent = parent;
    }
    
    public void setStatus(final int n) {
    }
    
    public void setTransparent(final boolean b) {
        this.widgetState = (b ? (this.widgetState | 0x10) : (this.widgetState & 0xFFFFFFEF));
    }
    
    public boolean isTransparent() {
        return (this.widgetState & 0x10) != 0x0;
    }
    
    public void setVisible(final boolean b) {
        this.widgetState = (b ? (this.widgetState | 0x1) : (this.widgetState & 0xFFFFFFFE));
        if (this.hasChainedChildren) {
            this.notifyChained(4);
        }
    }
    
    public boolean isVisible() {
        return (this.widgetState & 0x1) != 0x0;
    }
    
    public void setWidth(final int width) {
        this.width = width;
    }
    
    public int getWidth() {
        return this.width;
    }
    
    public void setX(final int x) {
        this.x = x;
    }
    
    public int getX() {
        return this.x;
    }
    
    public void setY(final int y) {
        this.y = y;
    }
    
    public int getY() {
        return this.y;
    }
    
    public void add(final AbstractWidget abstractWidget) {
        if (this.children == null) {
            this.children = new ArrayList(10);
        }
        this.children.add(abstractWidget);
        abstractWidget.setParent(this);
    }
    
    public void setOpacity(final float n) {
        this.opacity = n;
        if (this.composites != null) {
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    this.composites[i].setOpacity(n);
                }
            }
        }
    }
    
    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
    }
    
    protected void initConnect(final HMITerminalImpl terminal, final AbstractScreenFactory screenFactory) {
        this.opacity = 1.0f;
        this.terminal = terminal;
        this.screenFactory = screenFactory;
    }
    
    public void disconnecting() {
        this.propagateDisconnecting();
        this.resetComposites();
    }
    
    public boolean hasBitmap(final int n) {
        return this.bitmapIndices != null && n < this.bitmapIndices.length && this.bitmapIndices[n] != -1;
    }
    
    public boolean hasState(int n) {
        int n2 = this.widgetState & n;
        return n2 == n;
    }
    
    public boolean isInsideBounds(int n, int n2) {
        if (n < this.x || n > this.x + this.width) {
            return false;
        }
        if (n2 < this.y || n2 > this.y + this.height) {
            return false;
        }
        return true;
    }
    
    public void touchScreenPositionMoved(final TouchEvent touchEvent) {
        AbstractWidget.logChannel.log(10000000, "AbstractWidget#touchScreenPositionMoved");
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                if (touchEvent.isConsumed()) {
                    break;
                }
                ((AbstractWidget)this.children.get(i)).touchScreenPositionMoved(touchEvent);
            }
        }
    }
    
    public void touchScreenPressed(final TouchEvent touchEvent) {
        AbstractWidget.logChannel.log(10000000, "AbstractWidget#touchScreenPressed");
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                if (touchEvent.isConsumed()) {
                    break;
                }
                ((AbstractWidget)this.children.get(i)).touchScreenPressed(touchEvent);
            }
        }
    }
    
    public void touchScreenReleased(final TouchEvent touchEvent) {
        AbstractWidget.logChannel.log(10000000, "AbstractWidget#touchScreenReleased");
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                if (touchEvent.isConsumed()) {
                    break;
                }
                ((AbstractWidget)this.children.get(i)).touchScreenReleased(touchEvent);
            }
        }
    }
    
    public void keyPressed(final KeyEvent keyEvent) {
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                if (keyEvent.isConsumed()) {
                    break;
                }
                ((AbstractWidget)this.children.get(i)).keyPressed(keyEvent);
            }
        }
    }
    
    public void keyReleased(final KeyEvent keyEvent) {
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                if (keyEvent.isConsumed()) {
                    break;
                }
                ((AbstractWidget)this.children.get(i)).keyReleased(keyEvent);
            }
        }
    }
    
    public void keyTyped(final KeyEvent keyEvent) {
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                if (keyEvent.isConsumed()) {
                    break;
                }
                ((AbstractWidget)this.children.get(i)).keyTyped(keyEvent);
            }
        }
    }
    
    public void keyTurned(final WheelButtonEvent wheelButtonEvent) {
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                if (wheelButtonEvent.isConsumed()) {
                    break;
                }
                ((AbstractWidget)this.children.get(i)).keyTurned(wheelButtonEvent);
            }
        }
        this.keyTyped(wheelButtonEvent);
    }
    
    public void keyMoved(final JoystickEvent joystickEvent) {
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                if (joystickEvent.isConsumed()) {
                    break;
                }
                ((AbstractWidget)this.children.get(i)).keyMoved(joystickEvent);
            }
        }
    }
    
    public abstract void render(final RedrawContext p0);
    
    public final void managePaint(final RedrawContext redrawContext) {
        SolidPaint[] setPaints = null;
        Font[] setFonts = null;
        if (this.paints != null) {
            setPaints = redrawContext.setPaints(this.paints);
        }
        if (this.fonts != null) {
            setFonts = redrawContext.setFonts(this.fonts);
        }
        redrawContext.setFont(0);
        if (this.isInvalid()) {
            this.render(redrawContext);
        }
        int setCompositeID = -1;
        if (this.compositeID != -1) {
            setCompositeID = redrawContext.setCompositeID(this.compositeID);
        }
        if (this.children != null) {
            AbstractWidget abstractWidget = null;
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                abstractWidget = (AbstractWidget)this.children.get(i);
                if (abstractWidget.hasState(3)) {
                    abstractWidget.managePaint(redrawContext);
                }
            }
        }
        if (setFonts != this.fonts) {
            redrawContext.setFonts(setFonts);
        }
        if (setPaints != this.paints) {
            redrawContext.setPaints(setPaints);
        }
        if (setCompositeID != this.compositeID) {
            redrawContext.setCompositeID(setCompositeID);
        }
        this.afterPaint(redrawContext);
    }
    
    public void processModelUpdateEvent(final ModelUpdateEvent modelUpdateEvent) {
    }
    
    public void remove(final AbstractWidget abstractWidget) {
        if (this.children == null) {
            return;
        }
        this.children.remove(abstractWidget);
        abstractWidget.setParent(null);
    }
    
    public void triggerRepaint() {
        if (this.parent != null) {
            this.parent.triggerRepaint();
        }
    }
    
    protected Bitmap getBitmap(int n) {
        Bitmap bitmap = null;
        if (this.bitmapIndices != null && this.bitmapIndices.length != 0) {
            if (0 <= n && n < this.bitmapIndices.length) {
                int n2 = this.bitmapIndices[n];
                if (hmiService != null && n2 >= 0) {
                    bitmap = this.terminal.getHWGManager().getBitmap(n2, 1);
                } else {
                    logChannel.log(100000, "AbstractWidget#getBitmap hmiService is: %1 bitmapId is: %2", (Object)hmiService, (long)n2);
                    bitmap = (Bitmap)this.terminal.getImageLoader().getEmptyImage();
                }
            } else {
                logChannel.log(100000, "AbstractWidget#getBitmap bitmap index: %1 out of bounds: %2", (long)n, (long)this.bitmapIndices.length);
                bitmap = (Bitmap)this.terminal.getImageLoader().getHybridErrorImage();
            }
        } else {
            logChannel.log(10000, "AbstractWidget#getBitmap no images configured terminal: %1", (Object)this.terminal);
            bitmap = (Bitmap)this.terminal.getImageLoader().getEmptyImage();
        }
        return bitmap;
    }
    
    protected Bitmap getBitmap(int n, int n2) {
        Bitmap bitmap = null;
        if (this.bitmapIndices != null && this.bitmapIndices.length != 0) {
            if (0 <= n && n < this.bitmapIndices.length) {
                int n3 = this.bitmapIndices[n];
                if (hmiService != null && n3 >= 0) {
                    logChannel.log(10000000, "AbstractWidget#getBitmap with id: %1", (long)n3);
                    bitmap = this.terminal.getHWGManager().getBitmap(n3, n2);
                } else {
                    logChannel.log(100000, "AbstractWidget#getBitmap hmiService is: %1 bitmapId is: %2", (Object)hmiService, (long)n3);
                    bitmap = (Bitmap)this.terminal.getImageLoader().getEmptyImage();
                }
            } else {
                logChannel.log(100000, "AbstractWidget#getBitmap bitmap index: %1 out of bounds: %2", (long)n, (long)this.bitmapIndices.length);
                bitmap = (Bitmap)this.terminal.getImageLoader().getHybridErrorImage();
            }
        } else {
            logChannel.log(10000, "AbstractWidget#getBitmap no images configured terminal: %1", (Object)this.terminal);
            bitmap = (Bitmap)this.terminal.getImageLoader().getEmptyImage();
        }
        return bitmap;
    }
    
    protected Font getFont(final int n) {
        if (this.fonts != null) {
            if (0 <= n && n < this.fonts.length && this.fonts[n] != null) {
                return this.fonts[n];
            }
            AbstractWidget.logChannel.log(10000, "AbstractWidget#getFont fontArray is: %1 font index: %2 - fallback - trying to use fonts[0] instead", this.fonts, n);
            if (this.fonts.length > 0 && this.fonts[0] != null) {
                return this.fonts[0];
            }
            AbstractWidget.logChannel.log(10000, "AbstractWidget#getFont fonts[0] not available - fonts[0] is: %1 returning null", this.fonts[0]);
            return null;
        }
        else {
            if (this.parent != null) {
                return this.parent.getFont(n);
            }
            AbstractWidget.logChannel.log(10000, "AbstractWidget#getFont no Font configured for index: %1", n);
            return null;
        }
    }
    
    protected int getParentContainerCompositeID() {
        if (this.parent != null) {
            if (this.parent.compositeID != -1) {
                return this.parent.compositeID;
            }
            return this.parent.getParentContainerCompositeID();
        }
        return 0;
    }
    
    protected void fireSMEvent(final int n, final int n2) {
        if (AbstractWidget.hmiService != null) {
            AbstractWidget.hmiService.fireSMEvent(n, n2);
        }
    }
    
    protected void notifyChained(final int n) {
        if (this.children != null) {
            AbstractWidget abstractWidget = null;
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                abstractWidget = (AbstractWidget)this.children.get(i);
                if (abstractWidget.isChained()) {
                    abstractWidget.triggerChained(n);
                }
            }
        }
    }
    
    protected void propagateConnected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        if (this.isChained() && this.parent != null) {
            this.parent.setChainedChildren(true);
            this.triggerChained(1);
            this.triggerChained(2);
            this.triggerChained(4);
            this.triggerChained(8);
        }
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)this.children.get(i)).connected(hmiTerminalImpl, abstractScreenFactory, b);
            }
        }
    }
    
    protected void propagateDisconnecting() {
        if (this.children != null) {
            for (int size = this.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)this.children.get(i)).disconnecting();
            }
        }
    }
    
    protected void afterPaint(final RedrawContext redrawContext) {
        this.setCompositesDirty(false);
    }
    
    private void executeChainedAction(int n, boolean bl) {
        int n3 = 0;
        int n2;
        for (n2 = 0; n2 < 4; ++n2) {
            if ((n >>= 1) == 0) {
                break;
            }
            n3 += 3;
        }
        n2 = this.chainedActions >> n3;
        if (((n2 &= 7) & 1) != 0) {
            this.setEnabled(bl);
        }
        if ((n2 & 2) != 0) {
            this.setHighlighted(bl);
        }
        if ((n2 & 4) != 0) {
            this.setVisible(bl);
        }
    }
    
    private void triggerChained(final int n) {
        final int n2 = n & this.chainedTriggers;
        if (n2 != 0) {
            switch (n2) {
                case 1: {
                    this.executeChainedAction(n2, this.parent.isEnabled());
                    break;
                }
                case 2: {
                    this.executeChainedAction(n2, this.parent.isHighlighted());
                    break;
                }
                case 4: {
                    this.executeChainedAction(n2, this.parent.isVisible());
                    break;
                }
                case 8: {
                    if (this.parent.isInstance(64)) {
                        this.executeChainedAction(n2, ((AbstractSoftKeyWidget)this.parent).isPressed());
                        break;
                    }
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractWidget#triggerChainedAction There's no chained action specified for trigger %1", n2);
                    break;
                }
            }
        }
    }
    
    protected void logTimestamp(final String s) {
        AbstractWidget.widgetsActivator.logTimestamp(s);
    }
    
    protected static int getHexOpacityFromFloat(final float n) {
        return (int)(n * 255.0f);
    }
    
    public int getRole() {
        return this.role;
    }
    
    public int getDepth() {
        return this.depth;
    }
    
    public void setDepth(final int depth) {
        this.depth = depth;
    }
    
    static {
        AbstractWidget.logChannel = null;
        AbstractWidget.logChannelEvent = null;
        AbstractWidget.hmiService = null;
        AbstractWidget.kbdService = null;
        AbstractWidget.sdsService = null;
    }
}
