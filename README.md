# AVR PWM Speed Control with UART Feedback

A simple embedded project utilizing an ATmega microcontroller to control motor speed via PWM, based on an analog input read from the ADC. The system continuously reads the analog sensor value, adjusts the PWM duty cycle accordingly, and transmits the motor speed percentage over UART for real-time monitoring.

---

## Circuit Diagram

![Circuit Diagram](dc.png)

---

## Features

- **PWM Generation:** Fast PWM mode to control motor speed smoothly  
- **ADC Input:** Free-running mode with interrupt to capture analog sensor data continuously  
- **UART Communication:** Real-time speed data transmission at 9600 baud rate  
- **Interrupt-driven ADC:** Efficient and responsive ADC data handling  

---

## Hardware Setup

| Component        | Connection Details                    |
|------------------|-------------------------------------|
| Motor Driver VCC | **5V** (logic power supply)          |
| Motor Driver VS  | **12V** (motor power supply)         |
| PWM Output Pin   | PB3 (OC0 pin on ATmega)               |
| ADC Input Pin    | ADC0 (connected to analog sensor)    |
| UART TX Pin      | PD1 (Transmit data)                   |

> **Important:**  
> Ensure the motor driver’s VCC pin receives a **5V supply**, while the VS pin is powered by **12V** for proper operation and to prevent damage.

---

## Usage

1. Build and upload the firmware to the ATmega microcontroller.  
2. Connect the analog sensor to ADC0.  
3. Power the motor driver with the specified voltages.  
4. Use a serial terminal (e.g., PuTTY, TeraTerm) at 9600 baud to monitor the motor speed percentage in real time.

---

## Notes

- The PWM frequency and ADC sampling rate are set via timer and ADC prescalers for optimal balance between resolution and responsiveness.  
- This setup is ideal for basic motor speed control projects with feedback monitoring.

---
