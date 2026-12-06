#ifndef ABS_TIMER
#define ABS_TIMER

// One-shot timer. update() is called from the timer interrupt every
// millisecond; when the interval has elapsed the timer stops and calls
// triggered(), still in interrupt context. Keep triggered() short: set
// state or flags only, never do I/O such as Serial or the DFPlayer.
class AbstractTimer
{
public:
  AbstractTimer();
  virtual ~AbstractTimer() {}
  virtual void triggered() = 0;
  void update(unsigned long nowMillis);
  void arm();   // Start the timer. No effect if it is already running.
  void stop();
  bool isActive();

protected:
  unsigned long _updateInterval;

private:
  volatile unsigned long _previousMillis;
  volatile bool _active;
};

#endif
