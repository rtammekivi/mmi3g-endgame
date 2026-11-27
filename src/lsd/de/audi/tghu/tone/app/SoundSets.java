/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.util.SimpleIntIntMap;
import de.audi.tghu.tone.app.ToneAppFull;

public class SoundSets
implements ChoiceListener {
    private static final int SOUNDSET_UNDEF = 0;
    private static final int SOUNDSET_BASIC = 1;
    private static final int SOUNDSET_STANDARD = 2;
    private static final int SOUNDSET_ADVANCED_BO_ASK = 3;
    private static final int SOUNDSET_PREMIUM_BOSE = 4;
    private static final int SOUNDSET_PREMIUM_BO_LEAR_CABRIO_COUPE = 5;
    private static final int SOUNDSET_PREMIUM_BO_ASK = 6;
    private static final int SOUNDSET_PREMIUM_BO_LEAR_FULL = 7;
    private static final int HMI_PREMIUM_AMPLIFIER_BOSE = 0;
    private static final int HMI_PREMIUM_AMPLIFIER_BO_LEAR2 = 1;
    private static final int HMI_PREMIUM_AMPLIFIER_BO_LEAR1_ASK1 = 2;
    private final SimpleIntIntMap soundsetsHMIStandard;
    private final SimpleIntIntMap soundsetsHMIPremiumBOAsk;
    private final SimpleIntIntMap soundsetsHMIAdvancedBOAsk;
    private final SimpleIntIntMap soundsetsHMIPremiumBose;
    private final SimpleIntIntMap soundsetsHMIPremiumBOLearFull;
    private final SimpleIntIntMap soundsetsHMIPremiumBOLearCabrioCoupe;
    private final int[] soundsetsMOSTStandard;
    private final int[] soundsetsMOSTAdvancedBOAsk;
    private final int[] soundsetsMOSTPremiumBose;
    private final int[] soundsetsMOSTPremiumBOAsk;
    private final int[] soundsetsMOSTPremiumBOLearFull;
    private final int[] soundsetsMOSTPremiumBOLearCabrioCoupe;
    private final ToneAppFull tone;
    private int activeSoundsetVariant;

    {
        activeSoundsetVariant = 0;
        soundsetsMOSTStandard = new int[]{6, 7};
    }

    SoundSets(ToneAppFull toneAppFull) {
        this.soundsetsHMIStandard = new SimpleIntIntMap(2);
        this.soundsetsHMIStandard.add(6, 0);
        this.soundsetsHMIStandard.add(7, 1);
        this.soundsetsMOSTAdvancedBOAsk = new int[]{5, 0, 1, 2};
        this.soundsetsHMIAdvancedBOAsk = new SimpleIntIntMap(4);
        this.soundsetsHMIAdvancedBOAsk.add(5, 0);
        this.soundsetsHMIAdvancedBOAsk.add(0, 1);
        this.soundsetsHMIAdvancedBOAsk.add(1, 2);
        this.soundsetsHMIAdvancedBOAsk.add(2, 3);
        this.soundsetsMOSTPremiumBose = new int[]{0, 1, 2, 3, 4};
        this.soundsetsHMIPremiumBose = new SimpleIntIntMap(5);
        this.soundsetsHMIPremiumBose.add(0, 0);
        this.soundsetsHMIPremiumBose.add(1, 1);
        this.soundsetsHMIPremiumBose.add(2, 2);
        this.soundsetsHMIPremiumBose.add(3, 3);
        this.soundsetsHMIPremiumBose.add(4, 4);
        this.soundsetsMOSTPremiumBOAsk = new int[]{5, 0, 1, 2};
        this.soundsetsHMIPremiumBOAsk = new SimpleIntIntMap(4);
        this.soundsetsHMIPremiumBOAsk.add(5, 0);
        this.soundsetsHMIPremiumBOAsk.add(0, 1);
        this.soundsetsHMIPremiumBOAsk.add(1, 2);
        this.soundsetsHMIPremiumBOAsk.add(2, 3);
        this.soundsetsMOSTPremiumBOLearFull = new int[]{5, 0, 1, 2};
        this.soundsetsHMIPremiumBOLearFull = new SimpleIntIntMap(4);
        this.soundsetsHMIPremiumBOLearFull.add(5, 0);
        this.soundsetsHMIPremiumBOLearFull.add(0, 1);
        this.soundsetsHMIPremiumBOLearFull.add(1, 2);
        this.soundsetsHMIPremiumBOLearFull.add(2, 3);
        this.soundsetsMOSTPremiumBOLearCabrioCoupe = new int[]{5, 0, 1};
        this.soundsetsHMIPremiumBOLearCabrioCoupe = new SimpleIntIntMap(3);
        this.soundsetsHMIPremiumBOLearCabrioCoupe.add(5, 0);
        this.soundsetsHMIPremiumBOLearCabrioCoupe.add(0, 1);
        this.soundsetsHMIPremiumBOLearCabrioCoupe.add(1, 2);
        this.tone = toneAppFull;
        this.tone.modelBank.soundSetStandardChoice.setChoiceListener(this);
        this.tone.modelBank.soundSetAdvancedChoice.setChoiceListener(this);
        this.tone.modelBank.soundSetPremiumChoice.setChoiceListener(this);
    }

    void updateAmplifier(int n) {
        this.tone.logger.app.log(10000000, 655560, (long)n);
        block0 : switch (n) {
            case 1: {
                this.activeSoundsetVariant = 1;
                break;
            }
            case 2: {
                this.activeSoundsetVariant = 2;
                break;
            }
            case 3: 
            case 6: {
                this.activeSoundsetVariant = 3;
                this.tone.modelBank.premiumAmplifierVariantChoice.setValue(-1);
                break;
            }
            case 0: {
                this.activeSoundsetVariant = 4;
                this.tone.modelBank.premiumAmplifierVariantChoice.setValue(0);
                break;
            }
            case 7: {
                this.activeSoundsetVariant = 7;
                this.tone.modelBank.premiumAmplifierVariantChoice.setValue(2);
                break;
            }
            case 4: 
            case 5: {
                int n2 = this.tone.storage.getVehicleDerivat();
                this.tone.logger.app.log(10000000, 655561, (long)n, (long)n2);
                switch (n2) {
                    case 2: 
                    case 3: {
                        this.activeSoundsetVariant = 5;
                        this.tone.modelBank.premiumAmplifierVariantChoice.setValue(1);
                        break block0;
                    }
                }
                this.activeSoundsetVariant = 7;
                this.tone.modelBank.premiumAmplifierVariantChoice.setValue(2);
                break;
            }
            default: {
                this.activeSoundsetVariant = 0;
                this.tone.logger.app.log(10000, 655562, (long)n);
            }
        }
    }

    void updateSoundSet(int n) {
        this.tone.logger.app.log(10000000, 655563, (long)n);
        switch (this.activeSoundsetVariant) {
            case 1: {
                this.tone.logger.app.log(10000, 655564, (long)n);
                break;
            }
            case 2: {
                int n2 = this.soundsetsHMIStandard.get(n);
                this.updateModel(this.tone.modelBank.soundSetStandardChoice, n2);
                break;
            }
            case 3: {
                int n3 = this.soundsetsHMIAdvancedBOAsk.get(n);
                this.updateModel(this.tone.modelBank.soundSetAdvancedChoice, n3);
                break;
            }
            case 4: {
                int n4 = this.soundsetsHMIPremiumBose.get(n);
                this.updateModel(this.tone.modelBank.soundSetPremiumChoice, n4);
                break;
            }
            case 5: {
                int n5 = this.soundsetsHMIPremiumBOLearCabrioCoupe.get(n);
                this.updateModel(this.tone.modelBank.soundSetPremiumChoice, n5);
                break;
            }
            case 6: {
                int n6 = this.soundsetsHMIPremiumBOAsk.get(n);
                this.updateModel(this.tone.modelBank.soundSetPremiumChoice, n6);
                break;
            }
            case 7: {
                int n7 = this.soundsetsHMIPremiumBOLearFull.get(n);
                this.updateModel(this.tone.modelBank.soundSetPremiumChoice, n7);
                break;
            }
            default: {
                this.tone.logger.app.log(10000, 655565, (long)n);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        block0 : switch (n) {
            case 100015: {
                this.selectSoundSet(n2, this.soundsetsMOSTStandard, "Standard");
                break;
            }
            case 100013: {
                this.selectSoundSet(n2, this.soundsetsMOSTAdvancedBOAsk, "Advanced - B&O ASK (V2)");
                break;
            }
            case 100014: {
                switch (this.activeSoundsetVariant) {
                    case 4: {
                        this.selectSoundSet(n2, this.soundsetsMOSTPremiumBose, "Premium - Bose");
                        break block0;
                    }
                    case 7: {
                        this.selectSoundSet(n2, this.soundsetsMOSTPremiumBOLearFull, "Premium - B&O Lear (V1)");
                        break block0;
                    }
                    case 5: {
                        this.selectSoundSet(n2, this.soundsetsMOSTPremiumBOLearCabrioCoupe, "Premium - B&O Lear (V2)");
                        break block0;
                    }
                    case 6: {
                        this.selectSoundSet(n2, this.soundsetsMOSTPremiumBOAsk, "Premium - B&O ASK (V2)");
                        break block0;
                    }
                }
                this.tone.logger.hmi.log(10000, 655566, (long)n, (long)n2, (long)this.activeSoundsetVariant);
                break;
            }
            default: {
                this.tone.logger.hmi.log(10000, 655567, (long)n, (long)n2);
            }
        }
    }

    private void updateModel(ChoiceModelApp choiceModelApp, int n) {
        if (n != -1) {
            this.tone.logger.app.log(10000000, 655568, (long)choiceModelApp.getID(), (long)n);
            choiceModelApp.setValue(n);
        } else {
            this.tone.logger.app.log(10000, 655569, (long)choiceModelApp.getID(), (long)n);
        }
    }

    private void selectSoundSet(int n, int[] nArray, String string) {
        this.tone.logger.hmi.log(10000000, 655570, (Object)string, (long)n);
        try {
            this.tone.dsi.setSoundSet(nArray[n]);
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            this.tone.logger.app.log(10000, 655571, (Object)string, (long)n);
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
    }
}

