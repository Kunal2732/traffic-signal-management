# Traffic Signal Management System

An Arduino-based traffic signal management simulation designed to control a two-road intersection with simulated vehicle detection, pedestrian requests, emergency handling, fault management, and MySQL database event logging.

## Overview

The Traffic Signal Management System simulates traffic control at a two-road intersection:

- North-South (NS)
- East-West (EW)

The system uses an Arduino Uno to control traffic lights and a 16×2 I2C LCD to display signal states and countdown timers.

Python handles serial communication between the Arduino simulation and a MySQL database. Traffic events, signal history, pedestrian requests, system alerts, and reset activities are stored in the database.

## Features

- Two-road traffic signal control
- Automatic signal state transitions
- Simulated vehicle detection
- Extended green time based on vehicle demand
- Pedestrian crossing requests
- Emergency stop functionality
- Camera fault simulation
- Safe mode with both roads set to RED
- Manual fault reset
- LCD signal status and countdown
- Python-based serial communication
- MySQL event logging and history management

## Technologies Used

| Technology | Purpose |
|---|---|
| Arduino Uno | Traffic signal controller |
| Arduino C++ | Embedded programming |
| Wokwi | Circuit simulation |
| Python | Serial communication and database integration |
| PySerial | Serial interface |
| MySQL | Database management |
| MySQL Connector/Python | Database connectivity |
| LiquidCrystal_I2C | LCD interface |

## Hardware Components

The following components are used in the Wokwi simulation:

- Arduino Uno
- Six LEDs (red, yellow, and green for each road)
- Six push buttons
- 16×2 I2C LCD
- Breadboard
- Jumper wires
- 220 Ω resistors

### Pin Configuration

| Component | Arduino Pin |
|---|---|
| NS Red LED | D2 |
| NS Yellow LED | D3 |
| NS Green LED | D4 |
| EW Red LED | D5 |
| EW Yellow LED | D6 |
| EW Green LED | D7 |
| NS Vehicle Detection | D8 |
| EW Vehicle Detection | D9 |
| Pedestrian Request | D10 |
| Camera Fault | D11 |
| Emergency Stop | D12 |
| Manual Reset | D13 |
| LCD SDA | A4 |
| LCD SCL | A5 |

LCD I2C address: `0x27`

## System Architecture

1. Arduino controls the traffic signal states.
2. Push buttons simulate vehicle detection, pedestrian requests, and fault inputs.
3. The LCD displays the current signal status and countdown.
4. Arduino sends event messages through the serial interface.
5. Python receives and processes supported serial messages.
6. MySQL stores the recorded events and related information.

## Traffic Signal Operation

The system uses the following operating states:

- ALL_RED_TO_NS
- NS_GO
- NS_YELLOW_STATE
- ALL_RED_TO_EW
- EW_GO
- EW_YELLOW_STATE
- ALL_RED_TO_PED
- PEDESTRIAN

### Safety Features

- Both roads are not allowed to receive GREEN signals simultaneously.
- Emergency stop has the highest priority.
- Camera fault conditions activate a safe mode.
- Both roads remain RED during an active fault or emergency stop.
- Manual reset is required after the fault or emergency input is released.
- Reset is denied while the fault or emergency input remains active.

## Database

Database name: `traffic_management`

The project uses six MySQL tables:

| Table | Purpose |
|---|---|
| event_log | Stores general system events |
| vehicle_detections | Stores vehicle detection events |
| pedestrian_requests | Stores pedestrian request information |
| signal_history | Stores traffic signal state history |
| system_alerts | Stores camera fault and emergency alerts |
| reset_history | Stores manual reset attempts |

The child tables use `event_id` as a foreign key referencing the main `event_log` table.

## Project Structure

```text
traffic-signal-management/
│
├── Arduino/
│   ├── Arduino.ino
│   ├── diagram.json
│   ├── libraries.txt
│   └── wokwi.toml
│
├── database/
│   └── Traffic Signal Management.sql
│
├── python/
│   ├── database.py
│   ├── serial_connector.py
│   └── serial_test.py
│
├── Screenshots/
│
├── README.md
├── LICENSE
├── .gitignore
└── .gitattributes
```

## Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/Kunal2732/traffic-signal-management.git
```

Open the cloned project folder in Visual Studio Code.

### 2. Install Required Software

Install the following:

- Visual Studio Code
- Wokwi Simulator extension for VS Code
- Python
- MySQL Server
- MySQL Workbench (recommended)
- A compatible Arduino compilation toolchain

The Wokwi VS Code extension requires compiled Arduino firmware. It does not compile the Arduino sketch by itself.

### 3. Install Python Dependencies

Open a terminal in the project directory and run:

```powershell
py -m pip install pyserial mysql-connector-python
```

Verify the libraries:

```powershell
py -c "import serial, mysql.connector; print('Python libraries installed successfully')"
```

### 4. Configure the MySQL Database

1. Start MySQL Server.
2. Open MySQL Workbench.
3. Connect to your MySQL server.
4. Open `database/Traffic Signal Management.sql`.
5. Execute the SQL script to create the database and tables.
6. Verify that the `traffic_management` database and its six tables have been created.

### 5. Configure Database Connection

Open:

```text
python/serial_connector.py
```

Review the database connection settings and ensure they match your local MySQL configuration.

The script uses database credentials to establish the connection. Keep your credentials private and never commit passwords or other secrets to GitHub.

### 6. Compile and Start the Wokwi Simulation

1. Open the `Arduino` folder in VS Code.
2. Ensure the Arduino source file is named `Arduino.ino`.
3. Ensure the `diagram.json`, `libraries.txt`, and `wokwi.toml` files are present.
4. Compile the Arduino sketch using a compatible Arduino build toolchain.
5. Generate the firmware files in the `Arduino/build/` directory.
6. Confirm that the firmware filenames match the paths specified in `wokwi.toml`.
7. Open the Command Palette using `Ctrl + Shift + P`.
8. Select `Wokwi: Start Simulator`.

The expected firmware paths in `wokwi.toml` are:

```toml
[wokwi]
version = 1
firmware = "build/Arduino.ino.hex"
elf = "build/Arduino.ino.elf"
rfc2217ServerPort = 4000
```

The `build` directory contains generated firmware and does not need to be uploaded to GitHub.

### 7. Start Python Serial Communication

Once the Wokwi simulation is running, open a separate terminal in the project directory.

Run:

```powershell
py python/serial_connector.py
```

Enter the MySQL password when prompted.

The Python connector communicates with the Wokwi simulation through the RFC2217 serial connection configured on port `4000`.

Keep the Wokwi simulation running while testing serial communication.

### 8. Test Serial Communication Separately

To test the serial connection independently, run:

```powershell
py python/serial_test.py
```

## Testing

The following scenarios can be tested using the Wokwi simulation:

- Normal North-South and East-West signal transitions
- Vehicle detection input
- Extended green time
- Pedestrian crossing request
- Camera fault condition
- Emergency stop
- Manual reset
- LCD signal state and countdown
- Python serial communication
- MySQL event logging

To inspect recorded database events, execute:

```sql
USE traffic_management;

SELECT *
FROM event_log
ORDER BY event_id DESC;
```

To inspect signal history:

```sql
SELECT *
FROM signal_history;
```

To inspect system alerts:

```sql
SELECT *
FROM system_alerts;
```

## Screenshots

The `Screenshots` folder contains project screenshots showing:

- Circuit overview
- Working traffic signal simulation
- Camera failure handling
- Emergency stop
- Pedestrian request
- Serial output
- Database output

## Important Notes and Limitations

- This project is a simulation/prototype and is not designed for direct deployment at a real traffic intersection.
- Vehicle detection is simulated using push buttons.
- Camera fault detection is also simulated using a push button.
- Actual cameras, computer vision, and image processing are not implemented.
- Wokwi is used for Arduino circuit simulation rather than a physical traffic signal installation.
- Python processes supported serial messages and stores corresponding information in MySQL.
- The project depends on a running MySQL server and an active Wokwi simulation for integrated testing.

## Future Improvements

- Real camera integration
- Computer vision-based vehicle detection
- Adaptive traffic signal timing
- Emergency vehicle prioritization
- Web-based monitoring dashboard
- Improved event synchronization and fault reporting

## Author

Developed by **Kunal Goyal** as a personal embedded systems and database integration project.

## License

This project is licensed under the MIT License.

See the `LICENSE` file for details.