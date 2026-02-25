#pragma once
#include "httpClient.hpp"
#include <chrono>
#include <opencv2/opencv.hpp>
#include <string>
#include <thread>

using std::string;

class ReolinkCamera {
private:
  const string ip;
  HttpClient httpClient;
  json sendPtzCommand(const string &token, const string &operation);
public:
  ReolinkCamera(const string& ip) : ip(ip) {}
  string login(const string& user, const string& password);
  template <typename Rep, typename Period> 
  std::jthread turnLeft(const string &token, const std::chrono::duration<Rep, Period> duration) {
    return std::jthread([this, token, duration]() {
    this->sendPtzCommand(token, "Left");
    std::this_thread::sleep_for(duration);
    this->stop(token);
  });
           }
  template <typename Rep, typename Period> 
  std::jthread turnRight(const string &token, const std::chrono::duration<Rep, Period> duration) {
    return std::jthread([this, token, duration]() {
      this->sendPtzCommand(token, "Right");
      std::this_thread::sleep_for(duration);
      this->stop(token);
    });
  }
  template <typename Rep, typename Period> 
  std::jthread turnUp(const string& token, const std::chrono::duration<Rep, Period> duration) {
    return std::jthread([this, token, duration]() {
      this->sendPtzCommand(token, "Up");
      std::this_thread::sleep_for(duration);
      this->stop(token);
    });
  }
  template <typename Rep, typename Period> 
  std::jthread turnDown(const string &token, const std::chrono::duration<Rep, Period> duration) {
    return std::jthread([this, token, duration]() {
      this->sendPtzCommand(token, "Down");
      std::this_thread::sleep_for(duration);
      this->stop(token);
    });
  }
  int stop(const string &token);
  int zoomIn(const string &token);
  int zoomOut(const string &token);
  cv::VideoCapture rtspConnect(const std::string &user, const std::string &password);
};