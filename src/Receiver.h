#ifndef Receiver_h
#define Receiver_h

#include "Arduino.h"
#include "WiFi.h"
#include "WiFiUDP.h"

class Receiver
{
  public:
    Receiver(const char* robot_name, const char* robot_password);
    bool begin();
    void receive();
    float leftStickX();
    float leftStickY();
    float rightStickX();
    float rightStickY();
    float triggerLeft();
    float triggerRight();
    bool buttonY();
    bool buttonB();
    bool buttonA();
    bool buttonX();
    bool buttonStart();
    bool buttonBack();
    bool buttonGuide();
    bool bumperLeft();
    bool bumperRight();
    bool buttonLeftStick();
    bool buttonRightStick();
    bool dPadEast();
    bool dPadNorthEast();
    bool dPadNorth();
    bool dPadNorthWest();
    bool dPadWest();
    bool dPadSouthWest();
    bool dPadSouth();
    bool dPadSouthEast();
    bool dPadEastQuad();
    bool dPadNorthQuad();
    bool dPadWestQuad();
    bool dPadSouthQuad();
    const char* getName();
    const char* getPassword();
    IPAddress getIpAddress();
    String getSSID();
    bool isAlive();
  private:
    void _acknowledge(int message);
    const char* _robot_name;
    const char* _robot_password;
    WiFiUDP _udpSocket;
    float _leftStickX;
    float _leftStickY;
    float _rightStickX;
    float _rightStickY;
    float _triggerLeft;
    float _triggerRight;
    bool _buttonStart;
    bool _buttonBack;
    bool _buttonGuide;
    bool _buttonY;
    bool _buttonB;
    bool _buttonA;
    bool _buttonX;
    bool _bumperLeft;
    bool _bumperRight;
    bool _buttonStickLeft;
    bool _buttonStickRight;
    uint8_t _dpad_direction;
    bool _alive;
    unsigned long _lastReceive;
};

#endif
