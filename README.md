<h2 align="center">SMART LAB GUARDIAN</h2>

<table align="center">
  <tr>
    <td align="center">
      <b>Block Diagram</b><br>
      <img src="proimages/block.png" width="450">
    </td>
    <td align="center">
      <b>Components</b><br>
      <img src="proimages/components.png" width="450">
    </td>
  </tr>
</table>

## 🔷 System Block Diagram

The Smart Lab Guardian system is designed using the LPC2148 microcontroller as its central processing unit. It receives inputs from multiple devices, processes them, and controls the output devices according to the programmed conditions.

### 🔹 Input Units
- **Keypad:** Used to provide user input and control system operations.
- **Emergency Switch:** Allows the user to trigger an emergency condition.
- **RTC Edit Switch:** Used to enter RTC date and time editing mode.
- **IR Receiver:** Receives signals from an IR remote for wireless control.

### 🔹 Processing Unit
- **LPC2148 Microcontroller:** Acts as the central controller, processes input signals, handles RTC operations, and manages the connected output devices.

### 🔹 Output Units
- **16×2 LCD Display:** Displays system status, date, time, and alert messages.
- **Device 1 (LED1):** Indicates the status of the first controlled device.
- **Device 2 (LED2):** Indicates the status of the second controlled device.
- **Buzzer:** Provides audible alerts during emergency conditions.

### ⚙️ Working Principle
The input devices send signals to the LPC2148 microcontroller. Based on the received inputs and programmed logic, the microcontroller processes the information and controls the LCD, LEDs, and buzzer accordingly. The RTC provides time-related information for system operations.


|==========================================================================|
|==========================================================================|

<h1 align="center">REAL TIME CLOCK</h1>
<p align="center">
  <img src="gifimages/rtc.png" width="500"
</p>

## ⏰ Real-Time Clock (RTC) Module

The RTC module is used to maintain accurate date and time information in the Smart Lab Guardian system. It helps the microcontroller track real-time information and supports time-based system operations.

### 🔹 Features
- Maintains current time, date, month, and year.
- Provides real-time clock information to the microcontroller.
- Supports date and time editing through the RTC Edit Switch.
- Helps display current date and time on the 16×2 LCD.
- Maintains timekeeping independently when supported by a backup battery.

### ⚙️ Working Principle
The RTC module continuously maintains time and date information. The LPC2148 microcontroller reads this information and displays it on the LCD. When the RTC Edit Switch is activated, the system enters RTC editing mode, allowing the user to modify the time and date.

**Interface:** LPC2148 Microcontroller


|==========================================================================|
|==========================================================================|

<h1 align="center">TSOP1738</h1>

<table align="center">
  <tr>
    <td align="center">
      <img src="proimages/TSOP%20With%20Remote.png" width="400">
    </td>
    <td align="center">
      <img src="proimages/TSOP1738%20Wth%20Remote.png" width="400">
    </td>
  </tr>
</table>


## 📡 IR Receiver Module

The IR Receiver module is used to receive wireless commands from an IR remote control in the Smart Lab Guardian system. It allows the user to control system operations remotely without requiring direct physical interaction.

### 🔹 Features
- Receives infrared signals from the remote control.
- Enables wireless control of connected devices.
- Provides remote input commands to the LPC2148 microcontroller.
- Reduces the need for manual switch operations.
- Supports convenient and user-friendly system control.

### ⚙️ Working Principle
When a button is pressed on the IR remote, it transmits an infrared signal. The IR Receiver detects this signal and sends the corresponding data to the LPC2148 microcontroller. The microcontroller decodes the received command and performs the assigned operation, such as controlling Device 1 or Device 2.

**Interface:** LPC2148 Microcontroller

**Communication:** Infrared (IR) Signal


|==========================================================================|
|==========================================================================|


<h1 align="center">16X2 LCD DISPLAY</h1>

<table align="center">
  <tr>
    <td align="center">
      <img src="proimages/lcd.png" width="400">
    </td>
    <td align="center">
      <img src="proimages/Pin%20Connections%20of%20LCD.png" width="400">
    </td>
  </tr>
</table>

## 📟 16×2 Alphanumeric LCD Display

The 16×2 Alphanumeric LCD is used as the primary visual output unit in the Smart Lab Guardian system. It provides real-time information about system operations, user inputs, and emergency conditions.

### 🔹 Features
- Displays system status and notifications.
- Shows current date and time received from the RTC module.
- Displays emergency warning messages.
- Provides feedback during RTC editing mode.
- Displays information related to device operations.
- Supports clear and user-friendly interaction.

### ⚙️ Working Principle
The LPC2148 microcontroller sends commands and data to the LCD to display the required information. Based on inputs received from the keypad, emergency switch, RTC edit switch, and IR receiver, the microcontroller updates the LCD with appropriate messages and system status.

