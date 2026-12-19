#include <stdbool.h>

struct Timer {
  unsigned char remaining;
};

struct Timer CreateTimer();

bool Timer_Set(struct Timer* timer, unsigned char duration);
bool Timer_Decrement(struct Timer* timer);
bool Timer_IsRunning(struct Timer* timer);
