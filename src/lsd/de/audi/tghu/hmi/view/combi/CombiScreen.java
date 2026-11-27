/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiConnector;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiIntegerElement;
import de.audi.atip.hmi.combi.FrameElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.TextReplacement;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;
import de.audi.atip.hmi.view.HMIView;

public class CombiScreen
extends ScreenWidget
implements CombiWidget {
    private FrameElement frameElement = new FrameElement();
    private int style = 0;
    private int eventProcessing = 0;
    private static CombiConnector combiConnector = null;
    private static CombiScreen hiddenScreen = null;

    public CombiScreen() {
        this(0);
    }

    public CombiScreen(int n) {
        super(n);
    }

    public void connected(boolean bl) {
        CombiUtil.getLogChannel().log(10000000, "CombiScreen#connected is called reinit: %1, style: %2, frame: %3, id: %4", bl, (Object)this.formatStyle(), (Object)this.frameElement, (long)this.id);
        if (this.eventProcessing == 0 || hiddenScreen != this) {
            super.connected(bl);
            CombiElementBank combiElementBank = CombiElementBank.getInstance();
            combiElementBank.resetCombiElements(this.frameElement.frameID);
        } else {
            CombiUtil.getLogChannel().log(10000000, "CombiScreen#connected() - hidden screen already connected!");
            if (this == hiddenScreen && bl) {
                super.connected(bl);
                CombiElementBank combiElementBank = CombiElementBank.getInstance();
                combiElementBank.resetCombiElements(this.frameElement.frameID);
            }
        }
        if (this.eventProcessing == 1 && hiddenScreen == null) {
            CombiUtil.getLogChannel().log(10000000, "CombiScreen#connected() - registering hidden screen");
            hiddenScreen = this;
        } else {
            CombiUtil.getLogChannel().log(10000000, "CombiScreen#connected() - hidden screen already registered!");
        }
    }

    public void disconnecting() {
        CombiUtil.getLogChannel().log(10000000, "CombiScreen#disconnecting is called, screen id: %1 ", (long)this.id);
        if (this == hiddenScreen) {
            CombiUtil.getLogChannel().log(10000000, "CombiScreen#disconnecting() - disconnect on hidden screen ignored!");
            super.disconnecting();
        } else {
            super.disconnecting();
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        boolean bl = this.doProcessModelUpdateEvent(modelUpdateEvent);
        if (bl) {
            this.triggerRepaint();
        } else if (hiddenScreen != null && hiddenScreen != this && (bl = hiddenScreen.doProcessModelUpdateEvent(modelUpdateEvent))) {
            CombiScreen.refreshTerminal(hiddenScreen, true);
        }
    }

    private boolean doProcessModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        CombiUtil.getLogChannel().log(10000000, "CombiScreen#doProcessModelUpdateEvent id: %1 modelId: %2 ", (long)modelUpdateEvent.getID(), (long)modelUpdateEvent.getModelId());
        boolean bl = false;
        if (modelUpdateEvent.getModelType() == 100) {
            ModelUpdateEvent[] modelUpdateEventArray = modelUpdateEvent.getNestedEvents();
            for (int i = 0; i < modelUpdateEventArray.length; ++i) {
                bl |= this.propagateModelUpdateEvent(modelUpdateEventArray[i]);
            }
        } else {
            bl = this.propagateModelUpdateEvent(modelUpdateEvent);
        }
        return bl;
    }

    protected boolean propagateModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        CombiUtil.getLogChannel().log(10000000, "CombiScreen#propagateModelUpdateEvent - modelId: %1", (long)modelUpdateEvent.getModelId());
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
                } else if (n == n2) {
                    this.screenFactory.executeCondition(n, this.id, this.conditionWidgets[i]);
                    bl = true;
                    break;
                } else {
                    CombiUtil.getLogChannel().log(10000000, "CombiScreen#processModelUpdateEvent There's no conditions which has model with model id %1 as source", (long)n);
                    break;
                }
            }
        }
        if (this.replacementIDs != null) {
            for (int i = 0; i < this.replacementIDs.length; ++i) {
                n2 = this.replacementIDs[i];
                if (n2 < n) {
                } else if (n == n2) {
                    ((TextReplacement)this.replacementWidgets[i]).processTextReplacementUpdateEvent();
                    bl = true;
                } else {
                    break;
                }
            }
        }
        return bl;
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (combiConnector != null && combiConnector.processMFLEvents()) {
            super.keyTurned(wheelButtonEvent);
        }
    }

    protected boolean checkPropagateTurnEvent(WheelButtonEvent wheelButtonEvent) {
        return true;
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (combiConnector != null && combiConnector.processMFLEvents()) {
            super.keyPressed(keyEvent);
        }
    }

    public void triggerRepaint() {
        this.paint();
    }

    public void paint() {
        CombiUtil.getLogChannel().log(10000000, "CombiScreen#paint is called, screen id: %3, frame: %1, style: %2", (Object)this.frameElement, (Object)this.formatStyle(), (long)this.id);
        CombiScreen.refreshTerminal(this, false);
    }

    public int getEventProcessing() {
        if (hiddenScreen != null && hiddenScreen == this) {
            return 1;
        }
        return super.getEventProcessing();
    }

    private static void refreshTerminal(CombiScreen combiScreen, boolean bl) {
        CombiUtil.getLogChannel().log(10000000, "CombiScreen#refreshTerminal() - screen id: %2, hidden: %1", bl, (long)combiScreen.id);
        CombiElementBank combiElementBank = CombiElementBank.getInstance();
        CombiIntegerElement combiIntegerElement = combiElementBank.getIntegerElementAt(20);
        combiIntegerElement.setValue(combiScreen.style);
        combiScreen.addDirtyCombiElements(combiElementBank, bl);
        if (combiConnector != null) {
            if (combiElementBank.containsDirtyCombiElements()) {
                combiElementBank.logDirtyElements(CombiUtil.getLogChannel(), 10000000);
                combiConnector.paint(combiScreen.frameElement, bl);
            }
        } else {
            CombiUtil.getLogChannel().log(100000, "CombiScreen#refreshTerminal - combi connector not set!");
        }
    }

    public void setStyle(int n) {
        this.style = n;
    }

    public static void setCombiConnector(CombiConnector combiConnector) {
        CombiScreen.combiConnector = combiConnector;
    }

    public static CombiConnector getCombiConnector() {
        return combiConnector;
    }

    public void setEventProcessing(int n) {
        this.eventProcessing = n;
    }

    private String formatStyle() {
        String string = null;
        switch (this.style) {
            case 0: {
                string = "undefined";
                break;
            }
            case 1: {
                string = "telephone";
                break;
            }
            case 2: {
                string = "radio";
                break;
            }
            case 3: {
                string = "adressbook";
                break;
            }
            case 4: {
                string = "car";
                break;
            }
            case 5: {
                string = "navi";
                break;
            }
            case 6: {
                string = "media";
                break;
            }
            default: {
                string = "unknown";
            }
        }
        return string;
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.children != null) {
            CombiWidget combiWidget = null;
            int n = this.children.size();
            for (int i = 0; i < n; ++i) {
                combiWidget = (CombiWidget)this.children.get(i);
                combiWidget.addDirtyCombiElements(combiElementBank, bl);
                combiWidget.setDirtyFlag(false);
            }
        }
    }

    public boolean isCell() {
        return false;
    }

    public boolean isFrame() {
        return true;
    }

    public void setLogicalWidgetID(int n) {
        this.frameElement.frameID = n;
    }

    public void setDirtyFlag(boolean bl) {
    }
}

