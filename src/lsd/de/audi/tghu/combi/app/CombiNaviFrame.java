/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiIntegerElement;
import de.audi.atip.hmi.combi.CombiRGIElement;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.tghu.combi.app.CombiAbstractFrame;

public class CombiNaviFrame
extends CombiAbstractFrame {
    private CombiTextElement ciElementNaviStreetName;
    private CombiTextElement ciElementNaviDistToMan;
    private CombiIntegerElement ciElementNaviDistToManBargraph;
    private CombiTextElement ciElementNaviDistToDest;
    private CombiTextElement ciElementNaviTimeToArrival;
    private CombiRGIElement ciElementNaviRGI;

    public CombiNaviFrame() {
        this.setUpdated(false);
        this.ciElementNaviDistToDest = new CombiTextElement();
        this.ciElementNaviDistToMan = new CombiTextElement();
        this.ciElementNaviRGI = new CombiRGIElement();
        this.ciElementNaviStreetName = new CombiTextElement();
        this.ciElementNaviTimeToArrival = new CombiTextElement();
        this.ciElementNaviDistToManBargraph = new CombiIntegerElement();
    }

    public CombiNaviFrame(CombiElementBank combiElementBank) {
        this.copyData(combiElementBank, false);
    }

    public CombiNaviFrame(CombiElementBank combiElementBank, boolean bl) {
        this.copyData(combiElementBank, bl);
    }

    protected CombiNaviFrame(String string, String string2) {
        this.setUpdated(true);
        this.ciElementNaviDistToDest = new CombiTextElement();
        this.ciElementNaviDistToDest.dirty = true;
        this.ciElementNaviDistToDest.text = string2;
        this.ciElementNaviDistToMan = new CombiTextElement();
        this.ciElementNaviRGI = new CombiRGIElement();
        this.ciElementNaviStreetName = new CombiTextElement();
        this.ciElementNaviStreetName.dirty = true;
        this.ciElementNaviStreetName.text = string;
        this.ciElementNaviTimeToArrival = new CombiTextElement();
        this.ciElementNaviDistToManBargraph = new CombiIntegerElement();
    }

    public void copyData(CombiElementBank combiElementBank, boolean bl) {
        this.setUpdated(false);
        if (this.ciElementNaviDistToDest == null) {
            this.ciElementNaviDistToDest = new CombiTextElement();
            this.ciElementNaviDistToMan = new CombiTextElement();
            this.ciElementNaviRGI = new CombiRGIElement();
            this.ciElementNaviStreetName = new CombiTextElement();
            this.ciElementNaviTimeToArrival = new CombiTextElement();
            this.ciElementNaviDistToManBargraph = new CombiIntegerElement();
        }
        if (combiElementBank.getTextElementAt((int)7).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(7).copy(this.ciElementNaviDistToDest);
            combiElementBank.getTextElementAt((int)7).dirty = false;
            this.ciElementNaviDistToDest.dirty = true;
            if (combiElementBank.getTextElementAt((int)7).text == null) {
                this.ciElementNaviDistToDest.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)6).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(6).copy(this.ciElementNaviDistToMan);
            combiElementBank.getTextElementAt((int)6).dirty = false;
            this.ciElementNaviDistToMan.dirty = true;
            if (combiElementBank.getTextElementAt((int)6).text == null) {
                this.ciElementNaviDistToMan.text = "";
            }
        }
        if (combiElementBank.getRGIElement().dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getRGIElement().copy(this.ciElementNaviRGI);
            combiElementBank.getRGIElement().dirty = false;
            this.ciElementNaviRGI.dirty = true;
        }
        if (combiElementBank.getTextElementAt((int)5).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(5).copy(this.ciElementNaviStreetName);
            combiElementBank.getTextElementAt((int)5).dirty = false;
            this.ciElementNaviStreetName.dirty = true;
            if (combiElementBank.getTextElementAt((int)5).text == null) {
                this.ciElementNaviStreetName.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)8).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(8).copy(this.ciElementNaviTimeToArrival);
            combiElementBank.getTextElementAt((int)8).dirty = false;
            this.ciElementNaviTimeToArrival.dirty = true;
            if (combiElementBank.getTextElementAt((int)8).text == null) {
                this.ciElementNaviTimeToArrival.text = "";
            }
        }
        if (combiElementBank.getIntegerElementAt((int)18).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getIntegerElementAt(18).copy(this.ciElementNaviDistToManBargraph);
            combiElementBank.getIntegerElementAt((int)18).dirty = false;
            this.ciElementNaviDistToManBargraph.dirty = true;
        }
    }

    public CombiTextElement getCiElementNaviStreetName() {
        return this.ciElementNaviStreetName;
    }

    public CombiTextElement getCiElementNaviDistToDest() {
        return this.ciElementNaviDistToDest;
    }

    public CombiTextElement getCiElementNaviDistToMan() {
        return this.ciElementNaviDistToMan;
    }

    public CombiTextElement getCiElementNaviTimeToArrival() {
        return this.ciElementNaviTimeToArrival;
    }

    public CombiRGIElement getCiElementNaviRGI() {
        return this.ciElementNaviRGI;
    }

    public CombiIntegerElement getCiElementNaviDistToManBargraph() {
        return this.ciElementNaviDistToManBargraph;
    }

    public void deinitialize() {
        this.ciElementNaviDistToDest.dirty = false;
        this.ciElementNaviDistToMan.dirty = false;
        this.ciElementNaviDistToManBargraph.dirty = false;
        this.ciElementNaviRGI.dirty = false;
        this.ciElementNaviStreetName.dirty = false;
        this.ciElementNaviTimeToArrival.dirty = false;
        this.setDSIResponseExpected(false);
        this.setUpdated(false);
    }

    public void rollback() {
        if (this.ciElementNaviDistToDest.dirty) {
            CombiElementBank.getInstance().getCombiElementAt((int)7).dirty = true;
        }
        if (this.ciElementNaviDistToMan.dirty) {
            CombiElementBank.getInstance().getCombiElementAt((int)6).dirty = true;
        }
        if (this.ciElementNaviDistToManBargraph.dirty) {
            CombiElementBank.getInstance().getCombiElementAt((int)18).dirty = true;
        }
        if (this.ciElementNaviRGI.dirty) {
            CombiElementBank.getInstance().getCombiElementAt((int)17).dirty = true;
        }
        if (this.ciElementNaviStreetName.dirty) {
            CombiElementBank.getInstance().getCombiElementAt((int)5).dirty = true;
        }
        if (this.ciElementNaviTimeToArrival.dirty) {
            CombiElementBank.getInstance().getCombiElementAt((int)8).dirty = true;
        }
    }
}

