/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.car.app.CarMenus;
import de.audi.tghu.car.app.RangeModelWatcherTimer;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carlight.DSICarLightListener;
import org.dsi.ifc.carlight.ExtLightCapabilities;
import org.dsi.ifc.carlight.IntLightCapabilities;

public class LightProcessor
implements ChoiceListener,
RangeListener,
DSICarLightListener {
    private static final boolean DEBUG = false;
    static boolean SIMULATION = true;
    private static final int CABINLIGHT_D3 = 0;
    private static final int CABINLIGHT_SINGLE = 1;
    private static final int DEFAULT_CABINLIGHT = 0;
    CarMenus carMenus;
    short[] attributes = new short[]{10, 11, 15, 14, 12, 13, 16, 1, 2, 8, 9, 5, 6, 7, 4, 3};
    private RangeModelWatcherTimer rangeModelWatcherTimer = new RangeModelWatcherTimer();
    private LabelModelWatcherTimer labelModelWatcherTimer = new LabelModelWatcherTimer();
    private static int[] availableConstants = new int[]{0, 1, 2};
    private IntLightCapabilities lastIntLightCapabilities = new IntLightCapabilities(1, 1, 1, 1, 1, 1, 1, 1);
    private ExtLightCapabilities lastExtLightCapabilities = new ExtLightCapabilities(1, 1, 1, 1, 1, 1);

    public LightProcessor(CarMenus carMenus) {
        this.carMenus = carMenus;
        this.createLightListener();
        carMenus.modelBank.carSystemExtlightSelDayDrivingLightChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemExtlightSelLeavingHomeChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemExtlightSelLongDistanceLightChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemExtlightSelComingHomeRange.setLimits(0, 6, 1);
        carMenus.modelBank.carSystemExtlightSelComingHomeRange.setRangeListener(this);
        carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel.setText("");
        carMenus.modelBank.carSystemExtlightSelTouristLightChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemExtlightSelSwitchOnTimeChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemExtLightComingHomeAvailailableChoice.setValue(1);
        carMenus.modelBank.carSystemExtLightLeavingHomeAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemExtLightSwitchOnTimeAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemExtLightLongDistanceLightAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemExtLightDayDrivingLightAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemExtLightTouristLightAvailableChoice.setValue(1);
        carMenus.modelBank.carCabinLightC6Range.setLimits(0, 20, 1);
        carMenus.modelBank.carCabinLightC6Range.setRangeListener(this);
        carMenus.modelBank.carCabinLightAdditional1Range.setLimits(0, 20, 1);
        carMenus.modelBank.carCabinLightAdditional1Range.setRangeListener(this);
        carMenus.modelBank.carCabinLightAdditional2Range.setLimits(0, 20, 1);
        carMenus.modelBank.carCabinLightAdditional2Range.setRangeListener(this);
        carMenus.modelBank.carCabinLightCityRange.setLimits(0, 20, 1);
        carMenus.modelBank.carCabinLightCityRange.setRangeListener(this);
        carMenus.modelBank.carCabinLightCockpitRange.setLimits(0, 20, 1);
        carMenus.modelBank.carCabinLightCockpitRange.setRangeListener(this);
        carMenus.modelBank.carCabinLightFondRange.setLimits(0, 20, 1);
        carMenus.modelBank.carCabinLightFondRange.setRangeListener(this);
        carMenus.modelBank.carCabinLightHighwayRange.setLimits(0, 20, 1);
        carMenus.modelBank.carCabinLightHighwayRange.setRangeListener(this);
        carMenus.modelBank.carCabinLightOffButton.setButtonListener(this);
        carMenus.modelBank.carSystemMainAmbLightsButton.setButtonListener(this);
        carMenus.modelBank.carSystemCabinlightTypeChoice.setValue(0);
        carMenus.modelBank.carSystemCabLightHighwayAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCabLightCityAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCabLightCockpitAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCabLightFondAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCabLightAdditional1AvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCabLightAdditional2AvailableChoice.setValue(1);
        carMenus.modelBank.carSystemCabLightOffAvailableChoice.setValue(1);
    }

    void createLightListener() {
        if (this.carMenus.dsiCarLight != null) {
            try {
                this.carMenus.lcDSILight.log(1000000, 393761, (Object)this.attributes);
                this.carMenus.dsiCarLight.setNotification(this.attributes, (DSIListener)this);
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

    public void itemSelected(int n, int n2, int n3) {
        if (this.carMenus.dsiCarLight == null) {
            this.carMenus.logChannel.log(10000, 393762, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393763, (long)n, (long)n2);
        try {
            switch (n) {
                case 60211: {
                    this.carMenus.lcDSILight.log(1000000, 393764, n2 == 0 ? false : true);
                    this.carMenus.dsiCarLight.switchExtLightLeavingHome(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtlightSelLeavingHomeChoice.setValue(n2);
                    }
                    break;
                }
                case 60210: {
                    this.carMenus.lcDSILight.log(1000000, 393765, n2 == 0 ? false : true);
                    this.carMenus.dsiCarLight.switchExtLightDayLight(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtlightSelDayDrivingLightChoice.setValue(n2);
                    }
                    break;
                }
                case 60212: {
                    this.carMenus.lcDSILight.log(1000000, 393766, n2 == 0 ? false : true);
                    this.carMenus.dsiCarLight.switchExtLightFullBeam(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtlightSelLongDistanceLightChoice.setValue(n2);
                    }
                    break;
                }
                case 60214: {
                    this.carMenus.lcDSILight.log(1000000, 393767, n2 == 0 ? false : true);
                    this.carMenus.dsiCarLight.switchExtLightTouristLight(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtlightSelTouristLightChoice.setValue(n2);
                    }
                    break;
                }
                case 60213: {
                    switch (n2) {
                        case 0: {
                            this.carMenus.lcDSILight.log(1000000, 393768);
                            this.carMenus.dsiCarLight.setExtLightSwitchOnSensitivity(0);
                            break;
                        }
                        case 1: {
                            this.carMenus.lcDSILight.log(1000000, 393769);
                            this.carMenus.dsiCarLight.setExtLightSwitchOnSensitivity(1);
                            break;
                        }
                        case 2: {
                            this.carMenus.lcDSILight.log(1000000, 393770);
                            this.carMenus.dsiCarLight.setExtLightSwitchOnSensitivity(2);
                            break;
                        }
                        default:
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtlightSelSwitchOnTimeChoice.setValue(n2);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393771, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393772, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393772, (Throwable)dSINonFatalException);
        }
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
        if (this.carMenus.dsiCarLight == null) {
            this.carMenus.logChannel.log(10000, 393773, (long)n);
            return;
        }
        int n2 = -1;
        switch (n) {
            case 60077: {
                this.carMenus.modelBank.carCabinLightAdditional1Range.fireEvent(0);
                n2 = 6;
                this.carMenus.modelBank.carCabinLightSelectionChoice.setValue(5);
                break;
            }
            case 60078: {
                this.carMenus.modelBank.carCabinLightAdditional2Range.fireEvent(0);
                n2 = 7;
                this.carMenus.modelBank.carCabinLightSelectionChoice.setValue(6);
                break;
            }
            case 60080: {
                this.carMenus.modelBank.carCabinLightCityRange.fireEvent(0);
                n2 = 3;
                this.carMenus.modelBank.carCabinLightSelectionChoice.setValue(2);
                break;
            }
            case 60081: {
                this.carMenus.modelBank.carCabinLightCockpitRange.fireEvent(0);
                n2 = 4;
                this.carMenus.modelBank.carCabinLightSelectionChoice.setValue(3);
                break;
            }
            case 60082: {
                this.carMenus.modelBank.carCabinLightFondRange.fireEvent(0);
                n2 = 5;
                this.carMenus.modelBank.carCabinLightSelectionChoice.setValue(4);
                break;
            }
            case 60083: {
                this.carMenus.modelBank.carCabinLightHighwayRange.fireEvent(0);
                n2 = 2;
                this.carMenus.modelBank.carCabinLightSelectionChoice.setValue(1);
                break;
            }
            case 60084: {
                this.carMenus.modelBank.carCabinLightOffButton.fireEvent(0);
                n2 = 0;
                this.carMenus.modelBank.carCabinLightSelectionChoice.setValue(7);
                break;
            }
            case 60209: {
                this.carMenus.modelBank.carSystemExtlightSelComingHomeRange.fireEvent(0);
                break;
            }
            case 60258: {
                this.carMenus.modelBank.carSystemMainAmbLightsButton.fireEvent(0);
                if (this.carMenus.modelBank.carSystemCabinlightTypeChoice.getValue() == 1) {
                    n2 = 1;
                }
                break;
            }
            case 60079: {
                this.carMenus.modelBank.carCabinLightC6Range.fireEvent(0);
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393774, (long)n);
            }
        }
        if (n2 != -1) {
            try {
                this.carMenus.lcDSILight.log(1000000, 393775, (long)n2);
                this.carMenus.dsiCarLight.setIntLightActiveProfile(n2);
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log(10000, 393776, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log(10000, 393776, (Throwable)dSINonFatalException);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void decrement(int n, int n2) {
        if (this.carMenus.dsiCarLight == null) {
            this.carMenus.logChannel.log(10000, 393777, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393778, (long)n, (long)n2);
        int n3;
        try {
            switch (n) {
                case 60079: {
                    n3 = this.carMenus.modelBank.carCabinLightC6Range.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393779, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightStandard(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightC6Range.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightC6Range, n3);
                    break;
                }
                case 60077: {
                    n3 = this.carMenus.modelBank.carCabinLightAdditional1Range.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393780, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightAddon1(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightAdditional1Range.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightAdditional1Range, n3);
                    break;
                }
                case 60078: {
                    n3 = this.carMenus.modelBank.carCabinLightAdditional2Range.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393781, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightAddon2(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightAdditional2Range.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightAdditional2Range, n3);
                    break;
                }
                case 60080: {
                    n3 = this.carMenus.modelBank.carCabinLightCityRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393782, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightCity(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightCityRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightCityRange, n3);
                    break;
                }
                case 60081: {
                    n3 = this.carMenus.modelBank.carCabinLightCockpitRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393783, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightCockpit(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightCockpitRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightCockpitRange, n3);
                    break;
                }
                case 60082: {
                    n3 = this.carMenus.modelBank.carCabinLightFondRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393784, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightFond(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightFondRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightFondRange, n3);
                    break;
                }
                case 60083: {
                    n3 = this.carMenus.modelBank.carCabinLightHighwayRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393785, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightHighway(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightHighwayRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightHighwayRange, n3);
                    break;
                }
                case 60209: {
                    n3 = this.carMenus.modelBank.carSystemExtlightSelComingHomeRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393786, (long)(n3 * 10));
                    this.carMenus.dsiCarLight.setExtLightComingHome(n3 * 10);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtlightSelComingHomeRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemExtlightSelComingHomeRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel.setText(Integer.toString(n3 * 10) + " s");
                    }
                    if (n3 == 0) {
                        this.labelModelWatcherTimer.start(this.carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel, "");
                        break;
                    }
                    this.labelModelWatcherTimer.start(this.carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel, Integer.toString(n3 * 10) + " s");
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393787, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393788, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393788, (Throwable)dSINonFatalException);
        }
    }

    public void increment(int n, int n2) {
        if (this.carMenus.dsiCarLight == null) {
            this.carMenus.logChannel.log(10000, 393789, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393790, (long)n, (long)n2);
        int n3;
        try {
            switch (n) {
                case 60079: {
                    n3 = this.carMenus.modelBank.carCabinLightC6Range.getValue() + n2;
                    if (n3 > 20) {
                        n3 = 20;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393779, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightStandard(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightC6Range.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightC6Range, n3);
                    break;
                }
                case 60077: {
                    n3 = this.carMenus.modelBank.carCabinLightAdditional1Range.getValue() + n2;
                    if (n3 > 20) {
                        n3 = 20;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393780, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightAddon1(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightAdditional1Range.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightAdditional1Range, n3);
                    break;
                }
                case 60078: {
                    n3 = this.carMenus.modelBank.carCabinLightAdditional2Range.getValue() + n2;
                    if (n3 > 20) {
                        n3 = 20;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393781, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightAddon2(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightAdditional2Range.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightAdditional2Range, n3);
                    break;
                }
                case 60080: {
                    n3 = this.carMenus.modelBank.carCabinLightCityRange.getValue() + n2;
                    if (n3 > 20) {
                        n3 = 20;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393782, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightCity(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightCityRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightCityRange, n3);
                    break;
                }
                case 60081: {
                    n3 = this.carMenus.modelBank.carCabinLightCockpitRange.getValue() + n2;
                    if (n3 > 20) {
                        n3 = 20;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393783, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightCockpit(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightCockpitRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightCockpitRange, n3);
                    break;
                }
                case 60082: {
                    n3 = this.carMenus.modelBank.carCabinLightFondRange.getValue() + n2;
                    if (n3 > 20) {
                        n3 = 20;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393784, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightFond(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightFondRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightFondRange, n3);
                    break;
                }
                case 60083: {
                    n3 = this.carMenus.modelBank.carCabinLightHighwayRange.getValue() + n2;
                    if (n3 > 20) {
                        n3 = 20;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393785, (long)n3);
                    this.carMenus.dsiCarLight.setIntLightHighway(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carCabinLightHighwayRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carCabinLightHighwayRange, n3);
                    break;
                }
                case 60209: {
                    n3 = this.carMenus.modelBank.carSystemExtlightSelComingHomeRange.getValue() + n2;
                    if (n3 > 6) {
                        n3 = 6;
                    }
                    this.carMenus.lcDSILight.log(1000000, 393786, (long)(n3 * 10));
                    this.carMenus.dsiCarLight.setExtLightComingHome(n3 * 10);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtlightSelComingHomeRange.setValue(n3);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemExtlightSelComingHomeRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel.setText(Integer.toString(n3 * 10) + " s");
                    }
                    if (n3 == 0) {
                        this.labelModelWatcherTimer.start(this.carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel, "");
                        break;
                    }
                    this.labelModelWatcherTimer.start(this.carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel, Integer.toString(n3 * 10) + " s");
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393791, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393792, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393792, (Throwable)dSINonFatalException);
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateATTR_INTLIGHT_CAPABILITIES(IntLightCapabilities intLightCapabilities, int n) {
        this.carMenus.lcDSILight.log(1000000, 393793, (Object)intLightCapabilities, (long)n);
        if (n != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.lastIntLightCapabilities = intLightCapabilities;
        this.updateIntLightMenuEntryStates();
    }

    private void updateIntLightMenuEntryStates() {
        if (this.lastIntLightCapabilities == null) {
            return;
        }
        if (this.lastIntLightCapabilities.getCabinLightStandard() == 2 || this.lastIntLightCapabilities.getCabinLightStandard() == 1) {
            this.carMenus.modelBank.carSystemCabinlightTypeChoice.setValue(1);
            int[] nArray = new int[]{this.lastIntLightCapabilities.getCabinLightStandard()};
            CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableAmbLightsChoice, nArray, availableConstants, this.carMenus.carViewOptionIntLight);
        } else {
            this.carMenus.modelBank.carSystemCabinlightTypeChoice.setValue(0);
            this.setCapabilityState(this.carMenus.modelBank.carSystemCabLightHighwayAvailableChoice, this.lastIntLightCapabilities.getCabinLightHighway());
            this.setCapabilityState(this.carMenus.modelBank.carSystemCabLightCityAvailableChoice, this.lastIntLightCapabilities.getCabinLightCity());
            this.setCapabilityState(this.carMenus.modelBank.carSystemCabLightCockpitAvailableChoice, this.lastIntLightCapabilities.getCabinLightCockpit());
            this.setCapabilityState(this.carMenus.modelBank.carSystemCabLightFondAvailableChoice, this.lastIntLightCapabilities.getCabinLightFond());
            this.setCapabilityState(this.carMenus.modelBank.carSystemCabLightAdditional1AvailableChoice, this.lastIntLightCapabilities.getCabinLightAddOn1());
            this.setCapabilityState(this.carMenus.modelBank.carSystemCabLightAdditional2AvailableChoice, this.lastIntLightCapabilities.getCabinLightAddOn2());
            this.setCapabilityState(this.carMenus.modelBank.carSystemCabLightOffAvailableChoice, this.lastIntLightCapabilities.getCabinLightOFF());
            int[] nArray = new int[]{this.lastIntLightCapabilities.getCabinLightHighway(), this.lastIntLightCapabilities.getCabinLightCity(), this.lastIntLightCapabilities.getCabinLightCockpit(), this.lastIntLightCapabilities.getCabinLightFond(), this.lastIntLightCapabilities.getCabinLightAddOn1(), this.lastIntLightCapabilities.getCabinLightAddOn2(), this.lastIntLightCapabilities.getCabinLightOFF()};
            CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableAmbLightsChoice, nArray, availableConstants, this.carMenus.carViewOptionIntLight);
        }
    }

    public void updateATTR_INTLIGHT_ACTIVE_PROFILE(int n, int n2) {
        this.carMenus.lcDSILight.log(1000000, 393794, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        int n3 = -1;
        switch (n) {
            case 2: {
                n3 = 0;
                break;
            }
            case 3: {
                n3 = 1;
                break;
            }
            case 4: {
                n3 = 2;
                break;
            }
            case 5: {
                n3 = 3;
                break;
            }
            case 6: {
                n3 = 4;
                break;
            }
            case 7: {
                n3 = 5;
                break;
            }
            case 0: {
                n3 = 6;
                break;
            }
            default:
        }
        if (n3 != -1) {
            this.carMenus.modelBank.carCabinLightSelectionChoice.setValue(n3 + 1);
        }
    }

    public void updateATTR_INTLIGHT_STANDARD(int n, int n2) {
        this.carMenus.lcDSILight.log(1000000, 393795, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carCabinLightC6Range, n);
    }

    public void updateATTR_INTLIGHT_HIGHWAY(int n, int n2) {
        this.carMenus.lcDSILight.log(10000000, 393796, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carCabinLightHighwayRange, n);
    }

    public void updateATTR_INTLIGHT_CITY(int n, int n2) {
        this.carMenus.lcDSILight.log(10000000, 393797, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carCabinLightCityRange, n);
    }

    public void updateATTR_INTLIGHT_COCKPIT(int n, int n2) {
        this.carMenus.lcDSILight.log(10000000, 393798, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carCabinLightCockpitRange, n);
    }

    public void updateATTR_INTLIGHT_FOND(int n, int n2) {
        this.carMenus.lcDSILight.log(10000000, 393799, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carCabinLightFondRange, n);
    }

    public void updateATTR_INTLIGHT_ADDON1(int n, int n2) {
        this.carMenus.lcDSILight.log(10000000, 393800, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carCabinLightAdditional1Range, n);
    }

    public void updateATTR_INTLIGHT_ADDON2(int n, int n2) {
        this.carMenus.lcDSILight.log(10000000, 393801, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carCabinLightAdditional2Range, n);
    }

    public void updateATTR_EXTLIGHT_CAPABILITIES(ExtLightCapabilities extLightCapabilities, int n) {
        this.carMenus.lcDSILight.log(1000000, 393802, (Object)extLightCapabilities, (long)n);
        if (n != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.lastExtLightCapabilities = extLightCapabilities;
        this.updateExtLightMenuEntryStates();
    }

    private void updateExtLightMenuEntryStates() {
        if (this.lastExtLightCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemExtLightComingHomeAvailailableChoice, this.lastExtLightCapabilities.getComingHome());
        this.setCapabilityState(this.carMenus.modelBank.carSystemExtLightLeavingHomeAvailableChoice, this.lastExtLightCapabilities.getLeavingHome());
        this.setCapabilityState(this.carMenus.modelBank.carSystemExtLightSwitchOnTimeAvailableChoice, this.lastExtLightCapabilities.getSwitchOnSensitivity());
        this.setCapabilityState(this.carMenus.modelBank.carSystemExtLightLongDistanceLightAvailableChoice, this.lastExtLightCapabilities.getFullBeam());
        this.setCapabilityState(this.carMenus.modelBank.carSystemExtLightDayDrivingLightAvailableChoice, this.lastExtLightCapabilities.getDayLight());
        this.setCapabilityState(this.carMenus.modelBank.carSystemExtLightTouristLightAvailableChoice, this.lastExtLightCapabilities.getTouristLight());
        int[] nArray = new int[]{this.lastExtLightCapabilities.getComingHome(), this.lastExtLightCapabilities.getLeavingHome(), this.lastExtLightCapabilities.getSwitchOnSensitivity(), this.lastExtLightCapabilities.getFullBeam(), this.lastExtLightCapabilities.getDayLight(), this.lastExtLightCapabilities.getTouristLight()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableExtLightChoice, nArray, availableConstants, this.carMenus.carViewOptionExtLight);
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

    public void updateATTR_EXTLIGHT_COMING_HOME(int n, int n2) {
        this.carMenus.lcDSILight.log(10000000, 393803, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        if (n < 0) {
            n = 0;
        }
        if (n > 60) {
            n = 60;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carSystemExtlightSelComingHomeRange, n / 10);
        if (n == 0) {
            this.labelModelWatcherTimer.updateWatchedLabelModel(this.carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel, "");
        } else {
            this.labelModelWatcherTimer.updateWatchedLabelModel(this.carMenus.modelBank.carSystemExtLightcomingHomeTimeLabel, Integer.toString(n) + " s");
        }
    }

    public void updateATTR_EXTLIGHT_LEAVING_HOME(boolean bl, int n) {
        this.carMenus.lcDSILight.log(10000000, 393804, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemExtlightSelLeavingHomeChoice.setValue(bl ? 1 : 0);
    }

    public void updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY(int n, int n2) {
        int n3 = 0;
        this.carMenus.lcDSILight.log(10000000, 393805, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                n3 = 0;
                break;
            }
            case 1: {
                n3 = 1;
                break;
            }
            case 2: {
                n3 = 2;
                break;
            }
            default: {
                this.carMenus.lcDSILight.log(10000, 393806, (long)n);
                n3 = 1;
            }
        }
        this.carMenus.modelBank.carSystemExtlightSelSwitchOnTimeChoice.setValue(n3);
    }

    public void updateATTR_EXTLIGHT_FULL_BEAM(boolean bl, int n) {
        this.carMenus.lcDSILight.log(10000000, 393807, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemExtlightSelLongDistanceLightChoice.setValue(bl ? 1 : 0);
    }

    public void updateATTR_EXTLIGHT_DAYLIGHT(boolean bl, int n) {
        this.carMenus.lcDSILight.log(10000000, 393808, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemExtlightSelDayDrivingLightChoice.setValue(bl ? 1 : 0);
    }

    public void updateATTR_EXTLIGHT_TOURIST_LIGHT(boolean bl, int n) {
        this.carMenus.lcDSILight.log(1000000, 393809, bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSILight.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemExtlightSelTouristLightChoice.setValue(bl ? 1 : 0);
    }

    public void setIntLightStandard(int n) {
        this.carMenus.lcDSILight.log(1000000, 393810, (long)n);
    }

    void updateMenuEntryStates() {
        this.carMenus.logChannel.log(1000000, 393811);
        this.updateIntLightMenuEntryStates();
        this.updateExtLightMenuEntryStates();
    }

    private static class LabelModelWatcherTimer
    implements TimerListener {
        private LabelModelApp watchedLabelModel;
        private String lastValidValue;
        private Timer timer = null;

        private LabelModelWatcherTimer() {
            this.timer = new Timer("LabelModelWatcher", 1000L, true, this);
        }

        synchronized void start(LabelModelApp labelModelApp, String string) {
            if (this.watchedLabelModel != labelModelApp) {
                this.watchedLabelModel = labelModelApp;
                this.lastValidValue = labelModelApp.getText();
            }
            labelModelApp.setText(string);
            this.timer.restart();
        }

        synchronized void updateWatchedLabelModel(LabelModelApp labelModelApp, String string) {
            if (this.watchedLabelModel == labelModelApp) {
                this.lastValidValue = string;
            } else {
                labelModelApp.setText(string);
            }
        }

        public void cancelTimer(Timer timer) {
        }

        public synchronized void fireTimer(Timer timer) {
            this.watchedLabelModel.setText(this.lastValidValue);
            this.watchedLabelModel = null;
        }
    }
}

