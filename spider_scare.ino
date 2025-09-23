#include <Servo.h>
#include <NewPing.h>

#define SOLENOID_PIN 10
#define TRIGGER_PIN 7
#define ECHO_PIN 6
// limiting to short distance so that it waits till the person is very close
#define MAX_DISTANCE_CM 10

// time in milliseconds between each prank
#define PRANK_WAIT_TIME 5000

#define POLL_TIME 200

// start and end positions of the servo for the spider
#define SERVO_PIN 9
#define SERVO_START 0
#define SERVO_END 90

// time the air valve should remain open in milliseconds
#define AIRBURST_TIME 200

Servo servo;
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE_CM);

void servo_setup(void) {
    servo.attach(SERVO_PIN);
    servo.write(0);
}

long get_distance_cm() {
    return sonar.ping_cm();
}

void setup() {
    Serial.begin(115200);
    servo_setup();
    pinMode(SOLENOID_PIN, OUTPUT);
    digitalWrite(SOLENOID_PIN, LOW);
}

void execute_prank() {
    // move spider servo
    servo.write(SERVO_END);
    // open air valve momentarily
    digitalWrite(SOLENOID_PIN, HIGH);
    // wait
    delay(AIRBURST_TIME);
    // shut
    digitalWrite(SOLENOID_PIN, LOW);
}

void reset_prank() {
    // move the spider back to starting position
    servo.write(SERVO_START);
}

void loop() {
    int distance;
    distance = get_distance_cm();


    if (distance > 0) {
        execute_prank();
        // wait for person to move away
        while (distance > 0) {
            distance = get_distance_cm();
        }

        // reset the prank
        reset_prank();

        // poor mans debounce, we don't want to continuously trigger the prank
        // consider sleeping here not just a delay
        delay(PRANK_WAIT_TIME);
    }

    // sleep between checks
    delay(POLL_TIME);
}
