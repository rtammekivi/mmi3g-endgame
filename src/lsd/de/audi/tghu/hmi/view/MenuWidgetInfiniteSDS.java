/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.SDSEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.SlidingListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.MenuWidgetInfinite;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SDSEventListener;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import java.util.ArrayList;
import de.audi.atip.hmi.event.ATIPEventListener;
import fi.hybrid.hwg.Drawable;

public class MenuWidgetInfiniteSDS
extends MenuWidgetInfinite
implements SDSEventListener {
    private static int sdsSymbolWidth = 30;
    private static int sdsSymbolYOffset = 5;
    private static final ArrayList sdsComposites = new ArrayList(10);
    private static final ArrayList sdsCompositesPool = new ArrayList(10);
    private int firstRenderedNumber = 0;
    private int lastRenderedNumber = 0;
    private boolean showSDSSymbol = false;
    private boolean bufferShowSDSSymbol = false;
    private int[] enumerationNumbers = null;

    public MenuWidgetInfiniteSDS() {
        this.role |= 2;
    }

    public MenuWidgetInfiniteSDS(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 6;
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        if (this.enumerationNumbers == null) {
            this.enumerationNumbers = new int[super.rowsPerPage];
        }
        if (super.multicolorBitmaps != null) {
            final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
        MenuWidgetInfiniteSDS.sdsSymbolWidth = hmiTerminalImpl.getLayout().getDistance(22);
        MenuWidgetInfiniteSDS.sdsSymbolYOffset = hmiTerminalImpl.getLayout().getDistance(23);
        super.connected(hmiTerminalImpl, abstractScreenFactory, b);
        this.propagateSDSState(this.showSDSSymbol);
    }

    public void disconnecting() {
        super.disconnecting();
        for (int i = 0; i < this.composites.length; ++i) {
            if (this.composites[i] != null) {
                this.releaseSDSComposite(this.composites[i]);
                this.composites[i].clearDrawables();
                this.composites[i] = null;
            }
        }
    }

    protected void initializePaintAreaWidth() {
        super.initializePaintAreaWidth();
    }

    protected void setPaintArea() {
        super.setPaintArea();
        if (this.showSDSSymbol) {
            for (int i = 0; i < this.rowsPerPage; ++i) {
                if (this.composites[i] == null) {
                    this.composites[i] = this.getSDSComposite();
                }
                this.composites[i].setPosition(this.paintAreaWidth - sdsSymbolWidth, i * this.rowOverall + sdsSymbolYOffset);
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.showSDSSymbol && this.model != null) {
            int n = ((SlidingListModelGUI)((Object)this.model)).getRowsAvailable(0);
            int n2 = 0;
            for (int i = 0; i < this.rowsPerPage; ++i) {
                if (this.compositeDirty[i]) {
                    if (this.composites[i] != null) {
                        int n3 = this.arrayStart + i;
                        MenuItem menuItem = this.getMenuItem(n3);
                        this.composites[i].clearDrawables();
                        if (menuItem != null) {
                            if (n3 < this.firstListLine) {
                                int n4 = this.getMenuItemLine(n3);
                                if (menuItem.isEnumerable(n4)) {
                                    this.enumerationNumbers[i] = n2 + 1;
                                    this.renderLine(this.composites[i], i, n2++, i * this.rowOverall);
                                } else {
                                    this.enumerationNumbers[i] = -1;
                                    this.composites[i].setPosition(this.paintAreaWidth - sdsSymbolWidth, i * this.rowOverall + sdsSymbolYOffset);
                                    this.terminal.getHWGManager().addDrawableMenuLine(this.composites[i]);
                                }
                            } else if (i - (this.firstListLine - this.arrayStart) < n) {
                                this.enumerationNumbers[i] = n2 + 1;
                                this.renderLine(this.composites[i], i, n2++, i * this.rowOverall);
                            } else {
                                this.enumerationNumbers[i] = -1;
                                this.composites[i].setPosition(this.paintAreaWidth - sdsSymbolWidth, i * this.rowOverall + sdsSymbolYOffset);
                                this.terminal.getHWGManager().addDrawableMenuLine(this.composites[i]);
                            }
                        }
                    } else {
                        AbstractWidget.logChannel.log(100000, "MenuWidgetInfiniteSDS#render composite[%1] shall be rendered but is null ", (long)i);
                    }
                }
            }
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        AbstractWidget.logChannel.log(100000000, "MenuWidgetInfiniteSDS#keyPressed on absolute line: %1 which is pageLine: %2", (long)(this.arrayStart + this.currPos), (long)this.currPos);
        if (this.lockMenu) {
            return;
        }
        int n = keyEvent.getKeyCode();
        if (this.animation != null && this.animation.isAnimating() && (n == 17 || n == 15)) {
            keyEvent.consume();
        } else if (!(keyEvent.isConsumed() || n != 17 && n != 15)) {
            MenuItem menuItem;
            if (this.cursorBar.isCursorVisible() && (menuItem = this.getMenuItem(this.arrayStart + this.currPos)) != null) {
                ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)SysApp.getInstance().getModel(42));
                if (this.showSDSSymbol && choiceModelApp != null) {
                    choiceModelApp.setValue(this.enumerationNumbers[this.currPos]);
                }
                menuItem.keyPressed(keyEvent, this.getMenuItemLine(this.arrayStart + this.currPos));
            }
            this.handleKeyPressedJumpToStart(keyEvent);
        }
    }

    protected void preparePageFlipAnimation(int n) {
        super.preparePageFlipAnimation(n);
        if (this.showSDSSymbol) {
            this.firstRenderedNumber = 0;
            int n2 = 0;
            if (n + this.rowsPerPage > this.noOfDisplayLines) {
                n2 = this.noOfDisplayLines - n;
            } else {
                n2 = this.rowsPerPage;
            }
            this.lastRenderedNumber = n2 - 1;
            for (int i = 0; i < n2; ++i) {
                sdsComposites.add(this.composites[i]);
                this.composites[i] = null;
            }
        }
    }

    public void animationStopped(int n) {
        switch (n) {
            case 1: {
                break;
            }
            case 11: {
                if (this.showSDSSymbol) {
                    int n2 = sdsComposites.size();
                    for (int i = 0; i < n2; ++i) {
                        Composite composite = (Composite)sdsComposites.get(i);
                        if (composite != null) {
                            this.releaseLine(composite);
                        }
                    }
                    sdsComposites.clear();
                }
                this.setCompositesDirty(true);
                this.showSDSSymbol = this.bufferShowSDSSymbol;
                this.propagateSDSState(this.showSDSSymbol);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "MenuWidgetInfiniteSDS#animationStopped unknown animation type: %1", (long)n);
            }
        }
        super.animationStopped(n);
    }

    private void propagateSDSState(final boolean sdsMode) {
        for (int size = super.menuItems.size(), i = 0; i < size; ++i) {
            ((MenuItem)super.menuItems.get(i)).setSDSMode(sdsMode);
        }
    }

    public float renderNextLine(float f, boolean bl) {
        float f2 = super.renderNextLine(f, bl);
        if (this.showSDSSymbol) {
            if (!bl) {
                this.firstRenderedNumber = (this.firstRenderedNumber + 1) % this.rowsPerPage;
            }
            this.lastRenderedNumber = (this.lastRenderedNumber + 1) % this.rowsPerPage;
            if (f2 > 0.0f) {
                Composite composite = this.getSDSComposite();
                if (this.renderLine(composite, this.lastRenderedNumber, this.lastRenderedNumber, (int)f)) {
                    sdsComposites.add(composite);
                }
            }
        }
        return f2;
    }

    public float renderPreviousLine(final float n, final boolean b) {
        final float renderPreviousLine = super.renderPreviousLine(n, b);
        if (this.showSDSSymbol) {
            if (!b) {
                this.lastRenderedNumber = ((this.lastRenderedNumber == 0) ? (super.rowsPerPage - 1) : (this.lastRenderedNumber - 1));
            }
            if (renderPreviousLine > 0.0f) {
                this.firstRenderedNumber = ((this.firstRenderedNumber == 0) ? (super.rowsPerPage - 1) : (this.firstRenderedNumber - 1));
                final Composite sdsComposite = this.getSDSComposite();
                MenuWidgetInfiniteSDS.sdsComposites.add(0, sdsComposite);
                this.renderLine(sdsComposite, this.firstRenderedNumber, this.firstRenderedNumber, (int)n - super.rowOverall);
            }
        }
        return renderPreviousLine;
    }

    private boolean renderLine(Composite composite, int n, int n2, int n3) {
        MenuItem menuItem = this.getMenuItem(this.arrayStart + n);
        if (menuItem != null) {
            int n4 = this.getMenuItemLine(this.arrayStart + n);
            if (menuItem.isEnumerable(n4)) {
                Bitmap bitmap = this.getBitmap(n2);
                composite.setPosition(this.paintAreaWidth - sdsSymbolWidth, n3 + sdsSymbolYOffset);
                composite.addDrawable(bitmap, 10);
                composite.setOpacity(this.opacity);
                this.terminal.getHWGManager().addDrawableMenuLine(composite);
            }
            return true;
        }
        return false;
    }

    public void releaseNextLine() {
        if (this.showSDSSymbol) {
            int n = sdsComposites.size() - 1;
            Composite composite = (Composite)sdsComposites.remove(n);
            this.releaseLine(composite);
            this.lastRenderedNumber = this.lastRenderedNumber == 0 ? this.rowsPerPage - 1 : this.lastRenderedNumber - 1;
        }
        super.releaseNextLine();
    }

    public void releasePreviousLine() {
        if (this.showSDSSymbol) {
            Composite composite = (Composite)sdsComposites.remove(0);
            this.releaseLine(composite);
            this.firstRenderedNumber = (this.firstRenderedNumber + 1) % this.rowsPerPage;
        }
        super.releasePreviousLine();
    }

    private void releaseLine(Composite composite) {
        composite.clearDrawables();
        this.terminal.getHWGManager().releaseDrawableMenuLine(composite);
        this.releaseSDSComposite(composite);
    }

    private Composite getSDSComposite() {
        Composite composite = null;
        final int size = MenuWidgetInfiniteSDS.sdsCompositesPool.size();
        if (size > 0) {
            composite = (Composite)MenuWidgetInfiniteSDS.sdsCompositesPool.remove(size - 1);
        }
        else {
            composite = super.terminal.getHWGManager().getComposite(MenuWidgetInfiniteSDS.sdsSymbolWidth, super.rowHeight);
        }
        return composite;
    }

    private void releaseSDSComposite(Composite composite) {
        sdsCompositesPool.add(composite);
    }

    public void setSDSSymbolsVisible(boolean bl) {
        if (!this.connected) {
            this.showSDSSymbol = this.bufferShowSDSSymbol = bl;
            return;
        }
        if (this.animation == null || !this.animation.isAnimating()) {
            this.showSDSSymbol = this.bufferShowSDSSymbol = bl;
            this.propagateSDSState(this.showSDSSymbol);
            if (this.showSDSSymbol) {
                this.setPaintArea();
                this.setCompositesDirty(true);
                this.hideToolTip(this.arrayStart + this.currPos);
            } else {
                HWGManager hWGManager = this.terminal.getHWGManager();
                for (int i = 0; i < this.composites.length; ++i) {
                    if (this.composites[i] != null) {
                        hWGManager.releaseDrawableMenuLine(this.composites[i]);
                    }
                }
                this.restartToolTipTimer();
            }
        } else {
            this.bufferShowSDSSymbol = bl;
        }
    }

    protected void restartToolTipTimer() {
        if (this.showSDSSymbol) {
            AbstractWidget.logChannel.log(10000000, "MenuWidgetInfiniteSDS#restartToolTipTimer nothing is done if sds symbols are shown");
        } else {
            super.restartToolTipTimer();
        }
    }

    public void setOpacity(float f) {
        super.setOpacity(f);
        int n2 = sdsComposites.size();
        int n;
        for (n = 0; n < n2; ++n) {
            Composite composite = (Composite)sdsComposites.get(n);
            if (composite != null) {
                composite.setOpacity(f);
            }
        }
        for (n = 0; n < this.composites.length; ++n) {
            if (this.composites[n] != null) {
                this.composites[n].setOpacity(f);
            }
        }
    }

    public void processSDSEvent(SDSEvent sDSEvent) {
        int n = sDSEvent.getSDSCommand();
        GCFConst gCFConst = null;
        GCFConst gCFConst2 = GCFContainer.SYSTEM_LIST_PAGE_SET_RESULT;
        switch (n) {
            case 4: {
                gCFConst = this.sdsPageDown();
                break;
            }
            case 3: {
                gCFConst = this.sdsPageUp();
                break;
            }
            case 1: {
                gCFConst = this.sdsFirstPage();
                break;
            }
            case 2: {
                gCFConst = this.sdsLastPage();
                break;
            }
            case 5: {
                gCFConst = this.sdsSelectRow(sDSEvent.getValue());
                gCFConst2 = GCFContainer.SYSTEM_LIST_LINE_SET_RESULT;
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "MenuWidgetInfiniteSDS#processSDSEvent unknown SDSEvent command type: %1", (long)n);
                gCFConst = GCFContainer.SYSTEM_LIST_RESULT_ERROR;
            }
        }
        sDSEvent.consume();
        if (AbstractWidget.sdsService != null) {
            int n2 = sDSEvent.getCommandId();
            int n3 = gCFConst.id;
            if (n2 != SDSCallContainer.SYSTEM_LISTLINEDATAGET.id || n3 != GCFContainer.SYSTEM_LIST_RESULT_OK.id) {
                StringBuffer stringBuffer = new StringBuffer();
                gCFConst2.appendObject(stringBuffer, gCFConst);
                if (n == 5) {
                    GCFContainer.SYSTEM_LIST_LINE_STRING.appendString(stringBuffer, "");
                }
                AbstractWidget.sdsService.sendResult(n2, stringBuffer.toString());
            }
        } else {
            AbstractWidget.logChannel.log(10000, "MenuWidgetInfiniteSDS#processSDSEvent sdsService is not present cannot call sendResult");
        }
    }

    private GCFConst sdsPageDown() {
        SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)((Object)this.model);
        if (slidingListModelGUI.getRowsAvailable(1) > 0 || this.rowsPerPage - (this.firstListLine - this.arrayStart) < slidingListModelGUI.getRowsAvailable(0)) {
            this.tempAnimationTarget -= this.rowsPerPage * this.rowOverall;
            this.tempCurrPos = 0;
            this.scrollAnimation(this.arrayStart);
            if (this.notifyFocusedLine) {
                this.notifyFocusedLine();
            }
            return GCFContainer.SYSTEM_LIST_RESULT_OK;
        }
        return GCFContainer.SYSTEM_LIST_RESULT_INVALID;
    }

    private GCFConst sdsPageUp() {
        SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)((Object)this.model);
        int n = slidingListModelGUI.getRowsAvailable(-1);
        if (n > 0 || this.arrayStart > 0) {
            int n2 = this.rowsPerPage;
            if (n < this.rowsPerPage && (n2 = n + this.arrayStart) > this.rowsPerPage) {
                n2 = this.rowsPerPage;
            }
            this.tempAnimationTarget += this.rowsPerPage * this.rowOverall;
            this.tempCurrPos = 0;
            this.scrollAnimation(this.arrayStart);
            if (this.notifyFocusedLine) {
                this.notifyFocusedLine();
            }
            return GCFContainer.SYSTEM_LIST_RESULT_OK;
        }
        return GCFContainer.SYSTEM_LIST_RESULT_INVALID;
    }

    private GCFConst sdsFirstPage() {
        return GCFContainer.SYSTEM_LIST_RESULT_DISABLED;
    }

    private GCFConst sdsLastPage() {
        return GCFContainer.SYSTEM_LIST_RESULT_DISABLED;
    }

    private GCFConst sdsSelectRow(int n) {
        if (this.noOfDisplayLines > 0) {
            int n2 = this.noOfDisplayLines - this.arrayStart;
            if (n2 > this.rowsPerPage) {
                n2 = this.rowsPerPage;
            }
            int n3 = -1;
            for (int i = 0; i < n2; ++i) {
                if (this.enumerationNumbers[i] == n) {
                    n3 = i;
                    break;
                }
            }
            if (n3 != -1) {
                MenuItem menuItem = this.getMenuItem(this.arrayStart + n3);
                int n4 = this.getMenuItemLine(this.arrayStart + n3);
                KeyEvent keyEvent = new KeyEvent(null, 0, 17);
                if (menuItem != null) {
                    ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)SysApp.getInstance().getModel(42));
                    if (this.showSDSSymbol && choiceModelApp != null) {
                        choiceModelApp.setValue(this.enumerationNumbers[n3]);
                    }
                    menuItem.keyPressed(keyEvent, n4);
                    menuItem.keyReleased(keyEvent, n4);
                }
                return GCFContainer.SYSTEM_LIST_RESULT_OK;
            }
            AbstractWidget.logChannel.log(10000, "MenuWidgetInfiniteSDS#sdsSelectRow invalid row number, row == %1", (long)n);
            return GCFContainer.SYSTEM_LIST_RESULT_INVALID;
        }
        AbstractWidget.logChannel.log(10000, "MenuWidgetInfiniteSDS#sdsSelectRow invalid row number, row == %1 numberOfDisplayLines: %2", (long)n, (long)this.noOfDisplayLines);
        return GCFContainer.SYSTEM_LIST_RESULT_INVALID;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        AbstractWidget.logChannelEvent.log(10000000, "MenuWidgetInfiniteSDS#processModelUpdateEvent updateType: %1", (long)modelUpdateEvent.getUpdateType());
        if (modelUpdateEvent.getModelType() == 10 || modelUpdateEvent.getModelType() == 12) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 12: 
                case 15: {
                    if (!(this.animation != null && this.animation.isAnimating())) {
                        this.setCompositesDirty(true);
                    }
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000000, "MenuWidgetInfiniteSDS#processModelUpdateEvent updateType: %1 is not processed by this method", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
        super.processModelUpdateEvent(modelUpdateEvent);
    }
}

