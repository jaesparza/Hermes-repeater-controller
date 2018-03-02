

#ifndef ABS_TIMER
#define ABS_TIMER


// One-shot timer
class AbstractTimer
{
public:
  virtual void triggered() = 0;
  virtual void stopActions();
  void update(unsigned long newMillis);
  volatile unsigned long previousMillis;
  void arm();
  void stop();
  int _active;
  void resetTimer(); 
protected:
  unsigned long _updateInterval;
};

#endif
