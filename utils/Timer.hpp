#pragma once
class Timer {
 private:
  double time;

 public:
  Timer();
  void start();
  Timer end();
  double getTime();
};
