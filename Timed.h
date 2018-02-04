#ifndef TIMED_H
#define TIMED_H

class Timed
{
public:
  Timed(int pin);
  void off();
  void on(void);
  void update(unsigned long nowMillis);
  void toggle(void);

private:
  int _pin;
  int state;
  volatile unsigned long previousMillis;    // will store last time LED was updated
  int updateInterval;
};

#endif
