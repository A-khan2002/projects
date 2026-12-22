// RC plane receiver - Arduino Nano + nRF24L01, one ESC and up to three servos
#include <SPI.h>
#include <RF24.h>
#include <Servo.h>
#include "config.h"
#include "packet.h"
#include "mixer.h"

RF24 radio(PIN_CE, PIN_CSN);
Servo esc, leftServo, rightServo, rudderServo;
ControlPacket cmd = {0, 0, 0, 0, 0, 0};
unsigned long lastPacket = 0;
bool linkSeen = false;

void applyControls() {
  Surfaces s = ELEVON_MIX ? mixElevons(cmd.pitch, cmd.roll) : Surfaces{cmd.roll, cmd.pitch};
  leftServo.writeMicroseconds(surfacePulse(s.left, REVERSE_LEFT, TRIM_LEFT, SURFACE_TRAVEL));
  rightServo.writeMicroseconds(surfacePulse(s.right, REVERSE_RIGHT, TRIM_RIGHT, SURFACE_TRAVEL));
  rudderServo.writeMicroseconds(surfacePulse(cmd.yaw, REVERSE_RUDDER, TRIM_RUDDER, SURFACE_TRAVEL));
  esc.writeMicroseconds(cmd.armed ? 1000 + constrain(cmd.throttle, 0, 1000) : 1000);
}

void setup() {
  esc.attach(PIN_ESC, 1000, 2000);
  esc.writeMicroseconds(1000);           // ESC must see minimum throttle to initialise
  leftServo.attach(PIN_LEFT);
  rightServo.attach(PIN_RIGHT);
  rudderServo.attach(PIN_RUDDER);
  applyControls();

  if (!radio.begin()) while (true) {}    // no radio: motor stays off
  radio.setChannel(RADIO_CHANNEL);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setPayloadSize(sizeof(ControlPacket));
  radio.openReadingPipe(1, RADIO_ADDRESS);
  radio.startListening();
}

void loop() {
  while (radio.available()) {
    radio.read(&cmd, sizeof(cmd));
    lastPacket = millis();
    linkSeen = true;
  }
  if (!linkSeen || millis() - lastPacket > LINK_TIMEOUT) {
    cmd = {0, 0, 0, 0, 0, 0};            // fail-safe: motor off, surfaces neutral (glide)
  }
  applyControls();
  delay(5);
}
