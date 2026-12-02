# Smart Water Leakage Detection System

## Project Overview
The Smart Water Leakage Detection System is an IoT-based project designed to detect water leakage by comparing input and output water flow rates.

The system uses an ESP32 microcontroller and two YF-S201 flow sensors to monitor water flow. When the difference between input and output flow exceeds a predefined threshold, the system identifies a possible leakage and activates an alert.

## Objectives
- Monitor input and output water flow.
- Detect possible water leakage.
- Display flow readings and warning messages on an LCD.
- Send sensor readings to a cloud database.
- Monitor water flow and leakage status through a web dashboard.

## Hardware Requirements
- ESP32 Development Board
- 2 × YF-S201 Flow Sensors
- 16×2 I2C LCD Display
- Active Buzzer
- Water Pump / Motor
- Connecting Wires
- Water Pipes

## Software and Technologies
- Arduino IDE
- Embedded C / Arduino Programming
- HTML, CSS and JavaScript (Web Application)
- ESP32 Wi-Fi Connectivity
- Supabase Database

## Working Principle
1. The input flow sensor measures the incoming water flow.
2. The output flow sensor measures the outgoing water flow.
3. ESP32 compares both readings.
4. If the difference exceeds the defined threshold, the system identifies a possible leakage.
5. The LCD displays a leakage warning and the buzzer activates.
6. Sensor readings and leakage status are sent to the cloud for dashboard monitoring.

## Folder Structure
- `Arduino` – ESP32 source code.
- `Documentation` – Individual project report.
- `Web Screenshot of water leakage detection` – Dashboard and project screenshots.
- `Web-Application` – Website source code.

## Future Enhancements
- AI-based water consumption prediction.
- Exact leakage location identification.
- Expansion to multiple wards.
- Advanced water usage analytics.

## Project Author
**DINESH S**

Thiagarajar College of Engineering, Madurai

Academic Year: 2026–2027

## Project Status
Prototype developed for water flow monitoring and leakage detection.