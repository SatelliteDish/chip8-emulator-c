#include "./timer.h"

struct Timer CreateTimer() {
  struct Timer timer = { 0 };

  return timer;
}

bool Timer_Set(struct Timer* timer, unsigned char duration) {
  timer->remaining = duration;

  return true;
}

bool Timer_Decrement(struct Timer *timer) {
  if(timer->remaining > 0) {
    timer->remaining--;
  }

  return true;
}

bool Timer_IsRunning(struct Timer *timer) {
  return timer->remaining > 0;
}
