/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.widget;

import de.audi.tghu.development.EngineeringException;
import de.audi.tghu.development.config.RendererConfigBasic;
import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.manager.ResMan;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.model.TableColumnModel;
import de.audi.tghu.development.model.TableModel;
import de.audi.tghu.development.widget.Widget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.TextElement;

public class TableRowWidget
extends Widget {
    protected int rowid;
    protected Composite[] cmpColumnValues;
    protected TextElement[] teColumnValues;

    public TableRowWidget(ScreenElementModel screenElementModel, int n, int n2, RendererConfigIFC rendererConfigIFC, int n3) {
        super(screenElementModel, n2, rendererConfigIFC, n3);
        this.rowid = n;
        screenElementModel.addWidget(this);
    }

    public boolean processKey(int n) throws EngineeringException {
        return false;
    }

    public boolean processEncoder(int n, int n2) {
        return false;
    }

    public void render(Graphics graphics, Graphics2D graphics2D, Composite composite) {
        super.render(graphics, graphics2D, composite);
        if (!isVisible()) {
            return;
        }
        TableModel tableModel = (TableModel) this.model;
        TableColumnModel[] columns = tableModel.getColumns();
        int table_left = this.x + this.rendererConfig.getTABLE_LEFT();
        int textHeight = getTextHeight();
        int color;
        int n;
        if (tableModel.getOrientation() == 0) {
        color = this.rendererConfig.getCOLOR_LIGHT_GREEN();
        if (isSelected()) {
            color = this.rendererConfig.getCOLOR_WHITE();
        }
        if (!tableModel.isValueValid()) {
            color = this.rendererConfig.getCOLOR_LIGHT_GRAY();
        }
        if (this.cmpColumnValues == null) {
            this.cmpColumnValues = new Composite[columns.length];
        }
        if (this.teColumnValues == null) {
            this.teColumnValues = new TextElement[columns.length];
        }
        for (n = 0; n < columns.length; n++) {
            String cell2 = tableModel.getCell(this.rowid, n);
            String str2 = cell2 != null ? cell2 : "";
            int width = columns[n].getWidth();
            if (this.rendererConfig instanceof RendererConfigBasic) {
                width /= 2;
            }
            if (this.cmpColumnValues[n] == null) {
                this.cmpColumnValues[n] = ResMan.getInstance().newComposite(this.screenId, width, this.rendererConfig.getLINE_HEIGHT());
                this.cmpColumnValues[n].setPosition(table_left, this.y);
            }
            Font font2 = this.rendererConfig.getFont();
            if (this.teColumnValues[n] == null) {
                this.teColumnValues[n] = ResMan.getInstance().newTextElement(this.screenId, font2, str2, false);
                this.teColumnValues[n].setPosition(0, textHeight);
            } else {
                this.teColumnValues[n].setString(str2);
            }
            this.teColumnValues[n].setColor(color);
            this.cmpColumnValues[n].addDrawable(this.teColumnValues[n], 0);
            composite.addDrawable(this.cmpColumnValues[n], 0);
            table_left += width + this.rendererConfig.getTABLE_COL_SPACE();
        }
        } else {
            color = this.rendererConfig.getCOLOR_LIGHT_GREEN();
            if (isSelected()) {
                color = this.rendererConfig.getCOLOR_WHITE();
            }
            n = this.rendererConfig.getCOLOR_LIGHT_GREEN();
            if (!tableModel.isValueValid()) {
                n = this.rendererConfig.getCOLOR_LIGHT_GRAY();
            }
            String cell = tableModel.getCell(0, this.rowid);
            if (this.teColumnValues == null) {
                this.teColumnValues = new TextElement[2];
            }
            Font font = this.rendererConfig.getFont();
            if (this.teColumnValues[0] == null) {
                this.teColumnValues[0] = ResMan.getInstance().newTextElement(this.screenId, font, columns[this.rowid].getLabel(), false);
                this.teColumnValues[0].setPosition(table_left, this.y + textHeight);
            } else {
                this.teColumnValues[0].setString(columns[this.rowid].getLabel());
            }
            this.teColumnValues[0].setColor(color);
            table_left = this.x + this.rendererConfig.getTABLE_VERT_LEFT();
            String str = cell != null ? cell : "";
            if (this.teColumnValues[1] == null) {
                this.teColumnValues[1] = ResMan.getInstance().newTextElement(this.screenId, font, str, false);
                this.teColumnValues[1].setPosition(table_left, this.y + textHeight);
            } else {
                this.teColumnValues[1].setString(str);
            }
            this.teColumnValues[1].setColor(n);
            composite.addDrawable(this.teColumnValues[0], 0);
            composite.addDrawable(this.teColumnValues[1], 0);
        }
    }

    public void cleanup(HMITerminalImpl hMITerminalImpl) {
        super.cleanup(hMITerminalImpl);
    }
}

