/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.tghu.car.app.CarMenus;
import org.dsi.ifc.cardriverassistance.MKECapabilities;
import org.dsi.ifc.carparkingsystem.DistanceValuesFront;
import org.dsi.ifc.carparkingsystem.DistanceValuesRear;
import org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities;

public class CarTests {
    static CarMenus carMenus;
    static boolean tjHappy;

    static void endOfActivatorStartTests(CarMenus carMenus) {
        CarTests.carMenus = carMenus;
        carMenus.modelBank.carSystemMainEntryAvailablePauseChoice.setStatus(1);
        carMenus.modelBank.carSystemMainEntryAvailablePauseChoice.setValue(1);
        carMenus.carViewOptionMKE = 31;
        carMenus.driverAssistanceProcessor.updateATTR_MKE_CAPABILITIES(new MKECapabilities(0), 1);
        carMenus.modelBank.carSystemMainEntryAvailableAudiDriveSelectChoice.setStatus(1);
        carMenus.modelBank.carSystemMainEntryAvailableAudiDriveSelectChoice.setValue(1);
        carMenus.carViewOptionCharisma = 31;
        carMenus.suspensionControlProcessor.updateCharismaCapabilities(new CharismaCapabilities(2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2), 1);
        CarTests.startDelayedTests(carMenus);
        System.err.println("####################### EOA-Tests finished");
    }

    static void selectCar(CarMenus carMenus) {
        carMenus.carCodingOptionVehicleModelLine = 0;
        carMenus.carCodingOptionVehicleDerivat = 0;
    }

    static void startParkingTest(CarMenus carMenus) {
        new Thread(){

            public void run() {
                try {
                    Thread.sleep(10000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.err.println("#####  Parking-Test starting ...");
                CarTests.carMenus.parkingProcessor.updateActiveOpsRvcMode(1, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateTrailerHitched(true, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateTrailerHitched(false, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateTrailerHitched(true, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateTrailerHitched(false, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateTrailerHitched(true, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateTrailerHitched(false, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(1, 2, 3, 1), 1);
                System.err.println("#####  Parking-Test finished ...");
            }
        }.start();
    }

    static void startParkingDistancesTest(CarMenus carMenus) {
        new Thread(){

            public void run() {
                try {
                    Thread.sleep(30000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.err.println("#####  Parking-Distances-Test starting ...");
                CarTests.carMenus.parkingProcessor.updateDistanceValuesFront(new DistanceValuesFront(0, 0, 0, 0), 1);
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(0, 0, 0, 0), 1);
                CarTests.carMenus.parkingProcessor.updateActiveOpsRvcMode(3, 1);
                try {
                    Thread.sleep(2000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.acknowledgePopup(3);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateDistanceValuesFront(new DistanceValuesFront(1, 2, 3, 4), 1);
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(4, 3, 2, 1), 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateDistanceValuesFront(new DistanceValuesFront(2, 3, 4, 5), 1);
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(5, 4, 3, 2), 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateDistanceValuesFront(new DistanceValuesFront(3, 4, 5, 6), 1);
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(6, 5, 4, 3), 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateDistanceValuesFront(new DistanceValuesFront(4, 5, 6, 7), 1);
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(7, 6, 5, 4), 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateDistanceValuesFront(new DistanceValuesFront(5, 6, 7, 8), 1);
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(8, 7, 6, 5), 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateDistanceValuesFront(new DistanceValuesFront(6, 7, 8, 9), 1);
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(9, 8, 7, 6), 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.parkingProcessor.updateDistanceValuesFront(new DistanceValuesFront(6, 8, 8, 6), 1);
                CarTests.carMenus.parkingProcessor.updateDistanceValuesRear(new DistanceValuesRear(4, 11, 11, 4), 1);
                System.err.println("#####  Parking-Distances-Test finished ...");
            }
        }.start();
    }

    static void startParkingCarTest(CarMenus carMenus) {
        new Thread(){

            public void run() {
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.err.println("#####  Parking-Car-Test starting ...");
                CarTests.carMenus.parkingProcessor.updateActiveOpsRvcMode(3, 1);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.out.println("#####  Car: D3");
                CarTests.carMenus.modelBank.carModelTypeChoice.setValue(0);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.out.println("#####  Car: C6 Limo");
                CarTests.carMenus.modelBank.carModelTypeChoice.setValue(1);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.out.println("#####  Car: C6 Avant");
                CarTests.carMenus.modelBank.carModelTypeChoice.setValue(2);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.out.println("#####  Car: Q7");
                CarTests.carMenus.modelBank.carModelTypeChoice.setValue(3);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.out.println("#####  Car: Q5");
                CarTests.carMenus.modelBank.carModelTypeChoice.setValue(5);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.out.println("#####  Car: B8 Coupe");
                CarTests.carMenus.modelBank.carModelTypeChoice.setValue(4);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.out.println("#####  Car: B8 Coupe-2");
                CarTests.carMenus.modelBank.carModelTypeChoice.setValue(6);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.out.println("#####  Car: B8 Limo");
                CarTests.carMenus.modelBank.carModelTypeChoice.setValue(7);
                try {
                    Thread.sleep(3000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.err.println("#####  Parking-Car-Test finished ...");
            }
        }.start();
    }

    static void startBatteryTest(CarMenus carMenus) {
        new Thread(){

            public void run() {
                try {
                    Thread.sleep(10000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.err.println("#####  Battery-Test starting ...");
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)0, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)10, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)20, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)30, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)40, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)50, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)60, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)70, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)80, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)90, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)100, 1);
                try {
                    Thread.sleep(5000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                CarTests.carMenus.serviceProcessor.updateBatteryChargeState((short)110, 1);
                System.err.println("#####  Battery-Test finished ...");
            }
        }.start();
    }

    static void startDelayedTests(CarMenus carMenus) {
        new Thread(){

            public void run() {
                try {
                    Thread.sleep(20000L);
                }
                catch (Exception exception) {
                    tjHappy = true;
                }
                System.err.println("#####  Delayed-Tests starting ...");
                System.err.println("#####  Delayed-Tests finished ...");
            }
        }.start();
    }
}