**Interface:** LPC2148 Microcontroller

**Display:** 16 Characters × 2 Lines

**Communication:** 8-bit mode 


|==========================================================================|
|==========================================================================|


<h1 align="center">4X4 KEYPAD MATRIX</h1>

<table align="center">
  <tr>
    <td align="center">
      <img src="proimages/kpm.png" width="400">
    </td>
    <td align="center">
      <img src="proimages/Pin%20Connections%20of%20KPM.png" width="400">
    </td>
  </tr>
</table>

## 🔢 4×4 Matrix Keypad (KPM)

The 4×4 Matrix Keypad is used as a user input interface in the Smart Lab Guardian system. It allows users to enter commands and interact with the system through its 16 keys.

### 🔹 Features
- Consists of 4 rows and 4 columns (16 keys).
- Allows users to enter numeric and control inputs.
- Supports user interaction with system functions.
- Can be used for selecting different operations.
- Reduces the need for multiple individual push buttons.

### ⚙️ Working Principle
The keypad is interfaced with the LPC2148 microcontroller. When a key is pressed, the microcontroller scans the rows and columns to identify the pressed key. The detected key is processed according to the programmed logic to perform the corresponding operation in the Smart Lab Guardian system.

**Interface:** LPC2148 Microcontroller

**Key Configuration:** 4 Rows × 4 Columns

**Total Keys:** 16


|==========================================================================|
|==========================================================================|


<h2 align="center">LED</h2>

<table align="center">
  <tr>
    <td align="center">
      <b>LED</b><br>
      <img src="gifimages/led.png" width="350">
    </td>
    <td align="center">
      <b>Pin Connections</b><br>
      <img src="gifimages/Pin%20Connections%20of%20leds%20and%20buzzer.png" width="350">
    </td>
  </tr>
</table>

## 💡 Dual LED'S

Two LEDs are used as visual indicators in the Smart Lab Guardian system. They provide visual feedback about the operating status and different system conditions.

### 🔹 Features
- Uses two LEDs for visual indication.
- Provides individual control of both LEDs.
- Indicates different system operating conditions.
- Controlled independently through the LPC2148 GPIO pins.
- Provides quick visual feedback to the user.
- led1 will be dev1
- led2 will be dev2

### ⚙️ Working Principle
The two LEDs are connected to the GPIO pins of the LPC2148 microcontroller through current-limiting resistors. Based on the programmed conditions and received inputs, the microcontroller controls each LED independently by switching it ON or OFF.

**Interface:** LPC2148 Microcontroller

**Output Devices:** 2 LEDs

**Control:** GPIO Digital Output


|==========================================================================|
|==========================================================================|


<h1 align="center">BUZZER</h1>

<table align="center">
  <tr>
    <td align="center">
      <b>Buzzer</b><br>
      <img src="gifimages/buzzer.png" width="350">
    </td>
    <td align="center">
      <b>Pin Connections</b><br>
      <img src="gifimages/Pin%20Connections%20of%20leds%20and%20buzzer.png" width="350">
    </td>
  </tr>
</table>

## 🔔 Buzzer Alert System

The buzzer is used as an audio alert unit in the Smart Lab Guardian system. It provides audible warnings to notify users about emergency conditions and important system events.

### 🔹 Features
- Generates audible alert signals.
- Provides emergency notifications.
- Indicates important system conditions through sound.
- Controlled by the LPC2148 microcontroller.
- Supports timed beep operations.

### ⚙️ Working Principle
The buzzer is connected to a GPIO output pin of the LPC2148 microcontroller. When an emergency condition or a programmed alert event occurs, the microcontroller activates the buzzer. The buzzer produces an audible warning for the specified duration and switches OFF when the alert period is completed.

**Interface:** LPC2148 Microcontroller

**Output Device:** Buzzer

**Control:** GPIO Digital Output


|==========================================================================|
|==========================================================================|

<h1 align="center">PUSH BUTTONS</h1>

<table align="center">
  <tr>
    <td align="center">
      <b>Push Button</b><br>
      <img src="gifimages/pushbutton.png" width="350">
    </td>
    <td align="center">
      <b>Pin Connections</b><br>
      <img src="gifimages/Pin%20Connections%20of%20External%20Interrupts.png" width="350">
    </td>
  </tr>
</table>

## 🔘 Dual Push Button Interface Using External Interrupts

Two push buttons are interfaced with the LPC2148 microcontroller using external interrupt pins. This allows the system to respond immediately to button presses without continuously polling the input pins.

### 🔹 Features
- Uses two push buttons as external interrupt inputs.
- Provides interrupt-based input handling.
- Avoids continuous polling of push buttons.
- Enables quick response to user actions.
- Supports independent interrupt operations.

