CREATE DATABASE traffic_management;

USE traffic_management;

CREATE TABLE event_log (
    event_id INT AUTO_INCREMENT PRIMARY KEY,
    event_type VARCHAR(50) NOT NULL,
    event_source VARCHAR(50),
    event_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    description VARCHAR(255)
);

CREATE TABLE vehicle_detections (
    detection_id INT AUTO_INCREMENT PRIMARY KEY,
    event_id INT NOT NULL UNIQUE,
    direction ENUM('NS', 'EW') NOT NULL,
    detection_type VARCHAR(50) DEFAULT 'Vehicle detected',
    FOREIGN KEY (event_id)
        REFERENCES event_log(event_id)
);

CREATE TABLE pedestrian_requests (
    request_id INT AUTO_INCREMENT PRIMARY KEY,
    event_id INT NOT NULL UNIQUE,
    request_status ENUM('Received', 'Served', 'Cancelled')
        DEFAULT 'Received',
    FOREIGN KEY (event_id)
        REFERENCES event_log(event_id)
);

CREATE TABLE signal_history (
    history_id INT AUTO_INCREMENT PRIMARY KEY,
    event_id INT NOT NULL UNIQUE,
    signal_state VARCHAR(50) NOT NULL,
    duration_seconds INT,
    FOREIGN KEY (event_id)
        REFERENCES event_log(event_id)
);

CREATE TABLE system_alerts (
    alert_id INT AUTO_INCREMENT PRIMARY KEY,
    event_id INT NOT NULL UNIQUE,
    alert_type ENUM('Camera Failure', 'Emergency Stop') NOT NULL,
    alert_status ENUM('Active', 'Cleared') DEFAULT 'Active',
    resolved_at TIMESTAMP NULL,
    FOREIGN KEY (event_id)
        REFERENCES event_log(event_id)
);

CREATE TABLE reset_history (
    reset_id INT AUTO_INCREMENT PRIMARY KEY,
    event_id INT NOT NULL UNIQUE,
    reset_status ENUM('Accepted', 'Denied') NOT NULL,
    notes VARCHAR(255),
    FOREIGN KEY (event_id)
        REFERENCES event_log(event_id)
);

CREATE INDEX idx_event_time
ON event_log(event_time);

CREATE INDEX idx_event_type
ON event_log(event_type);

-- ---test---------------------

-- Insert a vehicle detection event
INSERT INTO event_log
(event_type, event_source, description)
VALUES
('Vehicle Detection', 'Camera NS', 'Vehicle detected in North-South direction');

-- Get the newly generated event ID
SET @event_id = LAST_INSERT_ID();

-- Insert the corresponding vehicle record
INSERT INTO vehicle_detections
(event_id, direction)
VALUES
(@event_id, 'NS');

-- ------------------------------------------------------------------------------------------

SELECT * FROM event_log;
SELECT * FROM vehicle_detections;
SELECT * FROM pedestrian_requests;
SELECT * FROM system_alerts;
SELECT * FROM reset_history;
SELECT * FROM signal_history;

-- -------------------------------------------------------------------------------------------------

SELECT *
FROM event_log
ORDER BY event_time DESC
LIMIT 5;

SELECT event_type, COUNT(*) AS total
FROM event_log
GROUP BY event_type;

SELECT SUM(duration_seconds) AS total_signal_duration
FROM signal_history;

SELECT AVG(duration_seconds) AS average_duration
FROM signal_history;

SELECT
    MAX(duration_seconds) AS longest_duration,
    MIN(duration_seconds) AS shortest_duration
FROM signal_history;

SELECT e.event_id, e.event_type, v.direction, e.event_time, e.description 
FROM event_log e 
JOIN vehicle_detections v ON e.event_id = v.event_id;

SELECT *
FROM signal_history
WHERE duration_seconds > (
    SELECT AVG(duration_seconds)
    FROM signal_history
);