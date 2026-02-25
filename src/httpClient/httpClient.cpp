#include "httpClient.hpp"

uint HttpClient::instanceCount = 0;

HttpClient::HttpClient() {
  if (instanceCount == 0) {
    curl_global_init(CURL_GLOBAL_DEFAULT);
  }
  instanceCount++;
}
HttpClient::~HttpClient() {
  instanceCount--;
  if (instanceCount == 0){
    curl_global_cleanup();
  }
}

size_t HttpClient::writeCallback(void *contents, size_t size, size_t nmemb, void *userp) {
  size_t totalSize = size * nmemb;
  std::string *s = static_cast<std::string *>(userp);
  if (s) {
    s->append(static_cast<char *>(contents), totalSize);
    return totalSize;
  }
  return 0;
}

json HttpClient::jsonPost(const string url, json body) {
  CURL *curl = curl_easy_init();
  if (!curl) {
    return json{{"error", "CURL init failed"}};
  }
    
  string response_string;
  string request_body = body.dump();

  struct curl_slist *headers = nullptr;
  headers = curl_slist_append(headers, "Content-Type: application/json");

  curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
  curl_easy_setopt(curl, CURLOPT_POST, 1L);
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request_body.c_str());
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, HttpClient::writeCallback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_string);

  CURLcode res = curl_easy_perform(curl);

  if (res != CURLE_OK) {    
    curl_easy_cleanup(curl);
    return json{{"error", curl_easy_strerror(res)}};
  }

  curl_slist_free_all(headers);
  curl_easy_cleanup(curl);

  try {
    auto json_response = json::parse(response_string);    
    return json_response;
  } catch (std::exception &e) {
    return json{{"error", "JSON parse error"}};
  } 
}