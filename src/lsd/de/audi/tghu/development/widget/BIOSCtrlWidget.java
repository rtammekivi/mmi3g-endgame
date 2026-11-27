// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.widget;

import de.audi.tghu.hmi.view.HMITerminalImpl;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Drawable;
import de.audi.tghu.development.manager.ResMan;
import fi.hybrid.hwg.Composite;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.hwg.Graphics;
import de.audi.tghu.development.EngineeringException;
import de.audi.tghu.development.model.BIOSCtrlModel;
import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.model.ScreenElementModel;
import fi.hybrid.hwg.TextElement;
import de.audi.tghu.development.widget.Widget;

public class BIOSCtrlWidget extends Widget
{
    protected TextElement teValue;
    private boolean cursorCaptured;
    private int cachedValue;
    
    public BIOSCtrlWidget(final ScreenElementModel screenElementModel, final int n, final RendererConfigIFC rendererConfigIFC, final int n2) {
        super(screenElementModel, n, rendererConfigIFC, n2);
        this.cursorCaptured = false;
        this.cachedValue = 0;
    }
    
    public boolean processKey(final int n) throws EngineeringException {
        if (!super.model.isEditable()) {
            return false;
        }
        final BIOSCtrlModel biosCtrlModel = (BIOSCtrlModel)super.model;
        boolean b = false;
        switch (n) {
            case 17: {
                if (!this.cursorCaptured) {
                    this.cursorCaptured = true;
                    this.cachedValue = biosCtrlModel.getCurrentEntryIndex();
                }
                else {
                    this.cursorCaptured = false;
                    synchronized (biosCtrlModel) {
                        biosCtrlModel.setCurrentEntryIndex(this.cachedValue);
                    }
                }
                biosCtrlModel.setCachedEntry();
                biosCtrlModel.performAction();
                b = true;
                break;
            }
            case 15: {
                if (this.cursorCaptured) {
                    this.cursorCaptured = false;
                    b = true;
                    break;
                }
                break;
            }
        }
        return b;
    }
    
    public boolean processEncoder(int n, int n2) {
        if (!this.model.isEditable()) {
            return false;
        }
        BIOSCtrlModel bIOSCtrlModel = (BIOSCtrlModel)this.model;
        boolean bl = false;
        switch (n) {
            case 17: {
                if (this.cursorCaptured) {
                    int n3 = this.cachedValue + n2;
                    this.cachedValue = bIOSCtrlModel.getBounded(n3);
                    bl = true;
                }
            }
        }
        return bl;
    }
    
    public void render(final Graphics graphics, final Graphics2D graphics2D, final Composite composite) {
        super.render(graphics, graphics2D, composite);
        if (!this.isVisible()) {
            return;
        }
        final BIOSCtrlModel biosCtrlModel = (BIOSCtrlModel)super.model;
        this.renderLabel(graphics, graphics2D, composite);
        int n;
        String s;
        if (this.cursorCaptured) {
            n = this.cachedValue + 1;
            s = biosCtrlModel.getCachedEntry(n - 1).getName();
        }
        else {
            n = biosCtrlModel.getCurrentEntryIndex() + 1;
            s = biosCtrlModel.getEntry().getName();
        }
        if (this.teValue == null) {
            final Font font = super.rendererConfig.getFont();
            this.teValue = ResMan.getInstance().newTextElement(super.screenId, font, "[" + s + "] " + (biosCtrlModel.getCurrentEntryIndex() + 1) + "/" + biosCtrlModel.getListSize(), false);
        }
        else {
            this.teValue.setString("[" + s + "] " + n + "/" + biosCtrlModel.getListSize());
        }
        if (biosCtrlModel.isValueValid()) {
            if (this.cursorCaptured) {
                this.teValue.setColor(super.rendererConfig.getCOLOR_WHITE());
            }
            else {
                this.teValue.setColor(super.rendererConfig.getCOLOR_LIGHT_GREEN());
            }
        }
        else {
            this.teValue.setColor(super.rendererConfig.getCOLOR_LIGHT_GRAY());
        }
        this.teValue.setPosition(super.x + super.rendererConfig.getKEYVALUE_LEFT(), super.y + this.getTextHeight());
        composite.addDrawable(this.teValue, 0);
    }
    
    public void cleanup(final HMITerminalImpl hmiTerminalImpl) {
        super.cleanup(hmiTerminalImpl);
    }
}
