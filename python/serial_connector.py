import serial
import mysql.connector
import time
from getpass import getpass

import python.database as db


# ---------------- DATABASE CONNECTION ----------------

def connect_database():

    username = input("MySQL username [root]: ").strip() or "root"
    password = getpass("Enter MySQL password: ")

    conn = mysql.connector.connect(
        host="127.0.0.1",
        user=username,
        password=password,
        database="traffic_management"
    )

    print("\nMySQL connected successfully!")
    return conn


# ---------------- EVENT PROCESSING ----------------

def process_message(conn, message, active_alerts, signal_data):

    message = message.strip()

    if not message:
        return

    event_type = None
    event_id = None

    # Vehicle detection
    if message == "NS vehicle detected":
        event_type = "VEHICLE_DETECTED"
        event_id = db.insert_event(conn, event_type, message)
        db.insert_vehicle(conn, event_id, "NS")

    elif message == "EW vehicle detected":
        event_type = "VEHICLE_DETECTED"
        event_id = db.insert_event(conn, event_type, message)
        db.insert_vehicle(conn, event_id, "EW")

    # Pedestrian request
    elif message == "Pedestrian request received":
        event_type = "PEDESTRIAN_REQUEST"
        event_id = db.insert_event(conn, event_type, message)
        db.insert_pedestrian(conn, event_id)

    # Camera failure
    elif message == "CAMERA FAILURE DETECTED":

        alert_type = "Camera Failure"

        if not active_alerts[alert_type]:
            event_id = db.insert_event(
                conn, "CAMERA_FAILURE", message
            )

            db.insert_alert(conn, event_id, alert_type)
            active_alerts[alert_type] = True
        else:
            return

    # Emergency stop
    elif message == "EMERGENCY STOP ACTIVATED":

        alert_type = "Emergency Stop"

        if not active_alerts[alert_type]:
            event_id = db.insert_event(
                conn, "EMERGENCY_STOP", message
            )

            db.insert_alert(conn, event_id, alert_type)
            active_alerts[alert_type] = True
        else:
            return

    # Manual reset accepted
    elif message == "MANUAL RESET ACCEPTED":

        event_id = db.insert_event(
            conn, "RESET_ACCEPTED", message
        )

        db.insert_reset(
            conn, event_id, "Accepted",
            "Operator manually accepted system reset"
        )

        db.clear_active_alerts(conn)

        active_alerts["Camera Failure"] = False
        active_alerts["Emergency Stop"] = False

    # Manual reset denied
    elif message == "MANUAL RESET DENIED":

        event_id = db.insert_event(
            conn, "RESET_DENIED", message
        )

        db.insert_reset(
            conn, event_id, "Denied",
            "Reset was denied by the controller"
        )

    # Signal state changes
    elif (
        message in [
            "NS GREEN",
            "NS YELLOW",
            "EW GREEN",
            "EW YELLOW",
            "PEDESTRIAN CROSSING"
        ]
        or message.startswith("ALL RED")
    ):

        if message == signal_data["state"]:
            return

        # Finish the previous signal state's duration
        if signal_data["event_id"] is not None:
            duration = int(
                time.monotonic() - signal_data["start"]
            )

            db.update_signal_duration(
                conn,
                signal_data["event_id"],
                duration
            )

        event_id = db.insert_event(
            conn, "SIGNAL_STATE", message
        )

        db.insert_signal(conn, event_id, message)

        signal_data["event_id"] = event_id
        signal_data["state"] = message
        signal_data["start"] = time.monotonic()

    else:
        # Ignore startup messages and informational messages
        print("Ignored:", message)
        return

    # Commit all related table entries together
    conn.commit()

    print("DATABASE SAVED:", message)


# ---------------- MAIN PROGRAM ----------------

def main():

    conn = None
    ser = None

    active_alerts = {
        "Camera Failure": False,
        "Emergency Stop": False
    }

    signal_data = {
        "event_id": None,
        "state": None,
        "start": None
    }

    try:

        conn = connect_database()

        ser = serial.serial_for_url(
            "rfc2217://localhost:4000",
            baudrate=9600,
            timeout=1
        )

        print("\nWokwi serial connection established!")
        print("Listening for Arduino events...\n")

        while True:

            line = ser.readline()

            if not line:
                continue

            message = line.decode(
                "utf-8", errors="replace"
            ).strip()

            if message:
                print("ARDUINO:", message)

                try:
                    process_message(
                        conn,
                        message,
                        active_alerts,
                        signal_data
                    )

                except Exception as error:
                    conn.rollback()
                    print("DATABASE ERROR:", error)

    except KeyboardInterrupt:
        print("\nProgram stopped by user.")

    except Exception as error:
        print("\nCONNECTION ERROR:", error)

    finally:

        if ser and ser.is_open:
            ser.close()

        if conn and conn.is_connected():
            conn.close()

        print("Connections closed.")


if __name__ == "__main__":
    main()