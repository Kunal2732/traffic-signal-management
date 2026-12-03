import serial

try:
    ser = serial.serial_for_url(
        "rfc2217://localhost:4000",
        baudrate=9600,
        timeout=2
    )

    print("Connected to Wokwi successfully!")
    print("Waiting for Arduino messages...\n")

    while True:
        line = ser.readline().decode("utf-8", errors="replace").strip()

        if line:
            print("Arduino:", line)

except KeyboardInterrupt:
    print("\nSerial connection stopped.")

except Exception as e:
    print("Connection error:", e)

finally:
    if "ser" in locals() and ser.is_open:
        ser.close()
