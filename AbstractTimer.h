

#ifndef ABS_TIMER
#define ABS_TIMER


class AbstractTimer
{
public:
  virtual void triggered() = 0;
  void update(unsigned long newMillis);
  volatile unsigned long previousMillis;
  int updateInterval;

private:

};

#endif
