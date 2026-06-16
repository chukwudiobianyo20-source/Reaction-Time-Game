# Reaction Speed Test

## Overview
The **Reaction Speed Test** is an embedded systems project developed for PIC microcontrollers that measures and displays user reaction times. The system uses LED indicators, push buttons, a potentiometer, and an LCD display to create an interactive reaction time testing experience.

## Features
- **Reaction Time Measurement**: Precisely measures reaction times using Timer1 interrupts
- **Dual Interface**: Both LCD display and UART serial communication (PuTTY) output
- **EEPROM Storage**: Stores welcome messages and test results in external EEPROM
- **Interactive Controls**:
  - Switch 1 (SW1): Reaction test trigger button
  - Switch 2 (SW2): Game restart/exit control
  - Potentiometer: Selects number of attempts and controls game flow
- **Visual Feedback**: Green (GO) and Red (READY/STOP) LED indicators
- **Serial Communication**: Full UART implementation for terminal interaction

## Hardware Requirements
- **Microcontroller**: PIC16F series (configured for 4MHz external crystal)
- **LCD Display**: 16x2 character LCD (8-bit mode)
- **LEDs**: 
  - Green LED (RC0) - GO indicator
  - Red LED (RC1) - READY/STOP indicator
- **Push Buttons**:
  - Switch 1 (RB0) - Reaction test trigger
  - Switch 2 (RB1) - Restart/exit game
- **Potentiometer**: Connected to RA2 for ADC input
- **EEPROM**: External I2C EEPROM (address 0xA0)
- **Serial**: UART connection for terminal communication

## Pin Configuration
| Component | Pin | Description |
|-----------|-----|-------------|
| SW1 | RB0 | Reaction trigger button |
| SW2 | RB1 | Game control button |
| LEDg | RC0 | Green LED indicator |
| LEDr | RC1 | Red LED indicator |
| POT | RA2 | Potentiometer input |
| LCD | PORTD | 8-bit LCD data interface |

## Software Components
### Main Functions
- `setup()`: Initializes all peripherals and system parameters
- `test()`: Core game logic measuring reaction time
- `startUp()`: Game initialization and user prompt
- `restart()`: Game restart/exit management
- `data2LCD()`: Displays results on LCD
- `writer()` / `reader()`: EEPROM read/write operations
- `send_A()` / `send_B()`: Serial communication functions

### Interrupt Service Routine
- Timer1 interrupt increments counter every 25ms for accurate timing

## How It Works
1. **Initialization**: System boots with welcome message displayed on LCD and sent via UART
2. **Ready State**: Red LED illuminates, user prompted to type 'r' via PuTTY
3. **Reaction Test**: 
   - Green LED turns on with "GO! GO! GO!" LCD display
   - Timer begins counting
   - User presses SW1 to stop timer
   - Reaction time calculated and displayed
4. **Results Display**: Time displayed on LCD (in milliseconds) and via serial
5. **Game Control**: 
   - Potentiometer right + SW2 = Restart game
   - Potentiometer left + SW2 = Exit game
