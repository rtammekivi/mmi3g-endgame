/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.car.app.CarMenus;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carcomfort.DSICarComfortListener;
import org.dsi.ifc.carcomfort.DoorLockingCapabilities;
import org.dsi.ifc.carcomfort.DoorLockingComfort;
import org.dsi.ifc.carcomfort.DoorLockingFunctionality;
import org.dsi.ifc.carcomfort.RDKCapabilities;
import org.dsi.ifc.carcomfort.RDKCurrentPressures;
import org.dsi.ifc.carcomfort.RDKCurrentTemperatures;
import org.dsi.ifc.carcomfort.RDKSensorStatus;
import org.dsi.ifc.carcomfort.RDKTargetPressures;
import org.dsi.ifc.carcomfort.RDKTireStatus;
import org.dsi.ifc.carcomfort.SeatMemory;
import org.dsi.ifc.carcomfort.SeatmemoryCapabilities;
import org.dsi.ifc.carcomfort.WiperCapabilities;

public class ComfortProcessor
implements ChoiceListener,
RangeListener,
DSICarComfortListener,
SpeedThresholdListener {
    static boolean SIMULATION = true;
    private static final int STATE_GREEN = 0;
    private static final int STATE_YELLOW = 1;
    private static final int STATE_RED = 2;
    private static final int STATE_NONE = 3;
    private static final int LIST_ROWS = 15;
    private static final int PRESSURE_UNIT_INDEX_15 = 15;
    private static final int TEMPERATURE_UNIT_INDEX_15 = 16;
    private static final int TIRE_NUMBER_INDEX_15 = 17;
    CarMenus carMenus;
    short[] attributes = new short[]{26, 22, 30, 27, 25, 28, 24, 29, 23, 16, 18, 15, 20, 21, 17, 19, 14, 1, 7, 8, 9, 13, 3, 4, 5, 6, 12, 2, 10, 11, 31, 32};
    private static int[] availableConstants = new int[]{0, 1, 2};
    boolean lhdVehicle = true;
    private boolean seatMoving;
    private int lastServicePositionCapability = 1;
    private boolean isB8Q5;
    protected Timer seatStopperTimer;
    protected String seatStopperTimerName = "seatStopperTimerName";
    private SeatmemoryCapabilities lastSeatMemoryCapabilities = new SeatmemoryCapabilities(1, 1, 1, 1, 1, 1, 1, 1);
    private int stateFR;
    private int stateFL;
    private int stateRR;
    private int stateRL;
    private int state5;
    private DoorLockingCapabilities lastDoorLockingCapabilities = new DoorLockingCapabilities(0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
    private RDKCapabilities lastRDKCapabilities = new RDKCapabilities(0, 1, 1, 1, 0, null);
    private WiperCapabilities lastWiperCapabilities = new WiperCapabilities(1, 0, 0, 0, 0, 0);

    public ComfortProcessor(CarMenus carMenus) {
        this.carMenus = carMenus;
        this.createComfortListener();
        if (carMenus.carCodingOptionVehicleModelLine == 4 || carMenus.carCodingOptionVehicleModelLine == 3) {
            carMenus.logChannel.log(1000000, "ComfortProcessor: isB8Q5 = TRUE");
            this.isB8Q5 = true;
        } else {
            carMenus.logChannel.log(1000000, "ComfortProcessor: isB8Q5 = FALSE");
        }
        carMenus.modelBank.carSystemAutoopenBdoorsChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemAutoopenFdoorsChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemAutoopenSunroofChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemWindowMainCurtainChoice.setChoiceListener(this);
        this.setCapabilityState(carMenus.modelBank.carSystemAutoopenFdoorsAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemAutoopenBdoorsAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemAutoopenSunroofAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemWindowMainComfortAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemWindowMainCurtainAvailableChoice, 2);
        carMenus.modelBank.carLockAutoChoice.setChoiceListener(this);
        carMenus.modelBank.carLockBackLeftChoice.setChoiceListener(this);
        carMenus.modelBank.carLockBackRightChoice.setChoiceListener(this);
        carMenus.modelBank.carLockCoDriverChoice.setChoiceListener(this);
        carMenus.modelBank.carLockHatchChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemLockRearLockChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemLockMainHornArckChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemLockMainMirrorChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemLockMainSingleLockChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemSeatRLEntHelpChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemSeatRREntHelpChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemSeatRLFrseatChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemSeatRRFrseatChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemSeatFRComfortStartButton.setButtonListener(this);
        carMenus.modelBank.carSystemSeatFRSymStartButton.setButtonListener(this);
        carMenus.modelBank.carSystemSeatFLRemoteKeyAutoChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemSeatFLRemoteKeyManChoice.setChoiceListener(this);
        carMenus.modelBank.carWiperSettingsChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemRdkSavePressureButton.setButtonListener(this);
        carMenus.modelBank.carSystemRdkWheelChangeButton.setButtonListener(this);
        for (int i = 0; i < 18; ++i) {
            carMenus.modelBank.carTirePressureList.addRow(new IntegerListCell(0));
            ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(i, 0)).setValue(i);
        }
        ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(10, 0)).setValue(0);
        ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(11, 0)).setValue(1);
        ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(12, 0)).setValue(2);
        ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(13, 0)).setValue(3);
        ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(14, 0)).setValue(4);
        ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(15, 0)).setValue(1);
        ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(16, 0)).setValue(1);
        ((IntegerListCell)carMenus.modelBank.carTirePressureList.getCell(17, 0)).setValue(5);
        carMenus.modelBank.carSystemRdkDisplayAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemRdkStoreAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemRdkTireChangeAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemWhiperServiceAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemSeatDriverAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemSeatCodriverAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemSeatFondLeftAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemSeatFondRightAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemLockCodriverAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemLockFondLeftAvailableChoice.setValue(1);
        carMenus.modelBank.carSystemLockFondRightAvailableChoice.setValue(1);
        if (this.isB8Q5) {
            carMenus.modelBank.carSystemLockHatchAvailableChoice.setValue(0);
            carMenus.modelBank.carSystemLockRearLockAvailableChoice.setValue(1);
        } else {
            carMenus.modelBank.carSystemLockHatchAvailableChoice.setValue(1);
            carMenus.modelBank.carSystemLockRearLockAvailableChoice.setValue(0);
        }
        carMenus.modelBank.carSystemLockAutoLockAvailableChoice.setValue(1);
    }

    void createComfortListener() {
        if (this.carMenus.dsiCarComfort != null) {
            try {
                this.carMenus.dsiCarComfort.setNotification(this.attributes, (DSIListener)this);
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

    public void screenHidden(int n) {
        this.stopSeatMovement();
    }

    public void itemSelected(int n, int n2, int n3) {
        if (this.carMenus.dsiCarComfort == null) {
            this.carMenus.logChannel.log(10000, 393528, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393529, (long)n, (long)n2);
        DoorLockingComfort doorLockingComfort;
        DoorLockingFunctionality doorLockingFunctionality;
        try {
            switch (n) {
                case 60174:
                    doorLockingComfort = new DoorLockingComfort(n2 == 0 ? false : true, this.carMenus.modelBank.carSystemAutoopenBdoorsChoice.getValue() == 0 ? false : true);
                    this.carMenus.lcDSIComfort.log(1000000, 393530, (Object)doorLockingComfort);
                    this.carMenus.dsiCarComfort.setDoorLockingComfort(doorLockingComfort);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemAutoopenFdoorsChoice.setValue(n2);
                    }
                    break;
                case 60172: {
                    doorLockingComfort = new DoorLockingComfort(this.carMenus.modelBank.carSystemAutoopenFdoorsChoice.getValue() == 0 ? false : true, n2 == 0 ? false : true);
                    this.carMenus.lcDSIComfort.log(1000000, 393530, (Object)doorLockingComfort);
                    this.carMenus.dsiCarComfort.setDoorLockingComfort(doorLockingComfort);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemAutoopenBdoorsChoice.setValue(n2);
                    }
                    break;
                }
                case 60176: {
                    this.carMenus.lcDSIComfort.log(1000000, 393531, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setDoorLockingSunRoof(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemAutoopenSunroofChoice.setValue(n2);
                    }
                    break;
                }
                case 60332: {
                    this.carMenus.lcDSIComfort.log(1000000, 393532, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setDoorLockingHeckrollo(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemWindowMainCurtainChoice.setValue(n2);
                    }
                    break;
                }
                case 60087: {
                    this.carMenus.lcDSIComfort.log(1000000, 393533, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setDoorLockingAutoLock(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carLockAutoChoice.setValue(n2);
                    }
                    break;
                }
                case 60088: {
                    doorLockingFunctionality = new DoorLockingFunctionality(this.carMenus.modelBank.carLockCoDriverChoice.getValue() == 0 ? false : true, n2 == 0 ? false : true, this.carMenus.modelBank.carLockBackRightChoice.getValue() == 0 ? false : true, this.carMenus.modelBank.carSystemLockMainSingleLockChoice.getValue() == 0 ? false : true);
                    this.carMenus.lcDSIComfort.log(1000000, 393534, (Object)doorLockingFunctionality);
                    this.carMenus.dsiCarComfort.setDoorLockingFunctionality(doorLockingFunctionality);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carLockBackLeftChoice.setValue(n2);
                    }
                    break;
                }
                case 60089: {
                    doorLockingFunctionality = new DoorLockingFunctionality(this.carMenus.modelBank.carLockCoDriverChoice.getValue() == 0 ? false : true, this.carMenus.modelBank.carLockBackLeftChoice.getValue() == 0 ? false : true, n2 == 0 ? false : true, this.carMenus.modelBank.carSystemLockMainSingleLockChoice.getValue() == 0 ? false : true);
                    this.carMenus.lcDSIComfort.log(1000000, 393534, (Object)doorLockingFunctionality);
                    this.carMenus.dsiCarComfort.setDoorLockingFunctionality(doorLockingFunctionality);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carLockBackRightChoice.setValue(n2);
                    }
                    break;
                }
                case 60090: {
                    doorLockingFunctionality = new DoorLockingFunctionality(n2 == 0 ? false : true, this.carMenus.modelBank.carLockBackLeftChoice.getValue() == 0 ? false : true, this.carMenus.modelBank.carLockBackRightChoice.getValue() == 0 ? false : true, this.carMenus.modelBank.carSystemLockMainSingleLockChoice.getValue() == 0 ? false : true);
                    this.carMenus.lcDSIComfort.log(1000000, 393534, (Object)doorLockingFunctionality);
                    this.carMenus.dsiCarComfort.setDoorLockingFunctionality(doorLockingFunctionality);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carLockCoDriverChoice.setValue(n2);
                    }
                    break;
                }
                case 60091: {
                    this.carMenus.lcDSIComfort.log(1000000, 393535, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setDoorLockingHeckLock(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carLockHatchChoice.setValue(n2);
                    }
                    break;
                }
                case 60255: {
                    this.carMenus.lcDSIComfort.log(1000000, 393535, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setDoorLockingHeckLock(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemLockRearLockChoice.setValue(n2);
                    }
                    break;
                }
                case 60251: {
                    this.carMenus.lcDSIComfort.log(1000000, 393536, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setDoorLockingTheftWarning(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemLockMainHornArckChoice.setValue(n2);
                    }
                    break;
                }
                case 60252: {
                    this.carMenus.lcDSIComfort.log(1000000, 393537, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setDoorLockingMirrorProtection(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemLockMainMirrorChoice.setValue(n2);
                    }
                    break;
                }
                case 60253: {
                    doorLockingFunctionality = new DoorLockingFunctionality(this.carMenus.modelBank.carLockCoDriverChoice.getValue() == 0 ? false : true, this.carMenus.modelBank.carLockBackLeftChoice.getValue() == 0 ? false : true, this.carMenus.modelBank.carLockBackRightChoice.getValue() == 0 ? false : true, n2 == 0 ? false : true);
                    this.carMenus.lcDSIComfort.log(1000000, 393534, (Object)doorLockingFunctionality);
                    this.carMenus.dsiCarComfort.setDoorLockingFunctionality(doorLockingFunctionality);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemLockMainSingleLockChoice.setValue(n2);
                    }
                    break;
                }
                case 60310: {
                    this.carMenus.lcDSIComfort.log(1000000, 393538, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setSeatMemoryEasyEntryRearLeft(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSeatRLEntHelpChoice.setValue(n2);
                    }
                    break;
                }
                case 60312: {
                    this.carMenus.lcDSIComfort.log(1000000, 393539, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setSeatMemoryEasyEntryRearRight(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSeatRREntHelpChoice.setValue(n2);
                    }
                    break;
                }
                case 60311: {
                    this.carMenus.lcDSIComfort.log(1000000, 393540, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setSeatMemoryCoDriverDisplacement(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSeatRLFrseatChoice.setValue(n2);
                    }
                    break;
                }
                case 60313: {
                    this.carMenus.lcDSIComfort.log(1000000, 393540, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setSeatMemoryCoDriverDisplacement(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSeatRRFrseatChoice.setValue(n2);
                    }
                    break;
                }
                case 60303: {
                    System.out.println("###  ComfortProcessor: CAR_SYSTEM_SEAT_F_L_REMOTE_KEY_AUTO_CHOICE: " + n2);
                    this.carMenus.lcDSIComfort.log(1000000, 393541, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setSeatMemoryRadioKeyAuto(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSeatFLRemoteKeyAutoChoice.setValue(n2);
                    }
                    break;
                }
                case 60304: {
                    System.out.println("###  ComfortProcessor: CAR_SYSTEM_SEAT_F_L_REMOTE_KEY_MAN_CHOICE: " + n2);
                    switch (n2) {
                        case 0: {
                            this.carMenus.lcDSIComfort.log(1000000, 393542);
                            this.carMenus.dsiCarComfort.setSeatMemoryRadioKeyPos(0);
                            break;
                        }
                        case 1: {
                            this.carMenus.lcDSIComfort.log(1000000, 393543);
                            this.carMenus.dsiCarComfort.setSeatMemoryRadioKeyPos(1);
                            break;
                        }
                        case 2: {
                            this.carMenus.lcDSIComfort.log(1000000, 393544);
                            this.carMenus.dsiCarComfort.setSeatMemoryRadioKeyPos(2);
                            break;
                        }
                        case 3: {
                            this.carMenus.lcDSIComfort.log(1000000, 393545);
                            this.carMenus.dsiCarComfort.setSeatMemoryRadioKeyPos(3);
                            break;
                        }
                        case 4: {
                            this.carMenus.lcDSIComfort.log(1000000, 393546);
                            this.carMenus.dsiCarComfort.setSeatMemoryRadioKeyPos(4);
                            break;
                        }
                        default:
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSeatFLRemoteKeyManChoice.setValue(n2);
                    }
                    break;
                }
                case 60338: {
                    this.carMenus.lcDSIComfort.log(1000000, 393547, n2 == 0 ? false : true);
                    this.carMenus.dsiCarComfort.setWiperServicePosition(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carWiperSettingsChoice.setValue(n2);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393548, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393549, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393549, (Throwable)dSINonFatalException);
        }
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
        this.carMenus.logChannel.log(10000000, 393550, (long)n);
        try {
            switch (n) {
                case 60305: {
                    this.carMenus.lcDSIComfort.log(1000000, 393551);
                    this.seatMoving = true;
                    this.carMenus.dsiCarComfort.setSeatMemorySpecialPosition(1);
                    break;
                }
                case 60306: {
                    this.carMenus.lcDSIComfort.log(1000000, 393552);
                    this.seatMoving = true;
                    this.carMenus.dsiCarComfort.setSeatMemorySpecialPosition(3);
                    break;
                }
                case 60296: {
                    this.carMenus.modelBank.carSystemRdkSavePressureButton.fireEvent(0);
                    this.carMenus.lcDSIComfort.log(1000000, 393553);
                    this.carMenus.dsiCarComfort.requestRDKSavePressures();
                    break;
                }
                case 60299: {
                    this.carMenus.modelBank.carSystemRdkWheelChangeButton.fireEvent(0);
                    this.carMenus.lcDSIComfort.log(1000000, 393554);
                    this.carMenus.dsiCarComfort.requestRDKEducateSensors();
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393555, (long)n);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393556, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393556, (Throwable)dSINonFatalException);
        }
    }

    void startSeatStopper() {
        if (this.seatStopperTimer == null) {
            this.seatStopperTimer = new Timer(this.seatStopperTimerName, 5, null, new TimerListener(){

                public void fireTimer(Timer timer) {
                    ComfortProcessor.this.carMenus.logChannel.log(10000000, 393557);
                    ComfortProcessor.this.stopSeatMovement();
                }

                public void cancelTimer(Timer timer) {
                }
            }, 1000L, true);
        }
        this.seatStopperTimer.cancel();
        this.seatStopperTimer.start();
    }

    void stopSeatMovement() {
        try {
            if (this.seatMoving) {
                this.carMenus.lcDSIComfort.log(1000000, 393558);
                this.carMenus.dsiCarComfort.setSeatMemorySpecialPosition(0);
                this.seatMoving = false;
            } else {
                this.carMenus.logChannel.log(10000000, 393559);
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393560, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393560, (Throwable)dSINonFatalException);
        }
    }

    public void keyReleased(int n) {
        this.carMenus.logChannel.log(10000000, 393561, (long)n);
        switch (n) {
            case 60305: {
                this.stopSeatMovement();
                break;
            }
            case 60306: {
                this.stopSeatMovement();
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393562, (long)n);
            }
        }
    }

    public void decrement(int n, int n2) {
        if (this.carMenus.dsiCarComfort == null) {
            this.carMenus.logChannel.log(10000, 393563, (long)n, (long)n2);
            return;
        }
    }

    public void increment(int n, int n2) {
        if (this.carMenus.dsiCarComfort == null) {
            this.carMenus.logChannel.log(10000, 393564, (long)n, (long)n2);
            return;
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateSeatMemoryCapabilities(SeatmemoryCapabilities seatmemoryCapabilities, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393565, (Object)seatmemoryCapabilities);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.lastSeatMemoryCapabilities = seatmemoryCapabilities;
        this.updateSeatMemoryMenuEntryStates();
    }

    private void updateSeatMemoryMenuEntryStates() {
        if (this.lastSeatMemoryCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemSeatDriverAvailableChoice, this.lastSeatMemoryCapabilities.getSeatmemoryFront());
        this.setCapabilityState(this.carMenus.modelBank.carSystemSeatFondLeftAvailableChoice, this.lastSeatMemoryCapabilities.getSeatmemoryRear());
        this.setCapabilityState(this.carMenus.modelBank.carSystemSeatFondRightAvailableChoice, this.lastSeatMemoryCapabilities.getSeatmemoryRear());
        this.setCapabilityState(this.carMenus.modelBank.carSystemSeatFrComfortAvailableChoice, this.lastSeatMemoryCapabilities.getComfortSideView());
        this.setCapabilityState(this.carMenus.modelBank.carSystemSeatFrSymetrieAvailableChoice, this.lastSeatMemoryCapabilities.getSeatSymmetry());
        if (this.lastSeatMemoryCapabilities.getSeatmemoryFront() != 0) {
            int[] nArray = this.lastSeatMemoryCapabilities.getSeatmemoryRear() == 0 ? new int[]{this.lastSeatMemoryCapabilities.getComfortSideView(), this.lastSeatMemoryCapabilities.getSeatSymmetry(), this.lastSeatMemoryCapabilities.getCoDriverSeatSwitcher()} : new int[]{this.lastSeatMemoryCapabilities.getComfortSideView(), this.lastSeatMemoryCapabilities.getSeatSymmetry()};
            CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemSeatCodriverAvailableChoice, nArray, availableConstants, 31);
            if (this.lastSeatMemoryCapabilities.getSeatmemoryRear() == 0) {
                this.setCapabilityState(this.carMenus.modelBank.carSystemSeatFrSeatAvailableChoice, this.lastSeatMemoryCapabilities.getCoDriverSeatSwitcher());
            } else {
                this.setCapabilityState(this.carMenus.modelBank.carSystemSeatFrSeatAvailableChoice, 0);
            }
        } else {
            this.setCapabilityState(this.carMenus.modelBank.carSystemSeatCodriverAvailableChoice, 0);
        }
        if (this.lastSeatMemoryCapabilities.getSeatmemoryRear() != 0 && this.lastSeatMemoryCapabilities.getCoDriverSeatSwitcher() != 0) {
            if (this.lastSeatMemoryCapabilities.getSeatmemoryRearLeft() != 0) {
                this.setCapabilityState(this.carMenus.modelBank.carSytemSeatRlFlSeatAvailabeChoice, this.lastSeatMemoryCapabilities.getSeatmemoryRearLeft());
                this.setCapabilityState(this.carMenus.modelBank.carSytemSeatRlFrSeatAvailabeChoice, 0);
            } else {
                this.setCapabilityState(this.carMenus.modelBank.carSytemSeatRlFlSeatAvailabeChoice, 0);
                this.setCapabilityState(this.carMenus.modelBank.carSytemSeatRlFrSeatAvailabeChoice, this.lastSeatMemoryCapabilities.getSeatmemoryRearRight());
            }
        } else if (this.lastSeatMemoryCapabilities.getCoDriverSeatSwitcher() == 0) {
            this.setCapabilityState(this.carMenus.modelBank.carSytemSeatRlFlSeatAvailabeChoice, 0);
            this.setCapabilityState(this.carMenus.modelBank.carSytemSeatRlFrSeatAvailabeChoice, 0);
        }
        int[] nArray = new int[]{this.lastSeatMemoryCapabilities.getSeatmemoryFront(), this.lastSeatMemoryCapabilities.getSeatmemoryRear()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableSeatChoice, nArray, availableConstants, this.carMenus.carViewOptionSeat);
    }

    public void updateSeatMemorySpecialPosition(int n, int n2) {
        this.carMenus.lcDSIComfort.log(1000000, 393566, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
    }

    public void updateSeatMemoryFrontLeftStopButton(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393567, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSeatStopFLChoice.setValue(bl ? 1 : 0);
    }

    public void updateSeatMemoryFrontRightStopButton(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393568, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSeatStopFRChoice.setValue(bl ? 1 : 0);
    }

    public void updateSeatMemoryRearLeftStopButton(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393569, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSeatStopRLChoice.setValue(bl ? 1 : 0);
    }

    public void updateSeatMemoryRearRightStopButton(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393570, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSeatStopRRChoice.setValue(bl ? 1 : 0);
    }

    public void updateSeatMemoryCoDriverDisplacement(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393571, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemSeatRRFrseatChoice.setValue(bl ? 1 : 0);
        this.carMenus.modelBank.carSystemSeatRLFrseatChoice.setValue(bl ? 1 : 0);
    }

    public void updateSeatMemoryEasyEntryRearLeft(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393572, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemSeatRLEntHelpChoice.setValue(bl ? 1 : 0);
    }

    public void updateSeatMemoryEasyEntryRearRight(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393573, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemSeatRREntHelpChoice.setValue(bl ? 1 : 0);
    }

    public void updateSeatMemoryRadioKeyMode(int n, int n2) {
        this.carMenus.lcDSIComfort.log(1000000, 393574, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 1: {
                this.carMenus.modelBank.carSeatCDEFChoice.setValue(2);
                this.carMenus.modelBank.carSystemSeatFlKeyTypeChoice.setValue(1);
                break;
            }
            case 0: {
                this.carMenus.modelBank.carSeatCDEFChoice.setValue(1);
                this.carMenus.modelBank.carSystemSeatFlKeyTypeChoice.setValue(0);
                break;
            }
            case 2: {
                this.carMenus.modelBank.carSeatCDEFChoice.setValue(0);
                break;
            }
            default:
        }
    }

    public void updateSeatMemoryRadioKeyPos(int n, int n2) {
        this.carMenus.lcDSIComfort.log(1000000, 393575, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                this.carMenus.modelBank.carSystemSeatFLRemoteKeyManChoice.setValue(0);
                break;
            }
            case 1: {
                this.carMenus.modelBank.carSystemSeatFLRemoteKeyManChoice.setValue(1);
                break;
            }
            case 2: {
                this.carMenus.modelBank.carSystemSeatFLRemoteKeyManChoice.setValue(2);
                break;
            }
            case 3: {
                this.carMenus.modelBank.carSystemSeatFLRemoteKeyManChoice.setValue(3);
                break;
            }
            case 4: {
                this.carMenus.modelBank.carSystemSeatFLRemoteKeyManChoice.setValue(4);
                break;
            }
            default:
        }
    }

    public void updateSeatMemoryRadioKeyAutomatic(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393576, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemSeatFLRemoteKeyAutoChoice.setValue(bl ? 1 : 0);
    }

    public void updateSeatMemoryFPIAutomatic(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393577, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
    }

    public void updateSeatMemory(SeatMemory seatMemory, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393578, (Object)seatMemory);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
    }

    public void updateRDKCurrentPressures(RDKCurrentPressures rDKCurrentPressures, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393579, (Object)rDKCurrentPressures);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        int n2 = 1;
        switch (rDKCurrentPressures.getPressureUnit()) {
            case 0: {
                n2 = 1;
                break;
            }
            case 1: {
                n2 = 2;
                break;
            }
            default: {
                this.carMenus.lcDSIComfort.log(1000000, 393580, (long)rDKCurrentPressures.getPressureUnit());
                return;
            }
        }
        ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).beginTransaction();
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(0, 0)).setValue(rDKCurrentPressures.getFrontRightTire());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(1, 0)).setValue(rDKCurrentPressures.getFrontLeftTire());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(2, 0)).setValue(rDKCurrentPressures.getRearRightTire());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(3, 0)).setValue(rDKCurrentPressures.getRearLeftTire());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(4, 0)).setValue(rDKCurrentPressures.getSpareWheel());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(15, 0)).setValue(n2);
        ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).endTransaction();
    }

    public void updateRDKTargetPressures(RDKTargetPressures rDKTargetPressures, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393581, (Object)rDKTargetPressures);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
    }

    public void updateRDKCurrentTemperatures(RDKCurrentTemperatures rDKCurrentTemperatures, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393582, (Object)rDKCurrentTemperatures);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        int n2 = 1;
        switch (rDKCurrentTemperatures.getTempUnit()) {
            case 0: {
                n2 = 1;
                break;
            }
            case 1: {
                n2 = 2;
                break;
            }
            default: {
                this.carMenus.lcDSIComfort.log(1000000, 393583, (long)rDKCurrentTemperatures.getTempUnit());
                return;
            }
        }
        ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).beginTransaction();
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(5, 0)).setValue(rDKCurrentTemperatures.getFrontRightTire());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(6, 0)).setValue(rDKCurrentTemperatures.getFrontLeftTire());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(7, 0)).setValue(rDKCurrentTemperatures.getRearRightTire());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(8, 0)).setValue(rDKCurrentTemperatures.getRearLeftTire());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(9, 0)).setValue(rDKCurrentTemperatures.getSpareWheel());
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(16, 0)).setValue(n2);
        ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).endTransaction();
    }

    private int getTireState(int n) {
        switch (n) {
            case 1: {
                return 0;
            }
            case 4: {
                return 1;
            }
            case 2: 
            case 3: 
            case 5: {
                return 2;
            }
            case 0: {
                return 3;
            }
        }
        return 0;
    }

    public void updateRDKTireStatus(RDKTireStatus rDKTireStatus, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393584, (Object)rDKTireStatus);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.stateFR = this.stateFR & Integer.MIN_VALUE | this.getTireState(rDKTireStatus.getFrontRightTire());
        this.stateFL = this.stateFL & Integer.MIN_VALUE | this.getTireState(rDKTireStatus.getFrontLeftTire());
        this.stateRR = this.stateRR & Integer.MIN_VALUE | this.getTireState(rDKTireStatus.getRearRightTire());
        this.stateRL = this.stateRL & Integer.MIN_VALUE | this.getTireState(rDKTireStatus.getRearLeftTire());
        this.state5 = this.state5 & Integer.MIN_VALUE | this.getTireState(rDKTireStatus.getSpareWheel());
        this.updateStates();
    }

    public void updateRDKSensorStatus(RDKSensorStatus rDKSensorStatus, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393585, (Object)rDKSensorStatus);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.stateFR = this.stateFR & Integer.MAX_VALUE | (rDKSensorStatus.isFrontRightSensor() ? Integer.MIN_VALUE : 0);
        this.stateFL = this.stateFL & Integer.MAX_VALUE | (rDKSensorStatus.isFrontLeftSensor() ? Integer.MIN_VALUE : 0);
        this.stateRR = this.stateRR & Integer.MAX_VALUE | (rDKSensorStatus.isRearRightSensor() ? Integer.MIN_VALUE : 0);
        this.stateRL = this.stateRL & Integer.MAX_VALUE | (rDKSensorStatus.isRearLeftSensor() ? Integer.MIN_VALUE : 0);
        this.state5 = this.state5 & Integer.MAX_VALUE | (rDKSensorStatus.isSpareWheel() ? Integer.MIN_VALUE : 0);
        this.updateStates();
    }

    private void updateStates() {
        ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).beginTransaction();
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(10, 0)).setValue(this.stateFR);
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(11, 0)).setValue(this.stateFL);
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(12, 0)).setValue(this.stateRR);
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(13, 0)).setValue(this.stateRL);
        ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(14, 0)).setValue(this.state5);
        ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).endTransaction();
    }

    public void updateRDKStatus(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393586, bl);
    }

    public void acknowledgeRDKEducateSensors() {
        this.carMenus.lcDSIComfort.log(1000000, 393587);
    }

    public void acknowledgeRDKSavePressures() {
        this.carMenus.lcDSIComfort.log(1000000, 393588);
    }

    public void updateDoorLockingCapabilities(DoorLockingCapabilities doorLockingCapabilities, int n) {
        this.carMenus.lcDSIComfort.log(10000000, 393589, (Object)doorLockingCapabilities);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.lastDoorLockingCapabilities = doorLockingCapabilities;
        this.updateDoorLockingMenuEntryStates();
    }

    private void updateDoorLockingMenuEntryStates() {
        if (this.lastDoorLockingCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemAutoopenFdoorsAvailableChoice, this.lastDoorLockingCapabilities.getComfortOpenFront());
        this.setCapabilityState(this.carMenus.modelBank.carSystemAutoopenBdoorsAvailableChoice, this.lastDoorLockingCapabilities.getComfortOpenRear());
        this.setCapabilityState(this.carMenus.modelBank.carSystemAutoopenSunroofAvailableChoice, this.lastDoorLockingCapabilities.getComfortOpenSunRoof());
        int[] nArray = new int[]{this.lastDoorLockingCapabilities.getComfortOpenFront(), this.lastDoorLockingCapabilities.getComfortOpenRear(), this.lastDoorLockingCapabilities.getComfortOpenSunRoof()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemWindowMainComfortAvailableChoice, nArray, availableConstants, this.carMenus.carViewOptionWindow);
        this.setCapabilityState(this.carMenus.modelBank.carSystemWindowMainCurtainAvailableChoice, this.lastDoorLockingCapabilities.getHeckRollo());
        int[] nArray2 = new int[]{this.lastDoorLockingCapabilities.getComfortOpenFront(), this.lastDoorLockingCapabilities.getComfortOpenRear(), this.lastDoorLockingCapabilities.getComfortOpenSunRoof(), this.lastDoorLockingCapabilities.getHeckRollo()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableWindowChoice, nArray2, availableConstants, this.carMenus.carViewOptionWindow);
        this.setCapabilityState(this.carMenus.modelBank.carSystemLockCodriverAvailableChoice, this.lastDoorLockingCapabilities.getDoorlockingCoDriver());
        this.setCapabilityState(this.carMenus.modelBank.carSystemLockFondLeftAvailableChoice, this.lastDoorLockingCapabilities.getDoorlockingRearDoorLeft());
        this.setCapabilityState(this.carMenus.modelBank.carSystemLockFondRightAvailableChoice, this.lastDoorLockingCapabilities.getDoorlockingRearDoorRight());
        if (this.isB8Q5) {
            this.setCapabilityState(this.carMenus.modelBank.carSystemLockRearLockAvailableChoice, this.lastDoorLockingCapabilities.getHeckLock());
        } else {
            this.setCapabilityState(this.carMenus.modelBank.carSystemLockHatchAvailableChoice, this.lastDoorLockingCapabilities.getHeckLock());
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemLockAutoLockAvailableChoice, this.lastDoorLockingCapabilities.getAutoLock());
        this.setCapabilityState(this.carMenus.modelBank.carSystemLockSinglelockAvailableChoice, this.lastDoorLockingCapabilities.getDoorlockingOneDoor());
        this.setCapabilityState(this.carMenus.modelBank.carSystemLockMirrorAvailableChoice, this.lastDoorLockingCapabilities.getMirrorProtection());
        this.setCapabilityState(this.carMenus.modelBank.carSystemLockHornAckAvailableChoice, this.lastDoorLockingCapabilities.getTheftWarning());
        int[] nArray3 = new int[]{this.lastDoorLockingCapabilities.getDoorlockingCoDriver(), this.lastDoorLockingCapabilities.getDoorlockingRearDoorLeft(), this.lastDoorLockingCapabilities.getDoorlockingRearDoorRight(), this.lastDoorLockingCapabilities.getHeckLock(), this.lastDoorLockingCapabilities.getAutoLock(), this.lastDoorLockingCapabilities.getDoorlockingOneDoor(), this.lastDoorLockingCapabilities.getMirrorProtection(), this.lastDoorLockingCapabilities.getTheftWarning()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableLockChoice, nArray3, availableConstants, this.carMenus.carViewOptionCentralLock);
    }

    public void updateDoorLockingTheftWarning(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393590, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemLockMainHornArckChoice.setValue(bl ? 1 : 0);
    }

    public void updateDoorLockingMirrorProtection(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393591, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemLockMainMirrorChoice.setValue(bl ? 1 : 0);
    }

    public void updateDoorLockingHeckLock(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393592, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        if (this.isB8Q5) {
            this.carMenus.modelBank.carSystemLockRearLockChoice.setValue(bl ? 1 : 0);
        } else {
            this.carMenus.modelBank.carLockHatchChoice.setValue(bl ? 1 : 0);
        }
    }

    public void updateDoorLockingAutoLock(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393593, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carLockAutoChoice.setValue(bl ? 1 : 0);
    }

    public void updateDoorLockingFunctionality(DoorLockingFunctionality doorLockingFunctionality, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393594, (Object)doorLockingFunctionality);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carLockBackLeftChoice.setValue(doorLockingFunctionality.isDoorRearLeft() ? 1 : 0);
        this.carMenus.modelBank.carLockBackRightChoice.setValue(doorLockingFunctionality.isDoorRearRight() ? 1 : 0);
        this.carMenus.modelBank.carLockCoDriverChoice.setValue(doorLockingFunctionality.isCoDriverDoor() ? 1 : 0);
        this.carMenus.modelBank.carSystemLockMainSingleLockChoice.setValue(doorLockingFunctionality.isOneDoor() ? 1 : 0);
    }

    public void updateDoorLockingHeckrollo(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393595, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemWindowMainCurtainChoice.setValue(bl ? 1 : 0);
    }

    public void updateDoorLockingSunRoof(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393596, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemAutoopenSunroofChoice.setValue(bl ? 1 : 0);
    }

    public void updateDoorLockingComfort(DoorLockingComfort doorLockingComfort, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393597, (Object)doorLockingComfort);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemAutoopenFdoorsChoice.setValue(doorLockingComfort.isFrontDoors() ? 1 : 0);
        this.carMenus.modelBank.carSystemAutoopenBdoorsChoice.setValue(doorLockingComfort.isRearDoors() ? 1 : 0);
    }

    public void updateRDKCapabilities(RDKCapabilities rDKCapabilities, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393598, (Object)rDKCapabilities);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.lastRDKCapabilities = rDKCapabilities;
        this.updateRDKMenuEntryStates();
        boolean bl = rDKCapabilities.getDisplayPressure() != 0 || rDKCapabilities.getSavePressureValues() != 0 || rDKCapabilities.getEducateSensors() != 0;
        this.carMenus.lcDSIComfort.log(1000000, 393599, bl);
        if (rDKCapabilities.getTireMask().isSpareWheel()) {
            block0 : switch (this.carMenus.carCodingOptionVehicleModelLine) {
                case 0: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(1);
                    break;
                }
                case 5: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(1);
                    break;
                }
                case 1: {
                    switch (this.carMenus.carCodingOptionVehicleDerivat) {
                        case 0: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(3);
                            break block0;
                        }
                        case 1: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(5);
                            break block0;
                        }
                        case 3: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(3);
                            break block0;
                        }
                        default:
                    }
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(3);
                    break;
                }
                case 6: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(3);
                    break;
                }
                case 2: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(7);
                    break;
                }
                case 4: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(17);
                    break;
                }
                case 3: {
                    switch (this.carMenus.carCodingOptionVehicleDerivat) {
                        case 0: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(15);
                            break block0;
                        }
                        case 1: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(11);
                            break block0;
                        }
                        case 3: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(9);
                            break block0;
                        }
                        case 2: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(13);
                            break block0;
                        }
                        default:
                    }
                    break;
                }
                case 7: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(3);
                    break;
                }
                case 8: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(3);
                    break;
                }
                case 9: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(3);
                    break;
                }
                default:
            }
            ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).beginTransaction();
            ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(17, 0)).setValue(5);
            ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).endTransaction();
        } else {
            block23 : switch (this.carMenus.carCodingOptionVehicleModelLine) {
                case 0: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(0);
                    break;
                }
                case 5: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(0);
                    break;
                }
                case 1: {
                    switch (this.carMenus.carCodingOptionVehicleDerivat) {
                        case 0: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(2);
                            break block23;
                        }
                        case 1: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(4);
                            break block23;
                        }
                        case 3: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(2);
                            break block23;
                        }
                        default:
                    }
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(2);
                    break;
                }
                case 6: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(2);
                    break;
                }
                case 2: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(6);
                    break;
                }
                case 4: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(16);
                    break;
                }
                case 3: {
                    switch (this.carMenus.carCodingOptionVehicleDerivat) {
                        case 0: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(14);
                            break block23;
                        }
                        case 1: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(10);
                            break block23;
                        }
                        case 3: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(8);
                            break block23;
                        }
                        case 2: {
                            this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(12);
                            break block23;
                        }
                        default:
                    }
                    break;
                }
                case 7: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(2);
                    break;
                }
                case 8: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(2);
                    break;
                }
                case 9: {
                    this.carMenus.modelBank.carSystemRdkDisplayTypeChoice.setValue(2);
                    break;
                }
                default:
            }
            ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).beginTransaction();
            ((IntegerListCell)this.carMenus.modelBank.carTirePressureList.getCell(17, 0)).setValue(4);
            ((BufferedListModel)this.carMenus.modelBank.carTirePressureList).endTransaction();
        }
    }

    private void updateRDKMenuEntryStates() {
        if (this.lastRDKCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemRdkDisplayAvailableChoice, this.lastRDKCapabilities.getDisplayPressure());
        this.setCapabilityState(this.carMenus.modelBank.carSystemRdkStoreAvailableChoice, this.lastRDKCapabilities.getSavePressureValues());
        this.setCapabilityState(this.carMenus.modelBank.carSystemRdkTireChangeAvailableChoice, this.lastRDKCapabilities.getEducateSensors());
        int[] nArray = new int[]{this.lastRDKCapabilities.getDisplayPressure(), this.lastRDKCapabilities.getSavePressureValues(), this.lastRDKCapabilities.getEducateSensors()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableRDKChoice, nArray, availableConstants, this.carMenus.carViewOptionRDK);
    }

    public void updateWiperCapabilities(WiperCapabilities wiperCapabilities, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393600, (long)wiperCapabilities.getServicePosition());
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.lastWiperCapabilities = wiperCapabilities;
        this.updateWiperMenuEntryStates();
        this.setCapabilityState(this.carMenus.modelBank.carSystemWhiperServiceAvailableChoice, wiperCapabilities.getServicePosition());
        this.lastServicePositionCapability = wiperCapabilities.getServicePosition();
    }

    private void updateWiperMenuEntryStates() {
        if (this.lastWiperCapabilities == null) {
            return;
        }
        int[] nArray = new int[]{this.lastWiperCapabilities.getServicePosition()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableWiperChoice, nArray, availableConstants, this.carMenus.carViewOptionWiper);
    }

    void updateMenuEntryStates() {
        this.carMenus.logChannel.log(1000000, 393601);
        this.updateDoorLockingMenuEntryStates();
        this.updateRDKMenuEntryStates();
        this.updateSeatMemoryMenuEntryStates();
        this.updateWiperMenuEntryStates();
    }

    public void updateWiperServicePosition(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393602, bl);
        if (n != 1) {
            this.carMenus.lcDSIComfort.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carWiperSettingsChoice.setValue(bl ? 1 : 0);
    }

    public void updateWiperWinterPosition(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393603, bl);
    }

    public void updateWiperTearsWiping(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393604, bl);
    }

    public void updateWiperRearWiping(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393605, bl);
    }

    public void updateWiperRainSensor(boolean bl, int n) {
        this.carMenus.lcDSIComfort.log(1000000, 393606, bl);
    }

    public void updateWiperRainSensorConfig(int n, int n2) {
        this.carMenus.lcDSIComfort.log(1000000, 393607, (long)n);
    }

    public void exceedsUpperThreshold() {
        if (this.lastServicePositionCapability != 0) {
            this.setCapabilityState(this.carMenus.modelBank.carSystemWhiperServiceAvailableChoice, 1);
        }
    }

    public void belowLowerThreshold() {
        if (this.lastServicePositionCapability == 2) {
            this.setCapabilityState(this.carMenus.modelBank.carSystemWhiperServiceAvailableChoice, 2);
        }
    }
}

