#ifndef TIMER_H
#define TIMER_H

#include <GLFW/glfw3.h>

class Timer {
private:
    double startSeconds;
    double durationSeconds;

public:
    Timer(double durationSeconds);

    double currentTime() const;
    bool elapsed() const;
    void reset();
};

#endif // TIMER_H
