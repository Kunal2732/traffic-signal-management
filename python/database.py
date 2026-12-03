def insert_event(conn, event_type, description):
    cursor = conn.cursor()

    cursor.execute(
        """
        INSERT INTO event_log
        (event_type, event_source, description)
        VALUES (%s, %s, %s)
        """,
        (event_type, "Arduino", description)
    )

    event_id = cursor.lastrowid
    cursor.close()
    return event_id


def insert_vehicle(conn, event_id, direction):
    cursor = conn.cursor()

    cursor.execute(
        """
        INSERT INTO vehicle_detections
        (event_id, direction, detection_type)
        VALUES (%s, %s, %s)
        """,
        (event_id, direction, "Vehicle detected")
    )

    cursor.close()


def insert_pedestrian(conn, event_id):
    cursor = conn.cursor()

    cursor.execute(
        """
        INSERT INTO pedestrian_requests
        (event_id, request_status)
        VALUES (%s, %s)
        """,
        (event_id, "Received")
    )

    cursor.close()


def insert_alert(conn, event_id, alert_type):
    cursor = conn.cursor()

    cursor.execute(
        """
        INSERT INTO system_alerts
        (event_id, alert_type, alert_status)
        VALUES (%s, %s, %s)
        """,
        (event_id, alert_type, "Active")
    )

    cursor.close()


def insert_reset(conn, event_id, status, notes):
    cursor = conn.cursor()

    cursor.execute(
        """
        INSERT INTO reset_history
        (event_id, reset_status, notes)
        VALUES (%s, %s, %s)
        """,
        (event_id, status, notes)
    )

    cursor.close()


def insert_signal(conn, event_id, signal_state):
    cursor = conn.cursor()

    cursor.execute(
        """
        INSERT INTO signal_history
        (event_id, signal_state, duration_seconds)
        VALUES (%s, %s, NULL)
        """,
        (event_id, signal_state)
    )

    cursor.close()


def update_signal_duration(conn, event_id, duration):
    cursor = conn.cursor()

    cursor.execute(
        """
        UPDATE signal_history
        SET duration_seconds = %s
        WHERE event_id = %s
        """,
        (duration, event_id)
    )

    cursor.close()


def clear_active_alerts(conn):
    cursor = conn.cursor()

    cursor.execute(
        """
        UPDATE system_alerts
        SET alert_status = 'Cleared',
            resolved_at = CURRENT_TIMESTAMP
        WHERE alert_status = 'Active'
        """
    )

    cursor.close()