### ⚙️ Working Principle
The two push buttons are connected to the external interrupt pins of the LPC2148 microcontroller. When a button is pressed, it generates an external interrupt request. The microcontroller executes the corresponding Interrupt Service Routine (ISR) and sets the appropriate software flag.

- **Push Button 1 – RTC Edit and LAB EDIT:** Generates an external interrupt to activate RTC editing mode and LAB editing mode.
- **Push Button 2 – Emergency:** Generates an external interrupt to trigger the emergency condition.

The main program checks the respective flags and performs the required operations.

### 🔧 Interrupt Configuration
- **Controller:** LPC2148
- **Input Devices:** 2 Push Buttons
- **Mechanism:** External Hardware Interrupts
- **Processing:** Interrupt Service Routines (ISR)
- **Communication:** GPIO / External Interrupt Interface


|==========================================================================|
|==========================================================================|
## 💻 Flash Magic – Microcontroller Programming Tool

Flash Magic is a Windows-based software tool used to program and flash firmware into NXP LPC microcontrollers such as LPC2148 through UART communication.

<p align="center">
  <img src="proimages/flashmagic.png" width="500">
</p>

### 🔹 Features
- Supports programming of LPC2148 microcontrollers.
- Downloads compiled HEX files into flash memory.
- Supports flash memory erasing before programming.
- Provides firmware verification after programming.
- Allows configuration of COM port and baud rate.
- Simplifies firmware uploading and updating.

### ⚙️ Working Principle
The embedded C program is developed and compiled using Keil µVision to generate a HEX file. Flash Magic is then used to transfer this HEX file to the LPC2148 microcontroller through the UART interface. The existing flash memory can be erased before programming, and the programmed data can be verified to ensure successful firmware uploading.

### 🔹 Role in Smart Lab Guardian
Flash Magic is used to upload the compiled firmware into the LPC2148 microcontroller. It helps in programming, testing, and updating the project firmware during development.



|==========================================================================|
|==========================================================================|
<h1 align="center">TOTAL CONNECTIONS</h1>
<p align="center">
  <img src="proimages/Total Pin Connections.png" width="500">
</p>


|==========================================================================|
|==========================================================================|

## 🔄 Working Flowchart

              SYSTEM START
                   │
                   ▼
          LPC2148 Initialization
                   │
                   ▼
        Initialize All Peripherals
                   │
                   ▼
          User Authentication
                   │
                   ▼
              Keypad Input
                   │
                   ▼
         Password Verification
                   │
          ┌────────┴────────┐
          ▼                 ▼
       Correct           Incorrect
       Password          Password
          │                 │
          ▼                 ▼
     Grant Access      Count Attempts
          │                 │
          ▼                 ▼
     LCD Display       3 Attempts?
          │                 │
          │              YES ▼
          │           Buzzer Alert
          │                 │
          └────────┬────────┘
                   │
                   ▼
          RTC Time & Date
                   │
                   ▼
          Monitor User Inputs
                   │
        ┌──────────┼───────────┐
        ▼          ▼           ▼
    RTC Edit   IR Remote   Emergency
     Button    Commands     Button
        │          │           │
        ▼          ▼           ▼
    Update RTC  Decode RC5  Emergency
    Time/Date   Commands      Alert
        │          │           │
        └──────────┼───────────┘
                   │
                   ▼
           LCD / LED / Buzzer
             Output Control
                   │
                   ▼
           Repeat Monitoring
                   │
                   └──────► Continue



|==========================================================================|
|==========================================================================|



## 🔧 Hardware Specifications

\<table align="center">   \<tr>     \<th>S.No.\</th>     \<th>Hardware Component\</th>     \<th>Specifications\</th>   \</tr>   \<tr>\<td align="center">1\</td>\<td>Microcontroller\</td>\<td>LPC2148 (ARM7TDMI-S, 32-bit)\</td>\</tr>   \<tr>\<td align="center">2\</td>\<td>RTC\</td>\<td>On-chip Real-Time Clock\</td>\</tr>   \<tr>\<td align="center">3\</td>\<td>LCD\</td>\<td>16×2 Alphanumeric LCD\</td>\</tr>   \<tr>\<td align="center">4\</td>\<td>Keypad\</td>\<td>4×4 Matrix Keypad\</td>\</tr>   \<tr>\<td align="center">5\</td>\<td>IR Receiver\</td>\<td>TSOP1738 (38 kHz)\</td>\</tr>   \<tr>\<td align="center">6\</td>\<td>IR Remote\</td>\<td>RC5 Protocol Compatible\</td>\</tr>   \<tr>\<td align="center">7\</td>\<td>Push Buttons\</td>\<td>2 (External Interrupts)\</td>\</tr>   \<tr>\<td align="center">8\</td>\<td>LEDs\</td>\<td>2 (Status Indication)\</td>\</tr>   \<tr>\<td align="center">9\</td>\<td>Buzzer\</td>\<td>Active Buzzer\</td>\</tr>   \<tr>\<td align="center">10\</td>\<td>Resistors\</td>\<td>330 Ω\</td>\</tr>   \<tr>\<td align="center">11\</td>\<td>Power Supply\</td>\<td>Regulated Power Supply\</td>\</tr> \</table>



