// MG996R calibration sketch for Arduino Mega
// centers to 90 degrees.

#include <Servo.h>

// single servo on pin 2
const uint8_t CANDIDATE_PINS[] = {2};
const uint8_t NUM_PINS = sizeof(CANDIDATE_PINS) / sizeof(CANDIDATE_PINS[0]);

// center position (can tweak)
const uint8_t CENTER_POS = 90;

//time for pins not yet to becalibrated (ms)
const unsigned long ATTACH_INTERVAL = 3000;

struct ServoSlot {
	uint8_t pin;
	Servo servo;
	bool attached;
	unsigned long lastAttempt;
};

ServoSlot slots[NUM_PINS];

void centerAllAttached() {
	for (uint8_t i = 0; i < NUM_PINS; i++) {
		if (slots[i].attached) {
			slots[i].servo.write(CENTER_POS);
		}
	}
}

void setup() {
	Serial.begin(115200);
	while (!Serial) {}
	Serial.println("MG996R Auto-Center Calibration Starting...");
	for (uint8_t i = 0; i < NUM_PINS; i++) {
		slots[i].pin = CANDIDATE_PINS[i];
		// center on startup calibration
		slots[i].servo.attach(slots[i].pin);
		slots[i].servo.write(CENTER_POS);
		delay(300); // brief settle per servo (adjust/remove for speed)
		slots[i].attached = true; // mark as attached; hot-plugging will already output center pulses.
		slots[i].lastAttempt = millis();
	}
	Serial.print("Candidate pins: ");
	for (uint8_t i = 0; i < NUM_PINS; i++) {
		Serial.print(slots[i].pin);
		if ( i < NUM_PINS - 1) Serial.print(", ");
	}
	Serial.println();
	Serial.println("Initial calibration complete. All listed pins now output center pulse. I use arch btw");
	Serial.println("If you plug a servo later into a listed pin it will immediately sit at center. I use arch btw");
	Serial.println("Send 'c' over serial to re-center all attached servos. I use arch btw");
}

void loop() {
	unsigned long now = millis();

	// Periodically attempt to attach servos on pins not yet attached.
	for (uint8_t i = 0; i < NUM_PINS; i++) {
		if (!slots[i].attached && (now - slots[i].lastAttempt >= ATTACH_INTERVAL)) {
			slots[i].lastAttempt = now;
			// Attempt attach
			slots[i].servo.attach(slots[i].pin);
			// Immediately center
			slots[i].servo.write(CENTER_POS);
			delay(500); // brief settle
			// Assume success; hobby servo presence cannot be verified directly
			slots[i].attached = true;
			Serial.print("Centered servo on pin ");
			Serial.println(slots[i].pin);
		}
	}

	// Serial commands
	if (Serial.available()) {
		char c = Serial.read();
		if (c == 'c' || c == 'C') {
			centerAllAttached();
			Serial.println("Re-centered all attached servos.");
		}
	}
}
