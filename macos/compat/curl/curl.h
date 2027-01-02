// The online updater is disabled on purpose: upstream turns off TLS certificate checks,
// and it would download a Switch executable. Every request fails without using the network.
#pragma once
typedef void CURL;
typedef long long curl_off_t;
typedef enum { CURLE_OK = 0, CURLE_COULDNT_CONNECT = 7 } CURLcode;
enum { CURL_GLOBAL_DEFAULT = 3 };
enum { CURLOPT_BUFFERSIZE, CURLOPT_CONNECTTIMEOUT, CURLOPT_FAILONERROR, CURLOPT_FOLLOWLOCATION, CURLOPT_NOPROGRESS,
       CURLOPT_SSL_VERIFYPEER, CURLOPT_TIMEOUT, CURLOPT_URL, CURLOPT_USERAGENT, CURLOPT_WRITEDATA, CURLOPT_WRITEFUNCTION,
       CURLOPT_XFERINFODATA, CURLOPT_XFERINFOFUNCTION };
static inline CURLcode curl_global_init(long) { return CURLE_OK; }
static inline void curl_global_cleanup() {}
static inline CURL* curl_easy_init() { return nullptr; }
static inline void curl_easy_cleanup(CURL*) {}
static inline CURLcode curl_easy_perform(CURL*) { return CURLE_COULDNT_CONNECT; }
template <typename T> static inline CURLcode curl_easy_setopt(CURL*, int, T) { return CURLE_OK; }
