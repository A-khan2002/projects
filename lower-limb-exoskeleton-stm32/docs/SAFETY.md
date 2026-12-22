# Safety and bench tests

This is a student research prototype, not a medical device. Tests with people, above all with patients, need a supervisor and the approval of your institution.

## Must be fitted

- Mechanical end stops at each hip and knee, stronger than the motor. Software limits are not enough.
- Emergency stop within reach of the wearer **and** a helper. One contact informs the controller, the other cuts the 12 V motor supply.
- A quick release on every strap. Worm gears cannot be pushed back by hand when power is off.
- Battery supply only. No mains adapter and no charging laptop while EMG electrodes are attached.

## Bench tests, frame empty

1. Motors disconnected: move the thigh and shank by hand. The serial output must show about 90 degrees seated and 0 standing. If the angle first jumps the wrong way, set `GYRO_SIGN` to -1.
2. Press the emergency stop, then unplug each IMU. Each must report `FAULT`.
3. Connect one motor. Tighten the muscle: the joint must **extend**. If it flexes, swap M+ and M-.
4. Repeat for all motors, then run ten full stand and sit cycles with the frame clamped.
5. Repeat with a dummy load of 10 kg.

## Before a person wears it

- `DUTY_LIMIT` stays at 0.35 or lower for the first trials.
- Two helpers, a chair behind the wearer and parallel bars or a frame in front.