|==========================================================================|
|==========================================================================|



## 💻 Software Specifications

\<table align="center">
&#x20; \<tr>
&#x20;   \<th>S.No.\</th>
&#x20;   \<th>Software / Tool\</th>
&#x20;   \<th>Purpose\</th>
&#x20; \</tr>
&#x20; \<tr>\<td align="center">1\</td>\<td>Keil µVision\</td>\<td>Embedded C Programming\</td>\</tr>
&#x20; \<tr>\<td align="center">2\</td>\<td>Proteus\</td>\<td>Circuit Design and Simulation\</td>\</tr>
&#x20; \<tr>\<td align="center">3\</td>\<td>Flash Magic\</td>\<td>Microcontroller Programming\</td>\</tr>
&#x20; \<tr>\<td align="center">4\</td>\<td>Embedded C\</td>\<td>Firmware Development\</td>\</tr>
&#x20; \<tr>\<td align="center">5\</td>\<td>GitHub\</td>\<td>Project Hosting and Documentation\</td>\</tr>
\</table>


|==========================================================================|
|==========================================================================|



## ✅ Advantages of Smart Lab Guardian

- **Enhanced Security:** Helps protect laboratory resources and equipment from unauthorized access.
- **Password-Based Access:** Provides secure access using a password entered through a 4×4 matrix keypad.
- **Real-Time Clock:** Displays accurate time and date using the LPC2148's built-in RTC.
- **Emergency Alert System:** Activates a buzzer to notify users during emergency situations.
- **Visual Indications:** Uses LEDs to indicate system status and different operating conditions.
- **IR Remote Control:** Supports remote operation using an IR receiver (TSOP1738) and an IR remote.
- **User-Friendly Interface:** Displays system information, time, date, and menu options through a 16×2 LCD.
- **Interrupt-Based Control:** Uses external interrupts for quick and efficient push-button response.
- **Reduced Human Intervention:** Automates monitoring and alert operations, reducing the need for continuous manual supervision.
- **Cost-Effective Design:** Uses commonly available electronic components, making the system economical and easy to implement.
- **Reliable Operation:** Combines multiple hardware modules with an LPC2148 microcontroller for efficient system management.

### 🎯 Overall Benefit

Smart Lab Guardian provides an efficient, secure, and user-friendly laboratory monitoring and access-control solution by integrating real-time monitoring, password protection, IR remote operation, and emergency alert mechanisms.



|==========================================================================|
|==========================================================================|


## 🚀 Applications of Smart Lab Guardian

- **Educational Institutions:** Can be used in college laboratories to improve security and monitor laboratory access.
- **Computer Laboratories:** Helps manage access to computer labs and protect valuable computer equipment.
- **Electronics Laboratories:** Suitable for securing electronic components, instruments, and testing equipment.
- **Research Laboratories:** Can be adapted to monitor access to research facilities and sensitive equipment.
- **Industrial Laboratories:** Can be used in industrial testing and development laboratories for basic access control.
- **Technical Training Centers:** Helps manage laboratory access in technical institutes and training facilities.
- **Equipment Storage Rooms:** Can be adapted to restrict unauthorized access to valuable tools and equipment.
- **Restricted Access Areas:** Can be implemented in rooms where controlled access and emergency alerts are required.
- **Monitoring and Alert Systems:** Can be adapted for applications requiring real-time clock monitoring, visual indications, and buzzer alerts.


|==========================================================================|
|==========================================================================|


## 🔮 Future Scope

- **RFID-Based Authentication:** Integrate RFID cards to provide an additional secure access method.
- **Biometric Authentication:** Implement fingerprint or facial recognition for improved security.
- **IoT Integration:** Connect the system to the internet for remote monitoring and control.
- **Mobile Application:** Develop a mobile app to monitor laboratory status and receive alerts.
- **Cloud-Based Data Storage:** Store access records, emergency events, and activity logs in the cloud.
- **SMS and Email Alerts:** Send instant notifications to authorized personnel during emergency situations.
- **Advanced Access Management:** Introduce multiple user accounts with different access permissions.
- **Camera Integration:** Add surveillance cameras to monitor laboratory activities.
- **Power Backup:** Integrate a rechargeable battery system to ensure continuous operation during power failures.
- **Automated Reporting:** Generate daily and monthly reports of laboratory access and system activities.

### 🎯 Future Enhancement Goal

The system can be upgraded into a fully automated, IoT-enabled smart laboratory security system with advanced authentication, remote monitoring, and real-time notifications.







