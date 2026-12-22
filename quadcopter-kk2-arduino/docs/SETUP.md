# Setup checklist

Do everything up to "First hover" with the **propellers removed**.

## Both versions

1. Calibrate each ESC on its own: full throttle signal, connect battery, wait for the beeps, then zero throttle.
2. Check motor directions with `frame-layout.png`. Swap any two motor wires to reverse one motor.
3. Walk 30 m away and switch the transmitter off. All motors must stop.

## Version A: KK2.0

Menu names can differ slightly between firmware versions.

1. **Load Motor Layout** > Quadcopter X mode, then compare **Show Motor Layout** with your frame.
2. **Receiver Test**: move each stick. Throttle at the bottom must read 0, the other channels 0 in the middle. Fix reversed channels in the transmitter `config.h`.
3. **ACC Calibration** on a level table.
4. Keep the default PI gains for the first test.
5. Arm: transmitter ARM switch on, throttle at zero, rudder fully right for a few seconds. Disarm: rudder left.

## Version B: Arduino flight controller

1. MPU6050 flat, X arrow to the front, on foam tape.
2. Power up without moving the frame; the gyro calibrates for about 3 seconds.
3. Turn ARM on with the throttle down. The LED on D8 lights and the motors idle.
4. Give a little throttle and tilt the frame by hand. The **lower** side must speed up. If not, the sensor direction or a motor number is wrong. Stop and fix it.
5. Turn the frame clockwise by hand. The CW motors (1 and 3) must speed up, because they push the frame back.
6. Fix the frame to a test stand that allows one axis only. Raise `KP_RP` until it oscillates, then use about half. Add `KD_RP`, then `KI_RP`.

## First hover

Outdoors on grass, no wind, nobody within 10 m. Fit the propellers, lift to 1 m and land again after 20 seconds. Check motor and ESC temperature.
