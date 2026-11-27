// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import java.util.Iterator;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import java.util.HashMap;
import java.util.ArrayList;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.MixedListScrollWidget;
import de.audi.tghu.hmi.view.RedrawContext;

public class MixedListWidget extends AbstractWidget
{
    private ArrayList invalidItems;
    private int[] labelData;
    private int mode;
    private HashMap availableLineDescriptions;
    private static final boolean showDebugInfo;
    
    public MixedListWidget() {
        this.mode = 0;
        this.availableLineDescriptions = new HashMap();
        super.role |= 0x100;
    }
    
    public void setDepthOfItem(final int n, final int depth) {
        if (super.children != null && super.children.size() > n && super.children.get(n) != null) {
            ((MixedListScrollWidget)super.children.get(n)).setDepth(depth);
        }
    }
    
    public void setOpacity(final float n) {
        super.setOpacity(n);
        int n2 = 0;
        if (super.children != null) {
            n2 = super.children.size();
        }
        for (int i = 0; i < n2; ++i) {
            if (super.children.get(i) != null) {
                ((AbstractWidget)super.children.get(i)).setOpacity(n);
            }
        }
        if (this.invalidItems != null) {
            n2 = this.invalidItems.size();
        }
        for (int j = 0; j < n2; ++j) {
            if (this.invalidItems.get(j) != null) {
                ((AbstractWidget)this.invalidItems.get(j)).setX(super.x);
            }
        }
    }
    
    public void setOpacity(final int n, final float opacity) {
        if (super.children != null && super.children.size() > n && super.children.get(n) != null) {
            ((MixedListScrollWidget)super.children.get(n)).setOpacity(opacity);
        }
    }
    
    public void setVisible(final boolean b) {
        super.setVisible(b);
        int size = 0;
        if (super.children != null) {
            size = super.children.size();
        }
        for (int i = 0; i < size; ++i) {
            if (super.children.get(i) != null) {
                ((AbstractWidget)super.children.get(i)).setVisible(b);
            }
        }
    }
    
    public void setX(final int x) {
        super.setX(x);
        int n = 0;
        if (super.children != null) {
            n = super.children.size();
        }
        for (int i = 0; i < n; ++i) {
            if (super.children.get(i) != null) {
                ((AbstractWidget)super.children.get(i)).setX(x);
            }
        }
        if (this.invalidItems != null) {
            n = this.invalidItems.size();
        }
        for (int j = 0; j < n; ++j) {
            if (this.invalidItems.get(j) != null) {
                ((AbstractWidget)this.invalidItems.get(j)).setX(x);
            }
        }
    }
    
