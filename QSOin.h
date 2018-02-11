
#include "Arduino.h"

class QSOin
{
  public:
    QSOin(int);
    int getState();
  private:
    int _pin;
};
