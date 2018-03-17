
#ifndef QSO_IN_H
#define QSO_IN_H

#include "Arduino.h"

#define QSO_ACTIVE 0

class QSOin
{
  public:
    QSOin(int);
    int getState();
  private:
    int _pin;
};

#endif
