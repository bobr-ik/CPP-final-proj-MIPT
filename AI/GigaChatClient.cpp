#include "GigaChatClient.h"

#include <curl/curl.h>

#include <array>
#include <iomanip>
#include <nlohmann/json.hpp>
#include <random>
#include <sstream>
#include <stdexcept>

using json = nlohmann::json;

namespace {

void initializeCurl() {
  static const CURLcode result = curl_global_init(CURL_GLOBAL_DEFAULT);

  if (result != CURLE_OK) {
    throw std::runtime_error("CURL initialization failed");
  }
}

}  // namespace

GigaChatClient::GigaChatClient(const std::string& authorization_key, const std::string& model,
                               const std::string& ca_bundle)
    : authorization_key_(authorization_key), model_(model), ca_bundle_(ca_bundle) {
  if (authorization_key_.empty()) {
    throw std::invalid_argument("Authorization key is empty");
  }

  initializeCurl();
}

size_t GigaChatClient::writeCallback(char* data, size_t size, size_t count, std::string* response) {
  size_t total_size = size * count;
  response->append(data, total_size);

  return total_size;
}

std::string GigaChatClient::generateUUID() {
  std::array<unsigned char, 16> bytes{};

  std::random_device rd;
  std::mt19937 generator(rd());
  std::uniform_int_distribution<int> distribution(0, 255);

  for (auto& byte : bytes) {
    byte = static_cast<unsigned char>(distribution(generator));
  }

  // UUID version 4.
  bytes[6] = (bytes[6] & 0x0F) | 0x40;

  // UUID variant.
  bytes[8] = (bytes[8] & 0x3F) | 0x80;

  std::ostringstream result;
  result << std::hex << std::setfill('0');

  for (size_t i = 0; i < bytes.size(); ++i) {
    result << std::setw(2) << static_cast<int>(bytes[i]);

    if (i == 3 || i == 5 || i == 7 || i == 9) {
      result << '-';
    }
  }

  return result.str();
}

GigaChatClient::HttpResponse GigaChatClient::post(const std::string& url,
                                                  const std::vector<std::string>& headers,
                                                  const std::string& body) const {
  CURL* curl = curl_easy_init();

  if (!curl) {
    throw std::runtime_error("CURL initialization failed");
  }

  std::string response;
  char error_buffer[CURL_ERROR_SIZE] = {};

  struct curl_slist* curl_headers = nullptr;

  for (const std::string& header : headers) {
    struct curl_slist* new_headers = curl_slist_append(curl_headers, header.c_str());

    if (!new_headers) {
      curl_slist_free_all(curl_headers);
      curl_easy_cleanup(curl);
      throw std::runtime_error("Failed to allocate HTTP headers");
    }

    curl_headers = new_headers;
  }

  curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, curl_headers);
  curl_easy_setopt(curl, CURLOPT_POST, 1L);

  curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
  curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE_LARGE, static_cast<curl_off_t>(body.size()));

  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

  // Disable SSL certificate verification.
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);

  // Optional path to a CA bundle.
  if (!ca_bundle_.empty()) {
    curl_easy_setopt(curl, CURLOPT_CAINFO, ca_bundle_.c_str());
  }

  curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 15L);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);
  curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

  curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, error_buffer);

  CURLcode result = curl_easy_perform(curl);

  long status_code = 0;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);

  curl_slist_free_all(curl_headers);
  curl_easy_cleanup(curl);

  if (result != CURLE_OK) {
    std::string error = error_buffer[0] != '\0' ? error_buffer : curl_easy_strerror(result);

    throw std::runtime_error("HTTP request failed: " + error);
  }

  return {status_code, response};
}

std::string GigaChatClient::getAccessToken() {
  // Reuse the token while it is valid.
  if (!access_token_.empty() && std::chrono::steady_clock::now() < token_expiration_) {
    return access_token_;
  }

  std::vector<std::string> headers = {"Content-Type: application/x-www-form-urlencoded",
                                      "Accept: application/json", "RqUID: " + generateUUID(),
                                      "Authorization: Basic " + authorization_key_};

  std::string body = "scope=GIGACHAT_API_PERS";

  HttpResponse response = post("https://ngw.devices.sberbank.ru:9443/api/v2/oauth", headers, body);

  if (response.status_code != 200) {
    throw std::runtime_error("OAuth error " + std::to_string(response.status_code) + ": " +
                             response.body);
  }

  json result;

  try {
    result = json::parse(response.body);
  } catch (const json::exception& e) {
    throw std::runtime_error("Invalid OAuth JSON response: " + std::string(e.what()));
  }

  if (!result.contains("access_token") || !result["access_token"].is_string()) {
    throw std::runtime_error("OAuth response does not contain access_token");
  }

  access_token_ = result["access_token"].get<std::string>();

  // Refresh a little before the expected 30-minute expiration.
  token_expiration_ = std::chrono::steady_clock::now() + std::chrono::minutes(25);

  return access_token_;
}

std::string GigaChatClient::sendMessage(const std::string& message) {
  std::string token = getAccessToken();

  json payload = {{"model", model_},
                  {"messages", json::array({{{"role", "user"}, {"content", message}}})},
                  {"stream", false}};

  std::vector<std::string> headers = {"Content-Type: application/json", "Accept: application/json",
                                      "Authorization: Bearer " + token};

  HttpResponse response =
      post("https://api.giga.chat/v1/chat/completions", headers, payload.dump());

  if (response.status_code == 401) {
    // The token may have expired or been revoked.
    access_token_.clear();
    throw std::runtime_error("GigaChat authorization failed. Try sending the request again.");
  }

  if (response.status_code != 200) {
    throw std::runtime_error("GigaChat API error " + std::to_string(response.status_code) + ": " +
                             response.body);
  }

  json result;

  try {
    result = json::parse(response.body);
  } catch (const json::exception& e) {
    throw std::runtime_error("Invalid API JSON response: " + std::string(e.what()));
  }

  try {
    return result.at("choices").at(0).at("message").at("content").get<std::string>();
  } catch (const json::exception& e) {
    throw std::runtime_error("Unexpected GigaChat response format: " + std::string(e.what()));
  }
}

std::string GigaChatClient::GetDescriptionByName(const std::string& name) {
  return sendMessage(
      "Напиши короткое описание для товара (не больше 100 символов) в интернет-магазине. Учти "
      "название товара: " +
      name + " можно сразу начинать с описания, без упоминания товара");
}
