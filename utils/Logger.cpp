#include "Logger.hpp"
#include <fmt/chrono.h>
#include <fmt/format.h>
#include <fmt/printf.h>

Logger::Logger() : time(std::time(nullptr)) {}

void Logger::log(std::string message, LogMessage log = LogMessage::NORMAL) {
  std::string str = fmt::format("[{}] - {}.\n", this->getTime(), message);
  fmt::printf("{}", str);
}

void Logger::logTimeElapsed(std::string message, double time) {
  std::string str = fmt::format("[{}] - {}: Time elapsed in {}s.\n",
                                this->getTime(), message, time);
  fmt::printf(str);
}

std::string Logger::getTime() {
  // return fmt::format("{:%Y-%m-%d}", fmt::gmtime(this->time));
  return fmt::format("{0:%Y-%m-%d} {0:%r}", fmt::gmtime(this->time));
}
