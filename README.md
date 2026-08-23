# Blind Person Ultrasonic Glove

A wearable obstacle-detection aid built around an ATmega328P. An HC-SR04
ultrasonic sensor measures distance to the nearest object, and the firmware
maps that distance to two simultaneous feedback channels:

- A buzzer that beeps faster as objects get closer
- A vibration motor (PWM-driven) that vibrates stronger as objects get closer

## Hardware

- ATmega328P, external 16MHz crystal
- HC-SR04 ultrasonic sensor (TRIG → PD2, ECHO → PD3)
- Buzzer on PB1
- Vibration motor via 2N2222 transistor, PWM on PD5 (Timer0 / OC0B)
- 1N4007 flyback diode across the motor
- 9V battery → 7805 regulator → 5V rail
- Custom PCB (see `/docs`)

## Build & flash

```bash
make          # compile
make run      # flash via USBasp
make fuse     # set fuses for external 16MHz crystal (only once, after verifying wiring)
make signature  # quick check that the programmer can talk to the chip
```

## Docs

- `docs/Blind_Person_Ultrasonic_Glove_Presentation.pptx` — project presentation
- `docs/Blind_Person_Ultrasonic_Glove_User_Manual.docx` — user manual

## License

MIT
"# blind-person-ultrasonic-glove" 
