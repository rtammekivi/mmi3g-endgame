package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;

public class ChoiceEnablerWidget
extends AbstractWidget {
    private final AbstractWidget target;
    private final AbstractWidget label;
    private final int value;

    public ChoiceEnablerWidget(int modelID, int value, AbstractWidget target, AbstractWidget label) {
        this.target = target;
        this.label = label;
        this.value = value;
        this.setModelID(modelID);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.update();
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        this.update();
    }

    public void render(RedrawContext redrawContext) {
    }

    protected boolean isOn() {
        return this.model != null && ((ChoiceModelGUI)this.model).getValue() == this.value;
    }

    private void update() {
        boolean enabled = this.isOn();
        this.target.setEnabled(enabled);
        this.label.setVisible(enabled);
    }
}
