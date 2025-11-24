// MG996R calibration
// centers servos on listed pins to 90 degrees at startup.

#include <Servo.h>

// pins to use for servos. Can be trimned as needed.
const uint8_t SERVO_PINS[] = {2, 3, 4, 5, 6, 7, 8, 9};
const uint8_t NUM_SERVOS = sizeof(SERVO_PINS) / sizeof(SERVO_PINS[0]);

// center pos(can tweak if mechanical center differs slightly)
const uint8_t CENTER_POS = 90; // degree

Servo servos[NUM_SERVOS];

void centerAll() {
	for (uint8_t i = 0; i < NUM_SERVOS; i++) {
		servos[i].write(CENTER_POS);
	}
}

void setup() {
	Serial.begin(115200);
	while (!Serial) {}
	Serial.println("Calibration starting...");
	for (uint8_t i = 0; i < NUM_SERVOS; i++) {
		servos[i].attach(SERVO_PINS[i]);
		servos[i].write(CENTER_POS);
	}
	delay(500); // allow all servos to settle once
	Serial.print("Servo pins: ");
	for (uint8_t i = 0; i < NUM_SERVOS; i++) {
		Serial.print(SERVO_PINS[i]);
		if ( i < NUM_SERVOS - 1) Serial.print(", ");
	}
	Serial.println();
	Serial.println("All listed pins now output center (90°). Send 'c' to re-center.");
}

void loop() {
	// serial commands
	if (Serial.available()) {
		char c = Serial.read();
		if (c == 'c' || c == 'C') {
			centerAll();
			Serial.println("Re-centered all servos. I use arch btw.");
		}
	}
}

