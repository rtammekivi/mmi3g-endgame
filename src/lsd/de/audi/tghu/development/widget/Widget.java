/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.widget;

import de.audi.tghu.development.EngineeringException;
import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.manager.ResMan;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.TextElement;

public abstract class Widget {
    protected static final int LAYERID_NONE = -1;
    protected int x = 0;
    protected int y = 0;
    protected boolean visible;
    protected boolean selected;
    protected ScreenElementModel model;
    protected int layerId;
    protected Composite comp;
    protected int screenId;
    protected String sLabel;
    protected TextElement teLabel;
    protected RendererConfigIFC rendererConfig;
    static int counter = 0;

    public Widget(ScreenElementModel screenElementModel, int n, RendererConfigIFC rendererConfigIFC, int n2) {
        this.screenId = n2;
        this.rendererConfig = rendererConfigIFC;
        this.visible = true;
        this.model = screenElementModel;
        if (screenElementModel != null) {
            screenElementModel.setWidget(this);
        }
        this.layerId = n;
    }

    public void setLabel(String string) {
        this.sLabel = string;
    }

    protected TextElement makeText(TextElement textElement, String string) {
        Font font = this.rendererConfig.getFont();
        if (textElement == null) {
            textElement = HWGManager.getInstance(0).getTextElement(font, string, 0);
        } else if (string != null) {
            textElement.setString(string);
        } else {
            textElement.setString("");
        }
        return textElement;
    }

    protected int getTextHeight() {
        Font font = this.rendererConfig.getFont();
        return font.getAscent();
    }

    public abstract boolean processKey(int var1) throws EngineeringException;

    public abstract boolean processEncoder(int var1, int var2);

    public void render(Graphics graphics, Graphics2D graphics2D, Composite composite) {
        this.comp = composite;
    }

    protected void renderLabel(Graphics graphics, Graphics2D graphics2D, Composite composite) {
        if (!this.isVisible()) {
            return;
        }
        String string = this.sLabel;
        if (this.model != null) {
            string = this.model.getLabel();
        }
        if (this.teLabel == null) {
            this.teLabel = ResMan.getInstance().newTextElement(this.screenId, this.rendererConfig.getFont(), string, false);
            this.teLabel.setPosition(this.x, this.y + this.getTextHeight());
        } else {
            this.teLabel.setString(string);
        }
        if (this.isSelected()) {
            this.teLabel.setColor(this.rendererConfig.getCOLOR_WHITE());
        } else {
            this.teLabel.setColor(this.rendererConfig.getCOLOR_LIGHT_GREEN());
        }
        composite.addDrawable(this.teLabel, 0);
    }

    public void setPos(int n, int n2) {
        this.x = n;
        this.y = n2;
    }

    public boolean isSelected() {
        return this.selected;
    }

    public boolean isVisible() {
        return this.visible;
    }

    public int getX() {
        return this.x;
    }

    public int getY() {
        return this.y;
    }

    public void setSelected(boolean bl) {
        this.selected = bl;
    }

    public void setVisible(boolean bl) {
        this.visible = bl;
    }

    public void dataChanged() {
    }

    public void cleanup(HMITerminalImpl hMITerminalImpl) {
        if (this.comp != null) {
            this.comp.clearDrawables();
        }
    }
}

