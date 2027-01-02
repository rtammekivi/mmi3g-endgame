package de.audi.tghu.media.hmi.evolution;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.tghu.fwhmi.PhoneLink;
import de.audi.tghu.hmi.view.ChoiceEnablerWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import fi.hybrid.a2dg.SolidPaint;

public class PhoneLinkKey extends SoftKeyWidgetEvolution {
    private static final int SOURCE_CHOICE = 20167;
    private static final int ANDROID_AUTO = 12;
    final ChoiceEnablerWidget enabler;

    public PhoneLinkKey(SolidPaint[] paints) {
        super(0, 45, 158, 195);
        final LabelWidget label = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(-1, paints);
        this.setBitmaps(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
        label.setBounds(label.getX(), 4, 280, 50);
        this.setListenEvent(9);
        this.add(label);
        this.enabler = new ChoiceEnablerWidget(SOURCE_CHOICE, ANDROID_AUTO, this, label) {
            protected boolean isOn() {
                label.setText(PhoneLink.phone());
                return super.isOn() && PhoneLink.inSession();
            }
        };
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == this.listenEvent && this.hasState(37)) {
            keyEvent.consume();
            PhoneLink.front();
        }
    }
}
