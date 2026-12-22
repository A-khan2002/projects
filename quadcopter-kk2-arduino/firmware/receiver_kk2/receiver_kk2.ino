// nRF24L01 -> five standard servo-pulse channels for a KK2.0 flight controller.
// Arming is done on the KK2.0 itself: throttle at zero + rudder held right.
#include <SPI.h>
#include <RF24.h>
#include <Servo.h>
#include "config.h"
#include "packet.h"

RF24 radio(PIN_CE, PIN_CSN);
Servo aileron, elevator, throttle, rudder, aux;
ControlPacket cmd = {0, 0, 0, 0, 0, 0};
unsigned long lastPacket = 0;
bool linkSeen = false;

void writeChannels() {
  aileron.writeMicroseconds(1500 + cmd.roll);
  elevator.writeMicroseconds(1500 + cmd.pitch);
  // The transmitter ARM switch acts as a motor-cut: OFF always sends zero throttle.
  throttle.writeMicroseconds(1000 + (cmd.armed ? constrain(cmd.throttle, 0, 1000) : 0));
  rudder.writeMicroseconds(1500 + cmd.yaw);
  aux.writeMicroseconds(cmd.aux ? 1900 : 1100);
}

void setup() {
  aileron.attach(PIN_AILERON);
  elevator.attach(PIN_ELEVATOR);
  throttle.attach(PIN_THROTTLE);
  rudder.attach(PIN_RUDDER);
  aux.attach(PIN_AUX);
  writeChannels();

  if (!radio.begin()) while (true) {}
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
    cmd = {0, 0, 0, 0, 0, 1};            // throttle zero, sticks centred, self-level on
  }
  writeChannels();
  delay(5);
}
