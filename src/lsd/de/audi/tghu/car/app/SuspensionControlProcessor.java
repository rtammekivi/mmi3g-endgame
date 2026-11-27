/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.car.app.CarMenus;
import de.audi.tghu.car.app.CarStorage;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities;
import org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities;
import org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControlListener;

public class SuspensionControlProcessor
implements ChoiceListener,
RangeListener,
DSICarSuspensionControlListener {
    static boolean SIMULATION = true;
    CarMenus carMenus;
    short[] attributes = new short[]{13, 14, 15, 21, 17, 19, 18, 16, 20, 6, 1, 2, 5, 3, 4, 12, 10, 8, 11, 7, 9};
    private static int[] availableConstants = new int[]{0, 1, 2};
    private int dsiAirSuspensionModel;
    private int dsiAirSuspensionDevice = 0;
    private boolean airSusp5Step;
    private boolean airSuspensionLoadingMode;
    private int carMainAirSuspensionD3C6TypeChoiceValuelastMode;
    static CarMenus carMenusInstance;
    private CharismaCapabilities lastCharismaCapabilities = new CharismaCapabilities(1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
    private int savedAirSuspensionCurrentNiveau;
    private int savedAirSuspensionTargetNiveau;

    public SuspensionControlProcessor(CarMenus carMenus) {
        this.carMenus = carMenus;
        this.createSuspensionControlListener();
        this.carMainAirSuspensionD3C6TypeChoiceValuelastMode = CarStorage.loadLastAirSuspensionMode();
        if (this.carMainAirSuspensionD3C6TypeChoiceValuelastMode == 0 || this.carMainAirSuspensionD3C6TypeChoiceValuelastMode == 1) {
            carMenus.logChannel.log(10000000, 393710, (long)this.carMainAirSuspensionD3C6TypeChoiceValuelastMode);
            carMenus.modelBank.carMainAirSuspensionD3C6TypeChoice.setValue(this.carMainAirSuspensionD3C6TypeChoiceValuelastMode);
        } else {
            carMenus.logChannel.log(10000000, 393711);
        }
        carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
        block0 : switch (carMenus.carCodingOptionVehicleModelLine) {
            case 0: {
                carMenus.modelBank.carAirsuspensionTypeChoice.setValue(0);
                carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(0);
                this.airSusp5Step = false;
                carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
                break;
            }
            case 1: {
                switch (carMenus.carCodingOptionVehicleDerivat) {
                    case 0: {
                        if (carMenus.carCodingOptionConfigurationLine == 2) {
                            carMenus.modelBank.carAirsuspensionTypeChoice.setValue(3);
                            carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
                            break block0;
                        }
                        carMenus.modelBank.carAirsuspensionTypeChoice.setValue(0);
                        carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(1);
                        this.airSusp5Step = false;
                        carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
                        break block0;
                    }
                    case 1: {
                        if (carMenus.carCodingOptionConfigurationLine == 2) {
                            carMenus.modelBank.carAirsuspensionTypeChoice.setValue(3);
                            carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
                            break block0;
                        }
                        carMenus.modelBank.carAirsuspensionTypeChoice.setValue(0);
                        carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(2);
                        this.airSusp5Step = false;
                        carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
                        break block0;
                    }
                    case 5: {
                        carMenus.modelBank.carAirsuspensionTypeChoice.setValue(1);
                        carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(3);
                        this.airSusp5Step = true;
                        carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
                        break block0;
                    }
                    default:
                }
                if (carMenus.carCodingOptionConfigurationLine == 2) {
                    carMenus.modelBank.carAirsuspensionTypeChoice.setValue(3);
                    carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
                    break;
                }
                carMenus.modelBank.carAirsuspensionTypeChoice.setValue(0);
                this.airSusp5Step = false;
                carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(0);
                break;
            }
            case 2: {
                carMenus.modelBank.carAirsuspensionTypeChoice.setValue(2);
                if (this.airSuspensionLoadingMode) {
                    carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(6);
                } else {
                    carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(5);
                }
                this.airSusp5Step = true;
                carMenus.modelBank.carAirsuspensionLoadingModeChoice.setValue(1);
                break;
            }
            default:
        }
        carMenus.modelBank.carMainAirSuspensionChoice.setChoiceListener(this);
        carMenus.modelBank.carMainAirSuspensionChoice.setStatus(0);
        carMenus.modelBank.carMainAirSuspensionChoice.setValue(-1);
        carMenus.modelBank.carSetupMenuCarjackChoice.setChoiceListener(this);
        Framework.getSysApp().getModelBank().carSetupMenuTrailerChoice.setChoiceListener(this);
        carMenus.modelBank.carSetupMenuCarJackAvailableChoice.setValue(1);
        if (carMenus.carCodingOptionVehicleModelLine == 2) {
            carMenus.modelBank.carSetupMenuLoadingAvailableChoice.setValue(1);
        } else {
            carMenus.modelBank.carSetupMenuLoadingAvailableChoice.setValue(0);
        }
        carMenus.modelBank.carSetupMenuTrailerAvailableChoice.setValue(1);
        carMenus.modelBank.carSetupMenuCarJackAvailableChoice.setStatus(0);
        carMenus.modelBank.carSetupMenuLoadingAvailableChoice.setStatus(0);
        carMenus.modelBank.carSetupMenuTrailerAvailableChoice.setStatus(0);
        carMenus.modelBank.carSetupMenuLoadingModeButton.setButtonListener(this);
        carMenus.modelBank.carSystemCharismaEngineAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaSteeringAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaDampingAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaSportDiffAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaAccAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaSoundAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaEngineChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaSteeringChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaDampingChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaSportDiffChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaAccChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaSoundChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaDriveAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaAdSteeringAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaDriveChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaAdSteeringChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaActiveSeatAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaBeltPretensionerAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaInteriorLightAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaSteeringLightAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCharismaActiveSeatChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaBeltPretensionerChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaInteriorLightChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemCharismaSteeringLightChoice.setChoiceListener(this);
    }

    public void setDSIValue(int n) {
        SuspensionControlProcessor.airSuspTest(n);
    }

    public static void airSuspTest(int n) {
        SuspensionControlProcessor.carMenusInstance.modelBank.carMainAirSuspensionChoice.setStatus(n);
        System.out.println("carMainAirSuspensionChoice.setStatus " + n);
    }

    void createSuspensionControlListener() {
        if (this.carMenus.dsiCarSuspensionControl != null) {
            try {
                this.carMenus.lcDSISuspension.log(1000000, 393712, (Object)this.attributes);
                this.carMenus.dsiCarSuspensionControl.setNotification(this.attributes, (DSIListener)this);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log(10000000, 393218);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log(10000000, 393219);
                dSIFatalException.printStackTrace();
            }
        }
    }

    private void setCapabilityState(ChoiceModelApp choiceModelApp, int n) {
        switch (n) {
            case 2: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(1);
                break;
            }
            case 0: {
                choiceModelApp.setValue(0);
                choiceModelApp.setStatus(0);
                break;
            }
            case 1: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(0);
                break;
            }
            default:
        }
    }

    public void unitsChanged() {
    }

    public void itemSelected(int n, int n2, int n3) {
        if (this.carMenus.dsiCarSuspensionControl == null) {
            this.carMenus.logChannel.log(10000, 393713, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393714, (long)n, (long)n2);
        int nc;
        try {
            switch (n) {
                case 60092: {
                    int n4 = -1;
                    block16 : switch (this.dsiAirSuspensionDevice) {
                        case 0: {
                            if (this.carMenus.carCodingOptionVehicleModelLine == 1 && this.carMenus.carCodingOptionVehicleDerivat == 5 || this.carMenus.carCodingOptionVehicleModelLine == 2) {
                                switch (n2) {
                                    case 0: {
                                        n4 = 5;
                                        break block16;
                                    }
                                    case 1: {
                                        n4 = 4;
                                        break block16;
                                    }
                                    case 2: {
                                        n4 = 1;
                                        break block16;
                                    }
                                    case 3: {
                                        n4 = 2;
                                        break block16;
                                    }
                                    case 4: {
                                        n4 = 3;
                                        break block16;
                                    }
                                }
                                break;
                            }
                            switch (n2) {
                                case 0: {
                                    n4 = 4;
                                    break block16;
                                }
                                case 1: {
                                    n4 = 1;
                                    break block16;
                                }
                                case 2: {
                                    if (this.dsiAirSuspensionModel == 1) {
                                        n4 = 6;
                                        break block16;
                                    }
                                    n4 = 2;
                                    break block16;
                                }
                                case 3: {
                                    if (this.dsiAirSuspensionModel == 1) {
                                        n4 = 7;
                                        break block16;
                                    }
                                    n4 = 3;
                                    break block16;
                                }
                            }
                            break;
                        }
                        case 1: {
                            switch (n2) {
                                case 0: {
                                    n4 = 8;
                                    break block16;
                                }
                                case 1: {
                                    n4 = 9;
                                    break block16;
                                }
                                case 2: {
                                    n4 = 10;
                                    break block16;
                                }
                            }
                            break;
                        }
                        default:
                    }
                    if (n4 != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, 393715, (long)n4);
                        this.carMenus.dsiCarSuspensionControl.setAirSuspensionProfile(n4);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carMainAirSuspensionChoice.setValue(n2);
                    }
                    break;
                }
                case 60148: {
                    this.carMenus.lcDSISuspension.log(1000000, 393716, n2 == 0 ? false : true);
                    this.carMenus.dsiCarSuspensionControl.setAirsuspensionCarJackMode(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSetupMenuCarjackChoice.setValue(n2);
                    }
                    break;
                }
                case 4: {
                    this.carMenus.lcDSISuspension.log(1000000, 393717, n2 == 0 ? false : true);
                    this.carMenus.dsiCarSuspensionControl.setAirsuspensionTrailerMode(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        Framework.getSysApp().getModelBank().carSetupMenuTrailerChoice.setValue(n2);
                    }
                    break;
                }
                case 60191: 
                case 60193: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, 393718, (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaDriveConcept(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaEngineChoice.setValue(n2);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaDriveChoice.setValue(n2);
                    }
                    break;
                }
                case 60186: 
                case 60198: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, 393719, (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaSteering(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaSteeringChoice.setValue(n2);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaAdSteeringChoice.setValue(n2);
                    }
                    break;
                }
                case 60189: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, 393720, (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaSuspensionControl(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaDampingChoice.setValue(n2);
                    }
                    break;
                }
                case 60196: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, 393721, (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaQuattroSport(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaSportDiffChoice.setValue(n2);
                    }
                    break;
                }
                case 60389: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor: dsiCarSuspensionControl.setCharismaACC %1", (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaACC(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaAccChoice.setValue(n2);
                    }
                    break;
                }
                case 60391: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor: dsiCarSuspensionControl.setCharismaSound %1", (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaSound(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaSoundChoice.setValue(n2);
                    }
                    break;
                }
                case 60402: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor: dsiCarSuspensionControl.setCharismaActiveSeat %1", (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaActiveSeat(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaActiveSeatChoice.setValue(n2);
                    }
                    break;
                }
                case 60409: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor: dsiCarSuspensionControl.setCharismaBeltPretensioner %1", (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaBeltPretensioner(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaBeltPretensionerChoice.setValue(n2);
                    }
                    break;
                }
                case 60406: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor: dsiCarSuspensionControl.setCharismaAmbienceLight %1", (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaAmbienceLight(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaInteriorLightChoice.setValue(n2);
                    }
                    break;
                }
                case 60404: {
                    nc = this.index2charisma(n2);
                    if (nc != -1) {
                        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor: dsiCarSuspensionControl.setCharismaSteeringLight %1", (long)nc);
                        this.carMenus.dsiCarSuspensionControl.setCharismaSteeringLight(nc);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemCharismaSteeringLightChoice.setValue(n2);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393722, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393723, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393723, (Throwable)dSINonFatalException);
        }
    }

    private int index2charisma(int n) {
        switch (n) {
            case 0: {
                return 3;
            }
            case 1: {
                return 2;
            }
            case 2: {
                return 1;
            }
        }
        return -1;
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
        if (this.carMenus.dsiCarSuspensionControl == null) {
            this.carMenus.logChannel.log(10000, 393724, (long)n);
            return;
        }
        if (n == 60347) {
            try {
                this.carMenus.lcDSISuspension.log(1000000, 393725);
                this.carMenus.dsiCarSuspensionControl.setAirsuspensionLoadingMode(true);
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log(10000, 393726, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log(10000, 393726, (Throwable)dSINonFatalException);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void decrement(int n, int n2) {
        if (this.carMenus.dsiCarSuspensionControl == null) {
            this.carMenus.logChannel.log(10000, 393727, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393728, (long)n, (long)n2);
    }

    public void increment(int n, int n2) {
        if (this.carMenus.dsiCarSuspensionControl == null) {
            this.carMenus.logChannel.log(10000, 393729, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393730, (long)n, (long)n2);
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateCharismaCapabilities(CharismaCapabilities charismaCapabilities, int n) {
        this.carMenus.lcDSISuspension.log(1000000, 393731, (Object)charismaCapabilities, (long)n);
        if (n != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        this.lastCharismaCapabilities = charismaCapabilities;
        this.updateCharismaMenuEntryStates();
    }

    private void updateCharismaMenuEntryStates() {
        if (this.lastCharismaCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaEngineAvailableChoice, this.lastCharismaCapabilities.getDriveConcept());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaSteeringAvailableChoice, this.lastCharismaCapabilities.getSteering());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaDampingAvailableChoice, this.lastCharismaCapabilities.getSuspensionControl());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaSportDiffAvailableChoice, this.lastCharismaCapabilities.getQuattroSport());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaAccAvailableChoice, this.lastCharismaCapabilities.getACC());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaSoundAvailableChoice, this.lastCharismaCapabilities.getSound());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaDriveAvailableChoice, this.lastCharismaCapabilities.getAutomaticGear());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaAdSteeringAvailableChoice, this.lastCharismaCapabilities.getDynamicSteering());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaActiveSeatAvailableChoice, this.lastCharismaCapabilities.getActiveSeat());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaBeltPretensionerAvailableChoice, this.lastCharismaCapabilities.getBeltPretensioner());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaInteriorLightAvailableChoice, this.lastCharismaCapabilities.getAmbienceLight());
        this.setCapabilityState(this.carMenus.modelBank.carSystemCharismaSteeringLightAvailableChoice, this.lastCharismaCapabilities.getSteeringLight());
        int[] nArray = new int[]{this.lastCharismaCapabilities.getAutomaticGear(), this.lastCharismaCapabilities.getDriveConcept(), this.lastCharismaCapabilities.getSteering(), this.lastCharismaCapabilities.getDynamicSteering(), this.lastCharismaCapabilities.getSuspensionControl(), this.lastCharismaCapabilities.getQuattroSport(), this.lastCharismaCapabilities.getACC(), this.lastCharismaCapabilities.getSound()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableAudiDriveSelectChoice, nArray, availableConstants, this.carMenus.carViewOptionCharisma);
    }

    public void updateCharismaDriveConcept(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, 393732, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, 393733);
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393734, (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaEngineChoice.setValue(n3);
        this.carMenus.modelBank.carSystemCharismaDriveChoice.setValue(n3);
    }

    public void updateCharismaSteering(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, 393735, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, 393736);
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393737, (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaSteeringChoice.setValue(n3);
        this.carMenus.modelBank.carSystemCharismaAdSteeringChoice.setValue(n3);
    }

    public void updateCharismaSuspensionControl(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, 393738, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, 393739);
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393740, (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaDampingChoice.setValue(n3);
    }

    public void updateCharismaQuattroSport(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, 393741, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, 393742);
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393743, (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaSportDiffChoice.setValue(n3);
    }

    public void updateCharismaActiveProfile(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, 393744, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        if (n != 4) {
            this.carMenus.modelBank.carDriveSelectToggleChoice.setValue(this.carMenus.modelBank.carDriveSelectToggleChoice.getValue() ^ 1);
        }
    }

    public void updateAirSuspensionCapabilities(AirSuspensionCapabilities airSuspensionCapabilities, int n) {
        this.carMenus.lcDSISuspension.log(1000000, 393745, (Object)airSuspensionCapabilities, (long)n);
        if (n != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        this.dsiAirSuspensionDevice = airSuspensionCapabilities.getDeviceInfo();
        int n2 = 0;
        boolean bl5;
        boolean bl4;
        boolean bl3;
        boolean bl2;
        boolean bl;
        this.dsiAirSuspensionModel = airSuspensionCapabilities.getModelInfo();
        switch (this.dsiAirSuspensionModel) {
            case 0: {
                this.airSusp5Step = false;
                break;
            }
            case 1: {
                this.airSusp5Step = false;
                n2 = 1;
                break;
            }
            case 2: {
                this.airSusp5Step = true;
                break;
            }
            case 3: {
                this.airSusp5Step = true;
                break;
            }
            default:
        }
        this.carMenus.modelBank.carMainAirSuspensionD3C6TypeChoice.setValue(n2);
        if (n2 != this.carMainAirSuspensionD3C6TypeChoiceValuelastMode) {
            this.carMenus.lcDSISuspension.log(1000000, 393746, (long)n2);
            CarStorage.storeLastAirSuspensionMode(n2);
        }
        switch (this.dsiAirSuspensionDevice) {
            case 0: {
                if (!this.airSusp5Step) {
                    bl5 = airSuspensionCapabilities.getProfileHighMode1() == 2;
                    bl4 = airSuspensionCapabilities.getProfileComfortMode() == 2;
                    if (this.dsiAirSuspensionModel == 1) {
                        bl3 = airSuspensionCapabilities.getProfileSportMode1() == 2;
                        bl2 = airSuspensionCapabilities.getProfileSportMode2() == 2;
                    } else {
                        bl3 = airSuspensionCapabilities.getProfileAutomaticMode() == 2;
                        bl2 = airSuspensionCapabilities.getProfileDynamicMode() == 2;
                    }
                    bl = false;
                    break;
                }
                bl5 = airSuspensionCapabilities.getProfileHighMode2() == 2;
                bl4 = airSuspensionCapabilities.getProfileHighMode1() == 2;
                bl3 = airSuspensionCapabilities.getProfileComfortMode() == 2;
                bl2 = airSuspensionCapabilities.getProfileAutomaticMode() == 2;
                bl = airSuspensionCapabilities.getProfileDynamicMode() == 2;
                break;
            }
            case 1: {
                bl5 = airSuspensionCapabilities.getProfileDRC1() == 2;
                bl4 = airSuspensionCapabilities.getProfileDRC2() == 2;
                bl3 = airSuspensionCapabilities.getProfileDRC3() == 2;
                bl2 = false;
                bl = false;
                break;
            }
            default: {
                bl5 = false;
                bl4 = false;
                bl3 = false;
                bl2 = false;
                bl = false;
            }
        }
        int n3 = (bl5 ? 1 : 0) | (bl4 ? 2 : 0) | (bl3 ? 4 : 0) | (bl2 ? 8 : 0) | (this.airSusp5Step ? (bl ? 16 : 0) : 0);
        this.carMenus.modelBank.carMainAirSuspensionChoice.setStatus(n3);
        this.setCapabilityState(this.carMenus.modelBank.carSetupMenuCarJackAvailableChoice, airSuspensionCapabilities.getCarJackMode());
        this.setCapabilityState(this.carMenus.modelBank.carSetupMenuTrailerAvailableChoice, airSuspensionCapabilities.getTrailermode());
        this.setCapabilityState(this.carMenus.modelBank.carSetupMenuLoadingAvailableChoice, airSuspensionCapabilities.getLoadingMode());
    }

    public void updateAirSuspensionActiveProfile(int n, int n2) {
        int n3 = 0;
        this.carMenus.lcDSISuspension.log(1000000, 393747, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        block0 : switch (this.dsiAirSuspensionDevice) {
            case 0: {
                if (this.airSusp5Step) {
                    switch (n) {
                        case 0: 
                        case 5: {
                            n3 = 0;
                            break block0;
                        }
                        case 4: {
                            n3 = 1;
                            break block0;
                        }
                        case 1: {
                            n3 = 2;
                            break block0;
                        }
                        case 2: {
                            n3 = 3;
                            break block0;
                        }
                        case 3: {
                            n3 = 4;
                            break block0;
                        }
                    }
                    this.carMenus.logChannel.log(10000, 393748, (long)n);
                    n3 = 0;
                    break;
                }
                switch (n) {
                    case 0: 
                    case 4: {
                        n3 = 0;
                        break block0;
                    }
                    case 1: {
                        n3 = 1;
                        break block0;
                    }
                    case 2: 
                    case 6: {
                        n3 = 2;
                        break block0;
                    }
                    case 3: 
                    case 7: {
                        n3 = 3;
                        break block0;
                    }
                }
                this.carMenus.logChannel.log(10000, 393748, (long)n);
                n3 = 0;
                break;
            }
            case 1: {
                switch (n) {
                    case 0: 
                    case 8: {
                        n3 = 0;
                        break block0;
                    }
                    case 9: {
                        n3 = 1;
                        break block0;
                    }
                    case 10: {
                        n3 = 2;
                        break block0;
                    }
                }
                this.carMenus.logChannel.log(10000, 393749, (long)n);
                n3 = 0;
                break;
            }
            default: {
                this.carMenus.lcDSISuspension.log(1000000, 393750);
            }
        }
        this.carMenus.modelBank.carMainAirSuspensionChoice.setValue(n3);
    }

    public void updateAirSuspensionActualNiveau(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, 393751, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carMainAirSuspensionCurrentNiveauChoice.setValue(n);
        this.savedAirSuspensionCurrentNiveau = n;
    }

    public void updateAirSuspensionTargetNiveau(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, 393752, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carMainAirSuspensionTargetNiveauChoice.setValue(n);
        this.savedAirSuspensionTargetNiveau = n;
    }

    public void updateAirSuspensionLiftVehicle(boolean bl, int n) {
        this.carMenus.lcDSISuspension.log(1000000, 393753, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.airSuspensionUpChoice.setValue(bl ? 1 : 0);
    }

    public void updateAirSuspensionSinkVehicle(boolean bl, int n) {
        this.carMenus.lcDSISuspension.log(1000000, 393754, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.airSuspensionDownChoice.setValue(bl ? 1 : 0);
    }

    public void updateAirSuspensionLoadingMode(boolean bl, int n) {
        this.carMenus.lcDSISuspension.log(1000000, 393755, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        this.airSuspensionLoadingMode = bl;
        if (this.carMenus.carCodingOptionVehicleModelLine == 2) {
            if (bl) {
                this.carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(6);
                this.savedAirSuspensionCurrentNiveau = this.carMenus.modelBank.carMainAirSuspensionCurrentNiveauChoice.getValue();
                this.savedAirSuspensionTargetNiveau = this.carMenus.modelBank.carMainAirSuspensionTargetNiveauChoice.getValue();
                this.carMenus.modelBank.carMainAirSuspensionCurrentNiveauChoice.setValue(0);
                this.carMenus.modelBank.carMainAirSuspensionTargetNiveauChoice.setValue(0);
            } else {
                this.carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(5);
                this.carMenus.modelBank.carMainAirSuspensionCurrentNiveauChoice.setValue(this.savedAirSuspensionCurrentNiveau);
                this.carMenus.modelBank.carMainAirSuspensionTargetNiveauChoice.setValue(this.savedAirSuspensionTargetNiveau);
            }
        } else {
            this.carMenus.lcDSISuspension.log(1000000, 393756);
        }
    }

    public void updateAirSuspensionTrailerMode(boolean bl, int n) {
        this.carMenus.lcDSISuspension.log(1000000, 393757, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        Framework.getSysApp().getModelBank().carSetupMenuTrailerChoice.setValue(bl ? 1 : 0);
        if (this.carMenus.carCodingOptionVehicleModelLine == 2) {
            if (bl && this.carMenus.modelBank.carSetupMenuTrailerAvailableChoice.getValue() == 1) {
                this.carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(7);
            } else if (this.airSuspensionLoadingMode) {
                this.carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(6);
            } else {
                this.carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(5);
            }
        } else if (this.carMenus.carCodingOptionVehicleModelLine == 1 && this.carMenus.carCodingOptionVehicleDerivat == 5) {
            if (bl && this.carMenus.modelBank.carSetupMenuTrailerAvailableChoice.getValue() == 1) {
                this.carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(4);
            } else {
                this.carMenus.modelBank.carAirSuspensionCarModelChoice.setValue(3);
            }
        } else {
            this.carMenus.lcDSISuspension.log(1000000, 393758);
        }
    }

    public void updateAirSuspensionCarJackMode(boolean bl, int n) {
        this.carMenus.lcDSISuspension.log(1000000, 393759, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSetupMenuCarjackChoice.setValue(bl ? 1 : 0);
    }

    void updateMenuEntryStates() {
        this.carMenus.logChannel.log(1000000, 393760);
        this.updateCharismaMenuEntryStates();
    }

    public void updateCharismaACC(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaACC %1 %2", (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaACC: CHARISMAPROFILES_NONE --> ignored");
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, "ERR: SuspensionControlProcessor.updateCharismaACC: value invalid: %1", (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaAccChoice.setValue(n3);
    }

    public void updateCharismaSound(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaSound %1 %2", (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaSound: CHARISMAPROFILES_NONE --> ignored");
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, "ERR: SuspensionControlProcessor.updateCharismaSound: value invalid: %1", (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaSoundChoice.setValue(n3);
    }

    public void updateCharismaActiveSeat(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaActiveSeat %1 %2", (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaActiveSeat: CHARISMAPROFILES_NONE --> ignored");
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, "ERR: SuspensionControlProcessor.updateCharismaActiveSeat: value invalid: %1", (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaActiveSeatChoice.setValue(n3);
    }

    public void updateCharismaBeltPretensioner(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaBeltPretensioner %1 %2", (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaBeltPretensioner: CHARISMAPROFILES_NONE --> ignored");
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, "ERR: SuspensionControlProcessor.updateCharismaBeltPretensioner: value invalid: %1", (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaBeltPretensionerChoice.setValue(n3);
    }

    public void updateCharismaAmbienceLight(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaAmbienceLight %1 %2", (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaAmbienceLight: CHARISMAPROFILES_NONE --> ignored");
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, "ERR: SuspensionControlProcessor.updateCharismaAmbienceLight: value invalid: %1", (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaInteriorLightChoice.setValue(n3);
    }

    public void updateCharismaSteeringLight(int n, int n2) {
        this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaSteeringLight %1 %2", (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSISuspension.log(1000000, 393301);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 2;
                break;
            }
            case 0: {
                this.carMenus.lcDSISuspension.log(1000000, "SuspensionControlProcessor.updateCharismaSteeringLight: CHARISMAPROFILES_NONE --> ignored");
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, "ERR: SuspensionControlProcessor.updateCharismaSteeringLight: value invalid: %1", (long)n);
                n3 = 0;
            }
        }
        this.carMenus.modelBank.carSystemCharismaSteeringLightChoice.setValue(n3);
    }
}

