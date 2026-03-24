#pragma once
#include <fmt/chrono.h>
#include <string>

enum LogMessage { TIME, NORMAL, WARNING, ERROR };

class Logger {
 private:
  std::time_t time;
  std::string getTime();

 public:
  Logger();
  void log(std::string message, LogMessage log);
  void logTimeElapsed(std::string message, double time);
  // void logError(std::string message, LogMessage log = LogMessage::NORMAL);
};
