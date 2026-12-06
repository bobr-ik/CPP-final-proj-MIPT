#pragma once

#include <chrono>
#include <string>
#include <vector>

class GigaChatClient {
 private:
  std::string authorization_key_;
  std::string model_;
  std::string ca_bundle_;

  std::string access_token_;
  std::chrono::steady_clock::time_point token_expiration_;

  struct HttpResponse {
    long status_code;
    std::string body;
  };

  static size_t writeCallback(
      char* data,
      size_t size,
      size_t count,
      std::string* response);

  static std::string generateUUID();

  HttpResponse post(
      const std::string& url,
      const std::vector<std::string>& headers,
      const std::string& body) const;

  std::string getAccessToken();

 public:
  explicit GigaChatClient(
      const std::string& authorization_key,
      const std::string& model = "GigaChat-2",
      const std::string& ca_bundle = "");

  std::string sendMessage(const std::string& message);

  std::string GetDescriptionByName(const std::string& name);
};