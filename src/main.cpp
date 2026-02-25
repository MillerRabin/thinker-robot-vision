#include "dotenv.h"
#include "reolinkCamera/reolinkCamera.hpp"
#include <string>

using std::string;
using namespace std::chrono_literals;

void videoLoop(cv::VideoCapture &cap) {
  cv::Mat frame;
  while (true) {
    cap >> frame;
    if (frame.empty())
      break;

    cv::imshow("Camera", frame);

    if (cv::waitKey(1) == 27)
      break;
  }
}

void launch(ReolinkCamera &camera, const std::string &user, const std::string &password) {  
  auto token = camera.login(user, password);
  auto cap = camera.rtspConnect(user, password);

  { camera.turnLeft(token, 2s); }
  { camera.turnRight(token, 2s); }
  
  videoLoop(cap);
}


int main() {
  dotenv::init();
  string ip = std::getenv("CAMERA_IP");
  string user = std::getenv("CAMERA_USER");
  string password = std::getenv("CAMERA_PASSWORD");
  
  ReolinkCamera camera(ip);

  launch(camera, user, password);
  return 0;
}