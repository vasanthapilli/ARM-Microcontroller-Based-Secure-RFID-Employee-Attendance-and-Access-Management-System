# ARM Controller Based Secure RFID Employee Attendance and Access Management System

## Project Overview
The ARM Controller Based Secure RFID Employee Attendance and Access Management System is an embedded system developed to make employee attendance tracking easier, faster, and more reliable. The system uses the LPC2129 ARM7 microcontroller as its main controller, an EM-18 RFID reader to identify employees through their unique RFID cards, and a DS3231 Real-Time Clock (RTC) module to maintain accurate date and time information.

When an employee scans their RFID card, the EM-18 reader reads the card number and sends it to the LPC2129 for processing. The system uses the date and time from the RTC module to record attendance details, including employee In-Time and Out-Time. The attendance information can then be sent to a Linux system through UART serial communication for monitoring and storage.

The main aim of this project is to reduce manual attendance work, minimize recording errors, and provide a convenient way to monitor employee entry and exit. It demonstrates the use of embedded systems, RFID technology, real-time clock interfacing, and serial communication.

## Hardware Requirements
- LPC2129 ARM7 Microcontroller
- EM-18 RFID Reader
- RFID Cards
- DS3231 RTC Module
- LCD Display

## Software Requirements
- Embedded C
- Keil µVision
- Flash Magic
- Linux C Programming
- GCC Compiler

## Working Principle
1. Employee scans the RFID card.
2. EM-18 reads the unique card ID.
3. LPC2129 processes the RFID data.
4. DS3231 provides the current date and time.
5. Attendance is recorded with In-Time and Out-Time.
6. Data is transmitted to Linux through UART communication.

## Features
- RFID-based employee identification.
- Automatic attendance recording.
- Real-time date and time monitoring.
- Employee entry and exit tracking.
- Secure access management.

## Team Members
1. **P. Vasantha Lakshmi** – V25BE11p6
2. **Shanmathi** – V25BE11S12

## Conclusion
This project provides an efficient and automated employee attendance system using ARM controller and RFID technology, reducing manual work and improving attendance management.

**Technologies:** Embedded C, ARM7, LPC2129, EM-18 RFID, DS3231 RTC, Linux.