    public void setY(final int n, final int y) {
        if (super.children != null && super.children.size() > n && super.children.get(n) != null) {
            ((MixedListScrollWidget)super.children.get(n)).setY(y);
        }
    }
    
    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initializeItems();
        super.connected(hmiTerminalImpl, abstractScreenFactory, b);
        this.connectInvalidItems(b);
    }
    
    private void connectInvalidItems(final boolean b) {
        final int size = this.invalidItems.size();
        MixedListScrollWidget mixedListScrollWidget;
        for (int i = 0; i < size; ++i) {
            mixedListScrollWidget = (MixedListScrollWidget)this.invalidItems.get(i);
            if (mixedListScrollWidget != null) {
                mixedListScrollWidget.connected(super.terminal, super.screenFactory, b);
            }
        }
    }
    
    public void disconnecting() {
        super.disconnecting();
        this.disconnectInvalidItems();
    }
    
    private void disconnectInvalidItems() {
        final int size = this.invalidItems.size();
        MixedListScrollWidget mixedListScrollWidget;
        for (int i = 0; i < size; ++i) {
            mixedListScrollWidget = (MixedListScrollWidget)this.invalidItems.get(i);
            if (mixedListScrollWidget != null) {
                mixedListScrollWidget.disconnecting();
            }
        }
    }
    
    public void insertItem(final int n, final boolean b) {
        if (super.children != null && this.invalidItems.size() > 0) {
            this.makeItemValid(n);
            this.adjustModelRows(b);
            ((MixedListScrollWidget)super.children.get(n)).update();
        }
    }
    
    private void makeItemValid(final int n) {
        final MixedListScrollWidget mixedListScrollWidget = (MixedListScrollWidget)this.invalidItems.remove(0);
        mixedListScrollWidget.setVisible(true);
        mixedListScrollWidget.setOpacity(0.0f);
        mixedListScrollWidget.setModel(super.model);
        super.children.add(n, mixedListScrollWidget);
        mixedListScrollWidget.setParent(this);
    }
    
    private void adjustModelRows(final boolean b) {
        final int size = super.children.size();
        if (b) {
            ((MixedListScrollWidget)super.children.get(0)).setModelRow(-1);
            for (int i = 1; i < size; ++i) {
                if (super.children.get(i) != null) {
                    ((MixedListScrollWidget)super.children.get(i)).setModelRow(i - 1);
                }
            }
        }
        else {
            for (int j = 0; j < size; ++j) {
                if (super.children.get(j) != null) {
                    ((MixedListScrollWidget)super.children.get(j)).setModelRow(j);
                }
            }
        }
    }
    
    public void removeItem(final int n) {
        if (super.children != null && super.children.size() > n && super.children.get(n) != null) {
            this.makeItemInvalid(n);
            this.adjustModelRows(false);
        }
    }
    
    private void makeItemInvalid(final int n) {
        final MixedListScrollWidget mixedListScrollWidget = (MixedListScrollWidget)super.children.remove(n);
        mixedListScrollWidget.setModelRow(-1);
        mixedListScrollWidget.setModel(null);
        this.invalidItems.add(mixedListScrollWidget);
    }
    
    public void render(final RedrawContext redrawContext) {
        AbstractWidget.logChannel.log(1000000, "MixedListWidget#render mixedlistwidget itself doesn't render anything");
        if (MixedListWidget.showDebugInfo) {
            this.renderDebugInfo(redrawContext);
        }
    }
    
    private void renderDebugInfo(RedrawContext redrawContext) {
        if (this.children != null) {
            MixedListScrollWidget mixedListScrollWidget;
            StringBuffer stringBuffer;
            int n2 = this.children.size();
            int n3 = this.invalidItems.size();
            String[] stringArray = new String[n2 + n3];
            int n;
            for (n = 0; n < n2; ++n) {
                stringBuffer = new StringBuffer();
                mixedListScrollWidget = (MixedListScrollWidget)this.children.get(n);
                stringBuffer.append("Valid item: " + n);
                stringBuffer.append(" row:" + mixedListScrollWidget.getModelRow() + " format:" + mixedListScrollWidget.getFormat());
                stringBuffer.append(" x:" + mixedListScrollWidget.getX() + " y:" + mixedListScrollWidget.getY());
                stringBuffer.append(" isVisible:" + mixedListScrollWidget.isVisible() + " opacity:" + mixedListScrollWidget.opacity);
                stringArray[n] = stringBuffer.toString();
            }
            for (n = 0; n < n3; ++n) {
                stringBuffer = new StringBuffer();
                mixedListScrollWidget = (MixedListScrollWidget)this.invalidItems.get(n);
                stringBuffer.append("Invalid item: " + n);
                stringBuffer.append(" row:" + mixedListScrollWidget.getModelRow() + " format:" + mixedListScrollWidget.getFormat());
                stringBuffer.append(" x:" + mixedListScrollWidget.getX() + " y:" + mixedListScrollWidget.getY());
                stringBuffer.append(" isVisible:" + mixedListScrollWidget.isVisible() + " opacity:" + mixedListScrollWidget.opacity);
                stringArray[n2 + n] = stringBuffer.toString();
            }
            this.terminal.getStatistics().showStatistics(4, stringArray, false);
        }
    }
    
    public void update(final int n) {
        if (super.children != null && super.children.size() > n && super.children.get(n) != null) {
            ((MixedListScrollWidget)super.children.get(n)).update();
        }
    }
    
    public void updateAll() {
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                this.update(i);
            }
        }
    }
    
    public void setMode(final int mode) {
        this.mode = mode;
    }
    
    public void setRouteCalcTextID(final int n) {
        if (this.labelData != null) {
            this.labelData = new int[] { n };
        }
    }
    
    public void setLabelData(final int[] labelData) {
        this.labelData = labelData;
    }
    
    private void buildItems() {
        MixedListScrollWidget mixedListScrollWidget;
        MixedListScrollWidget mixedListScrollWidget2;
        if (super.children == null) {
            for (int i = 0; i < 3; ++i) {
                mixedListScrollWidget = new MixedListScrollWidget();
                mixedListScrollWidget.setBitmaps(super.bitmapIndices);
                this.add(mixedListScrollWidget);
                Iterator iterator = this.availableLineDescriptions.keySet().iterator();
                ListLineDescription[] listLineDescriptionArray = null;
                Integer n = null;
                while (iterator.hasNext()) {
                    n = (Integer)iterator.next();
                    listLineDescriptionArray = (ListLineDescription[])this.availableLineDescriptions.get(n);
                    mixedListScrollWidget.setLineDescriptions(listLineDescriptionArray, n.intValue());
                }
            }
        }
        if (this.invalidItems == null) {
            this.invalidItems = new ArrayList(4);
            mixedListScrollWidget2 = new MixedListScrollWidget();
            mixedListScrollWidget2.setBitmaps(super.bitmapIndices);
            mixedListScrollWidget2.setModelRow(-1);
            mixedListScrollWidget2.setModel(null);
            mixedListScrollWidget2.setVisible(false);
            this.invalidItems.add(mixedListScrollWidget2);
            Iterator iterator2 = this.availableLineDescriptions.keySet().iterator();
            ListLineDescription[] listLineDescriptionArray2 = null;
            Integer n2 = null;
            while (iterator2.hasNext()) {
                n2 = (Integer)iterator2.next();
                listLineDescriptionArray2 = (ListLineDescription[])this.availableLineDescriptions.get(n2);
                mixedListScrollWidget2.setLineDescriptions(listLineDescriptionArray2, n2.intValue());
            }
        }
    }
    
    private void initializeItems() {
        MixedListScrollWidget mixedListScrollWidget;
        MixedListScrollWidget mixedListScrollWidget2;
        if (this.children == null || this.invalidItems == null) {
            this.buildItems();
        }
        int n = this.children.size();
        if (this.mode == 1) {
            for (int i = 0; i < n; ++i) {
                mixedListScrollWidget = (MixedListScrollWidget)this.children.get(i);
                mixedListScrollWidget.setBounds(this.x, this.y + this.height - 195, this.width, 195);
                mixedListScrollWidget.setModel(this.model);
                mixedListScrollWidget.setModelRow(i);
                mixedListScrollWidget.setLabelData(this.labelData);
            }
        } else {
            int n3 = 102;
            int n2;
            for (n2 = 0; n2 < n; ++n2) {
                mixedListScrollWidget = (MixedListScrollWidget)this.children.get(n2);
                mixedListScrollWidget.setBounds(this.x, this.y + n2 * 106, this.width, n3);
                mixedListScrollWidget.setModel(this.model);
                mixedListScrollWidget.setModelRow(n2);
                mixedListScrollWidget.setLabelData(this.labelData);
            }
            n2 = this.invalidItems.size();
            for (int i = 0; i < n2; ++i) {
                mixedListScrollWidget2 = (MixedListScrollWidget)this.invalidItems.get(i);
                mixedListScrollWidget2.setBounds(this.x, this.y, this.width, 102);
                mixedListScrollWidget2.setModel(null);
                mixedListScrollWidget2.setModelRow(-1);
                mixedListScrollWidget2.setLabelData(this.labelData);
            }
        }
    }
    
    public void setLineDescriptions(final ListLineDescription[] array, final int n) {
        if (array != null && n >= 0) {
            this.availableLineDescriptions.put(new Integer(n), array);
        }
        else {
            AbstractWidget.logChannel.log(10000, "MixedListScrollWidget#setLineDescriptions invalid parameters set");
        }
    }
    
    static {
        showDebugInfo = (System.getProperty("debugMixedList") != null);
    }
}
