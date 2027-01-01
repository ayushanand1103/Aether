#include "networking/fetch.h"
#include <curl/curl.h>

static size_t saveChunk(char *data, size_t size, size_t count,void *target)
{
    std::string *body = static_cast<std::string *>(target);
    body->append(data,size * count);
    return size * count;
}

FetchResult fetchPage(const std::string &url)
{
    FetchResult result;

    CURL *curl = curl_easy_init();
    if (!curl) {
        result.error = "Could not start libcurl";
        return result;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "http,https");
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Aether/0.1");
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_SSL_OPTIONS, CURLSSLOPT_NATIVE_CA);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, saveChunk);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &result.body);

    CURLcode code = curl_easy_perform(curl);
    if (code == CURLE_OK)
        result.ok = true;
    else
        result.error = curl_easy_strerror(code);

    curl_easy_cleanup(curl);
    return result;
}
