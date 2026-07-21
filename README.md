# ATM Interface Simulation using Arduino

An Arduino-based ATM interface simulation developed in **Tinkercad** using **Embedded C**. This project simulates the core functionality of an Automated Teller Machine (ATM) through a menu-driven interface using an Arduino Uno, 16×2 LCD, 4×4 keypad, and buzzer.

> **Note:** Since Tinkercad does not support an actual ATM card reader, a **push button** is used to simulate ATM card insertion.

---

## 🔗 Live Simulation

**Tinkercad Project:**  
👉 [Open ATM Simulation] https://www.tinkercad.com/things/5ZxM5LAE6FP-atm-simulation/editel?sharecode=WdStW0EmFzHGzSb8M2_8E-Gqwub9FMAn5mCgr2srkdc

---

# Project Overview

This project demonstrates the working principles of an ATM system by implementing user authentication, menu navigation, and banking transactions in a simulated embedded environment. The project focuses on embedded programming logic, peripheral interfacing, and user interaction.

---

# How the System Works

### 1. Card Insertion

A **push button** is used to simulate ATM card insertion.

- Pressing the push button activates the ATM.
- The LCD displays the welcome screen.
- The system then prompts the user to enter a PIN.

---

### 2. PIN Authentication

The user enters a predefined PIN using the **4×4 matrix keypad**.

- Correct PIN → Access granted.
- Incorrect PIN → Error message displayed.
- The user can retry entering the PIN.

---

### 3. Main Menu

After successful authentication, the LCD displays the following options:

```
1 → Check Balance
2 → Withdraw Money
3 → Deposit Money
4 → Mini Statement
5 → PIN Reset
```

Navigation is performed using the keypad.

---

### 4. Banking Operations

#### Check Balance

Displays the current account balance.

#### Withdraw Money

- User enters the withdrawal amount.
- Balance is verified.
- If sufficient funds are available, the amount is deducted.
- Updated balance is displayed.

#### Deposit Money

- User enters the deposit amount.
- Balance is updated accordingly.
- New balance is displayed.

#### Mini Statement

Displays recent transaction records.

Navigation within the statement screen:

```
8 → Next Record
2 → Previous Record
```

#### PIN Reset

Allows the user to change the existing PIN after successful authentication.

---

### Navigation Keys

```
A → Return to Main Menu
B → Delete Last Digit
# → Confirm / Enter
D → Exit Current Operation
```

---

### Audible Feedback

A piezo buzzer provides feedback during:

- Keypad input
- Successful operations
- Invalid entries
- Error notifications

---

# Features

- ATM Card Insertion Simulation
- PIN Authentication
- Menu-Driven User Interface
- Balance Enquiry
- Cash Withdrawal
- Cash Deposit
- Mini Statement
- PIN Reset
- LCD Display Interface
- Keypad Navigation
- Buzzer Feedback
- Embedded C Programming

---

# Components Used

- Arduino Uno
- 16×2 LCD Display
- 4×4 Matrix Keypad
- Push Button (Card Simulation)
- Piezo Buzzer
- Potentiometer
- Breadboard
- Jumper Wires

---

# Technologies Used

- Arduino IDE
- Embedded C
- Tinkercad

---

# Project Structure

```text
ATM_Interface_Simulation
│
├── Images
│   ├── Circuit_Diagram.png
│   ├── Welcome_Screen.png
│   ├── Main_Menu.png
│   ├── Balance_Enquiry.png
│   ├── Withdraw_Menu.png
│   ├── Deposit_Menu.png
│   ├── Mini_Statement.png
│   └── PIN_Reset.png
│
├── ATM_Interface_Simulation.ino
├── ATM_Interface_Simulation.brd
└── README.md
```

---

# Screenshots

## Circuit Diagram

![Circuit Diagram](Images/Circuit_Diagram.png)

## Welcome Screen

![Welcome Screen](Images/Welcome_Screen.png)

## Main Menu

![Main Menu](Images/Main_Menu.png)

---

# Future Improvements

- RFID/NFC card authentication
- Fingerprint authentication
- EEPROM-based persistent storage
- Multiple user accounts
- SD Card transaction logging
- GSM notification support
- IoT-enabled banking interface

---

# Skills Demonstrated

- Embedded C Programming
- Arduino Programming
- Peripheral Interfacing
- LCD Programming
- Matrix Keypad Interfacing
- Menu-Driven Embedded Systems
- Input Validation
- Embedded System Design
- Tinkercad Simulation

---

## Author

**Rincy Menezes**
