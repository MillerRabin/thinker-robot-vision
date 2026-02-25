#include "reolinkCamera.hpp"

string ReolinkCamera::login(const string& user, const string& password) {
  string url = "http://" + ip + "/cgi-bin/api.cgi?cmd=Login";
  json body = json::array({{{
      "cmd", "Login"
    }, {
      "action", 0
    }, {
      "param", {{"User", {{"userName", user}, {"password", password}}}}
    }
  }});
    
  auto response = httpClient.jsonPost(url, body);  
  if (!response.empty()) {
    int code = response[0]["code"].get<int>();
    if (code == 0) {
      std::string token = response[0]["value"]["Token"]["name"];
      return token;
    }
  }
  return "";
}

json ReolinkCamera::sendPtzCommand(const string& token, const string& operation) {
  string url = "http://" + ip + "/cgi-bin/api.cgi?cmd=PtzCtrl&token=" + token;
  json body = json::array(
      {{{"cmd", "PtzCtrl"},
        {"action", 0},
        {"param", {{"channel", 0}, {"op", operation}, {"speed", 32}}}}});

  auto res = httpClient.jsonPost(url, body);
  return res;
}

int ReolinkCamera::stop(const string& token) {
  auto response = sendPtzCommand(token, "Stop");
  return response.empty() ? -1 : response[0]["code"].get<int>();
}

int ReolinkCamera::zoomIn(const string& token) {
  auto response = sendPtzCommand(token, "ZoomIn");
  return response.empty() ? -1 : response[0]["code"].get<int>();
}

int ReolinkCamera::zoomOut(const string& token) {
  auto response = sendPtzCommand(token, "ZoomOut");
  return response.empty() ? -1 : response[0]["code"].get<int>();
}

cv::VideoCapture ReolinkCamera::rtspConnect(const std::string &user, const std::string &password) {
  std::string rtsp_url = "rtsp://" + user + ":" + password + "@" + this->ip + ":554/h264Preview_01_main";
  cv::VideoCapture cap(rtsp_url);  
  return cap;
}
