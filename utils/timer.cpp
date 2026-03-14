#include "timer.h"

Timer::Timer(double durationSeconds) {
    this->startSeconds = currentTime();
    this->durationSeconds = durationSeconds;
}

/* reset timer to current time */
void Timer::reset() {
    this->startSeconds = currentTime();
}

/* Get current time in seconds */ 
double Timer::currentTime() const {
    return glfwGetTime();
}

/* Check if timer elapsed */ 
bool Timer::elapsed() const {
    return currentTime() >= startSeconds + durationSeconds;
}

 