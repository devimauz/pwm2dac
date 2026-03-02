// Converts two incoming PWM signals on A0/A1 to analog voltages via dual MCP4725 DACs.
// Each DAC mirrors the duty cycle it measures so 0-100% duty becomes 0-4095 code.

#include <Wire.h>
#include <Adafruit_MCP4725.h>

constexpr uint8_t kPwmInput0 = A0;
constexpr uint8_t kPwmInput1 = A1;
constexpr uint32_t kPulseTimeoutUs = 25000UL; // adjust if PWM frequency is below ~40 Hz

constexpr uint8_t kDacAddress0 = 0x60; // tie A0 pin of first MCP4725 to GND
constexpr uint8_t kDacAddress1 = 0x61; // tie A0 pin of second MCP4725 to VCC

Adafruit_MCP4725 dac0;
Adafruit_MCP4725 dac1;

float readDutyCycle(uint8_t pin);
void updateDac(Adafruit_MCP4725 &dac, uint8_t pin, const char *label);

void setup() {
	Serial.begin(115200);
	while (!Serial) {
		;
	}

	Wire.begin();

	pinMode(kPwmInput0, INPUT);
	pinMode(kPwmInput1, INPUT);

	if (!dac0.begin(kDacAddress0)) {
		Serial.println("Failed to find DAC0 at 0x60");
	}
	if (!dac1.begin(kDacAddress1)) {
		Serial.println("Failed to find DAC1 at 0x61");
	}
}

void loop() {
	updateDac(dac0, kPwmInput0, "CH0");
	updateDac(dac1, kPwmInput1, "CH1");
	delay(5); // keep I2C traffic light while maintaining responsiveness
}

float readDutyCycle(uint8_t pin) {
	const unsigned long highPulse = pulseIn(pin, HIGH, kPulseTimeoutUs);
	const unsigned long lowPulse = pulseIn(pin, LOW, kPulseTimeoutUs);

	if (highPulse == 0 && lowPulse == 0) {
		return -1.0f; // no signal detected within timeout window
	}

	const unsigned long period = highPulse + lowPulse;
	if (period == 0) {
		return -1.0f;
	}

	return static_cast<float>(highPulse) / static_cast<float>(period);
}

void updateDac(Adafruit_MCP4725 &dac, uint8_t pin, const char *label) {
	const float duty = readDutyCycle(pin);
	if (duty < 0.0f) {
		Serial.print(label);
		Serial.println(" waiting for PWM");
		return;
	}

	const float clamped = constrain(duty, 0.0f, 1.0f);
	const uint16_t dacCode = static_cast<uint16_t>((clamped * 4095.0f) + 0.5f);

	dac.setVoltage(dacCode, false);

	Serial.print(label);
	Serial.print(" duty: ");
	Serial.print(clamped * 100.0f, 2);
	Serial.print("% -> code ");
	Serial.println(dacCode);
}
