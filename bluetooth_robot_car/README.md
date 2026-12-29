# Bluetooth robot car

A two-motor car that you drive from an Android phone. The phone sends short text commands over Bluetooth Classic, and an Arduino turns them into motor speeds through an L298N driver.

[Project page](https://1brah1.github.io/cs_stuff/bluetooth_robot_car/website/index.html)

```text
React Native app  --Bluetooth-->  HC-05 / HC-06  --serial-->  Arduino  --PWM-->  L298N  -->  2 motors
```

## Commands

Each command ends with a newline. Speeds go from 0 to 255.

| Command | Action |
| --- | --- |
| `F150` | Drive forward |
| `B150` | Drive backward |
| `L150` | Turn left (the left motor runs at a third of the speed) |
| `R150` | Turn right (the right motor runs at a third of the speed) |
| `S` | Stop |
| `V180` | Set the default speed, used when a command has no number |

## Wiring

| L298N pin | Arduino pin |
| --- | --- |
| ENA (PWM) | 5 |
| IN1, IN2 | 8, 9 |
| ENB (PWM) | 6 |
| IN3, IN4 | 10, 11 |

- Connect the Bluetooth module's TX to the Arduino's RX, and its RX to the Arduino's TX. The module's RX pin expects 3.3 V, so use a voltage divider on a 5 V board.
- Give the motors their own supply, and join its ground to the Arduino's ground.

## Flash the Arduino

1. Unplug the Bluetooth module from RX and TX, because it shares the serial port used for uploading.
2. Open [`arduino/RobotCar.ino`](arduino/RobotCar.ino) in the Arduino IDE, pick your board and port, and upload.
3. Reconnect the module and pair it with your phone. The PIN is usually `1234` or `0000`.

## Run the app

You need Node.js, JDK 17, the Android SDK and a real Android phone.

This repo has the app's source but not the generated `android/` folder, so create a project first and copy the source in:

```bash
npx react-native init RobotCarRN --version 0.74.3
# copy everything from react_native/RobotCarRN into the new project, then:
cd RobotCarRN
npm install
npm run android
```

Add these permissions to `android/app/src/main/AndroidManifest.xml`:

```xml
<uses-permission android:name="android.permission.BLUETOOTH" />
<uses-permission android:name="android.permission.BLUETOOTH_ADMIN" />
<uses-permission android:name="android.permission.BLUETOOTH_CONNECT" />
<uses-permission android:name="android.permission.BLUETOOTH_SCAN" />
<uses-permission android:name="android.permission.ACCESS_FINE_LOCATION" />
<uses-permission android:name="android.permission.ACCESS_COARSE_LOCATION" />
```

Tap **Connect** in the app. It looks for a paired device named `HC-05`, `HC-06` or `BT-CAR`. To use another name, edit `PREFERRED_NAMES` in [`App.tsx`](react_native/RobotCarRN/src/App.tsx).

## Files

- `arduino/RobotCar.ino`: motor control and command parsing
- `react_native/RobotCarRN/`: the phone app
- `website/`: the project page
