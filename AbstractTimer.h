

#ifndef ABS_TIMER
#define ABS_TIMER


class AbstractTimer
{
public:
  virtual void triggered() = 0;
  virtual void stopActions() = 0;
  void update(unsigned long newMillis);
  volatile unsigned long previousMillis;
   
  int _updateInterval;

  void arm();
  void stop();
  int _active;
  void resetTimer(); 
private:

};

#endif
