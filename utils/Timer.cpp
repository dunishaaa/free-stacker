#include "Timer.hpp"
#include <opencv2/core.hpp>

Timer::Timer() {
  this->time = 0.0;
}

void Timer::start() {
  this->time = (double)cv::getTickCount();
}
Timer Timer::end() {
  this->time =
      ((double)cv::getTickCount() - this->time) / cv::getTickFrequency();
  return *this;
}

double Timer::getTime() {
  return this->time;
}
