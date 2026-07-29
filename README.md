# robot-arm-can-opener

Four-DOF servo-driven robotic arm that autonomously opens a pull-tab can. An Arduino Uno drives four MG996R servos through a PCA9685 16-channel PWM driver, executing a pre-programmed hook, pull, and release sequence.

 
## How it works
 
The arm has four joints (base, shoulder, elbow, wrist), each driven by an MG996R servo on channels 12 through 15 of the PCA9685. The wrist mounts a custom 3D-printed hook tool that engages the can's pull-tab. A separate 3D-printed holder keeps the can fixed to the work surface during opening.
 
The main sequence (`opencan.ino`) runs in four phases:
 
**Approach and hook**

The arm drops the wrist into position over the tab, then closes the shoulder, elbow, and wrist together in a coordinated loop to slide the hook under the pull-tab.
 
**Open**

Once hooked, the shoulder lifts and the wrist rotates upward to pry the tab open. A second coordinated joint loop pulls the tab through its full range.
 
**Unhook**

After the tab is fully opened, the wrist and elbow back off together in small increments to release the hook without dragging on the tab.
 
**Return**

The arm returns to its initial pose, ready for the next run.
 
A photoresistor and LED are wired in as ambient light feedback, printing the reading over serial and toggling the LED based on a threshold.
 
## Sketches
 
**`opencan.ino`**
The full opening sequence. Send `0` over serial to run.
 
**`singlejoint.ino`**
Manual joint control utility for calibration. Prompts for a joint (0-3) and an angle (0-180) over serial and moves that single servo. Used to find the pulse ranges and safe angles for each joint before running the full sequence.
 
## Demo & Portfolio Page
 
> [Can-Opening Robot Arm](https://earllouisjr.github.io/projects/can-opener.html)
 
## Repository structure
 
```
├── opencan.ino          # Full opening sequence
└── singlejoint.ino      # Per-joint calibration utility
```
 
## Requirements
 
**Hardware**
- Arduino Uno (or equivalent)
- Adafruit PCA9685 16-channel PWM/servo driver
- 4x MG996R servos
- Photoresistor + LED (optional feedback)
- External 5-6V power supply for the servos (do not power from the Arduino 5V rail)
- 3D-printed arm parts and can holder
**Arduino libraries**
- `Wire` (built in)
- [`Adafruit_PWMServoDriver`](https://github.com/adafruit/Adafruit-PWM-Servo-Driver-Library)
## Usage
 
1. Wire the PCA9685 to the Arduino over I2C (SDA/SCL), and connect servos to channels 12-15
2. Attach the photoresistor to `A0` and the LED to pin `9` (optional)
3. Mount the arm and align the can holder so the pull-tab sits directly under the initial wrist position
4. Upload `singlejoint.ino` first and step each joint through its range to verify the pulse limits still match your build
5. Upload `opencan.ino`, open the serial monitor at 9600 baud, and send `0` to start the sequence
## Joint pulse ranges
 
Calibrated for this specific build. Re-tune with `sketch_apr29a.ino` if you rebuild or swap servos.
 
| Joint | Channel | Min pulse | Max pulse | Notes |
|-------|---------|-----------|-----------|-------|
| Base | 12 | 105 | 495 | 90° right to 90° left, mid ~300 |
| Shoulder | 13 | 140 | 510 | 90° back to 90° forward, straight up ~320 |
| Elbow | 14 | 150 | 525 | 90° forward to 90° back, straight up ~338 |
| Wrist | 15 | 100 | 500 | Mid ~300 |
 
## Notes
 
- PWM frequency is set to 50 Hz for standard analog servos
- Servo channels are offset by 12 in code (`channel + 12`) so joint indices 0-3 map cleanly to physical channels 12-15
- The opening sequence relies on precise timing between joints, motion is broken into small `delay()` steps rather than smooth interpolation
- MG996R servos draw significant current under load, undersized power supplies will cause the arm to reset mid-sequence
