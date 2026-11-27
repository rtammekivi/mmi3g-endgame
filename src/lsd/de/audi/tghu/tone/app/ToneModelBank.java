/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.model.AbstractModelBank;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.RangeModelApp;

public class ToneModelBank
extends AbstractModelBank {
    public static final int AMPLIFIER_COLOR_SCHEME_CHOICE = 100001;
    public static final int AMPLIFIER_NAME_LABEL = 100002;
    public static final int AMPLIFIER_TITLE_CHOICE = 100004;
    public static final int BALANCE_RANGE = 100005;
    public static final int BASS_RANGE = 100006;
    public static final int DSP_LEVELLING_RANGE = 100007;
    public static final int DSP_SOURROUND_RANGE = 100008;
    public static final int DYN_SOUND_CONTROL_CHOICE = 100009;
    public static final int FADER_RANGE = 100010;
    public static final int MFL_VOLUME_BUTTON = 100011;
    public static final int PREMIUM_AMPLIFIER_VARIANT_CHOICE = 100012;
    public static final int SOUND_SET_ADVANCED_CHOICE = 100013;
    public static final int SOUND_SET_PREMIUM_CHOICE = 100014;
    public static final int SOUND_SET_STANDARD_CHOICE = 100015;
    public static final int SOUND_VERSION_CHOICE = 100016;
    public static final int STATUS_BAR_ENT_MUTE_CHOICE = 100017;
    public static final int SUBWOOFER_RANGE = 100018;
    public static final int SURROUND_CHOICE = 100019;
    public static final int TREBLE_RANGE = 100020;
    public static final int VOLUME_RANGE = 100021;
    public static final int VOLUME_DEC_RANGE = 100022;
    public static final int VOLUME_NAV_RANGE = 100023;
    public static final int VOLUME_S_D_S_RANGE = 100024;
    public static final int VOLUME_T_P_RANGE = 100025;
    public static final int VOLUME_TEL_RANGE = 100026;
    public static final int VOLUME_TEL_CALL_RANGE = 100029;
    public ChoiceModelApp amplifierColorSchemeChoice = new ChoiceModel(100001);
    public LabelModelApp amplifierNameLabel = new LabelModel(100002);
    public ChoiceModelApp amplifierTitleChoice = new ChoiceModel(100004);
    public RangeModelApp balanceRange = new RangeModel(100005, 100003);
    public RangeModelApp bassRange = new RangeModel(100006, 100005);
    public RangeModelApp dspLevellingRange = new RangeModel(100007, 100012);
    public RangeModelApp dspSourroundRange = new RangeModel(100008, 100011);
    public ChoiceModelApp dynSoundControlChoice = new ChoiceModel(100009);
    public RangeModelApp faderRange = new RangeModel(100010, 100004);
    public ButtonModelApp mflVolumeButton = new ButtonModel(100011);
    public ChoiceModelApp premiumAmplifierVariantChoice = new ChoiceModel(100012);
    public ChoiceModelApp soundSetAdvancedChoice = new ChoiceModel(100013);
    public ChoiceModelApp soundSetPremiumChoice = new ChoiceModel(100014);
    public ChoiceModelApp soundSetStandardChoice = new ChoiceModel(100015);
    public ChoiceModelApp soundVersionChoice = new ChoiceModel(100016);
    public ChoiceModelApp statusBarEntMuteChoice = new ChoiceModel(100017);
    public RangeModelApp subwooferRange = new RangeModel(100018, 100007);
    public ChoiceModelApp surroundChoice = new ChoiceModel(100019);
    public RangeModelApp trebleRange = new RangeModel(100020, 100006);
    public RangeModelApp volumeRange = new RangeModel(100021);
    public RangeModelApp volumeDecRange = new RangeModel(100022, 100015);
    public RangeModelApp volumeNavRange = new RangeModel(100023, 100014);
    public RangeModelApp volumeSDSRange = new RangeModel(100024, 100016);
    public RangeModelApp volumeTPRange = new RangeModel(100025, 100013);
    public RangeModelApp volumeTelRange = new RangeModel(100026, 100017);
    public RangeModelApp volumeTelCallRange = new RangeModel(100029, 30447);

    public ToneModelBank() {
        super(10, 30, 26);
        this.models[1] = (HMIModel)((Object)this.amplifierColorSchemeChoice);
        this.models[2] = (HMIModel)((Object)this.amplifierNameLabel);
        this.models[4] = (HMIModel)((Object)this.amplifierTitleChoice);
        this.models[5] = (HMIModel)((Object)this.balanceRange);
        this.models[6] = (HMIModel)((Object)this.bassRange);
        this.models[7] = (HMIModel)((Object)this.dspLevellingRange);
        this.models[8] = (HMIModel)((Object)this.dspSourroundRange);
        this.models[9] = (HMIModel)((Object)this.dynSoundControlChoice);
        this.models[10] = (HMIModel)((Object)this.faderRange);
        this.models[11] = (HMIModel)((Object)this.mflVolumeButton);
        this.models[12] = (HMIModel)((Object)this.premiumAmplifierVariantChoice);
        this.models[13] = (HMIModel)((Object)this.soundSetAdvancedChoice);
        this.models[14] = (HMIModel)((Object)this.soundSetPremiumChoice);
        this.models[15] = (HMIModel)((Object)this.soundSetStandardChoice);
        this.models[16] = (HMIModel)((Object)this.soundVersionChoice);
        this.models[17] = (HMIModel)((Object)this.statusBarEntMuteChoice);
        this.models[18] = (HMIModel)((Object)this.subwooferRange);
        this.models[19] = (HMIModel)((Object)this.surroundChoice);
        this.models[20] = (HMIModel)((Object)this.trebleRange);
        this.models[21] = (HMIModel)((Object)this.volumeRange);
        this.models[22] = (HMIModel)((Object)this.volumeDecRange);
        this.models[23] = (HMIModel)((Object)this.volumeNavRange);
        this.models[24] = (HMIModel)((Object)this.volumeSDSRange);
        this.models[25] = (HMIModel)((Object)this.volumeTPRange);
        this.models[26] = (HMIModel)((Object)this.volumeTelRange);
        this.models[29] = (HMIModel)((Object)this.volumeTelCallRange);
    }
}

