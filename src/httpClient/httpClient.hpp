#pragma once

#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using std::string;

class HttpClient {
  static uint instanceCount;
  static size_t writeCallback(void *contents, size_t size, size_t nmemb, void *userp);
public:
  HttpClient();
  ~HttpClient();
  json jsonPost(const string url, json body);
};