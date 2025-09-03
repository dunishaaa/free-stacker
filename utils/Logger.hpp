#pragma once
#include <fmt/chrono.h>
#include <string>

enum LogMessage { TIME, NORMAL, WARNING, ERROR };

class Logger {
 private:
  std::time_t time;

 public:
  Logger();
  std::string getTime();
  void log(std::string message, LogMessage log);
  void logTimeElapsed(std::string message, double time);
  // void logError(std::string message, LogMessage log = LogMessage::NORMAL);
};
