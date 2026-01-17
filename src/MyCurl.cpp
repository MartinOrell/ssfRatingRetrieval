#include "MyCurl.h"

#include <iostream>

static size_t writeCallback(void *buffer, size_t itemSize, size_t numItems, void *userdata){
    
    //This function gets called multiple times when receiving data.
    //Data is received in chunks
    //buffer points to the delived data
    //numItems is the size of data received
    //itemSize is always 1
    //userData is set with CURLOPT_WRITEDATA option

    size_t realSize = itemSize * numItems;
    ((std::string*)userdata)->append((char*)buffer, realSize);
    return realSize;
}

bool MyCurl::init(){

    m_curl = curl_easy_init();

    CURLcode result;

    result = curl_easy_setopt(m_curl, CURLOPT_WRITEFUNCTION, writeCallback);

    if(result != CURLE_OK){
        std::cout << "curl_easy_setopt failed setting writefunction: " << curl_easy_strerror(result) << std::endl;
        return false;
    }

    curl_easy_setopt(m_curl, CURLOPT_FAILONERROR, 1L);

    m_isInitialized = true;
    return true;
}

bool MyCurl::isInitialized() const{
    return m_isInitialized;
}

std::optional<std::string> MyCurl::getStringData(std::string url) const{
    CURLcode result;

    result = curl_easy_setopt(m_curl, CURLOPT_URL, url.c_str());

    if(result != CURLE_OK){
        std::cout << "curl_easy_setopt failed setting url: " << curl_easy_strerror(result) << std::endl;
        return std::nullopt;
    }

    std::string readBuffer;

    curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, &readBuffer);

    if(result != CURLE_OK){
        std::cout << "curl_easy_setopt failed setting writeData: " << curl_easy_strerror(result) << std::endl;
        return std::nullopt;
    }

    if(!m_curl){
        std::cout << "curl is equal to null" << std::endl;
        return std::nullopt;
    }

    
    result = curl_easy_perform(m_curl);

    if(result != CURLE_OK){
        std::cout << "curl_easy_perform failed: " << curl_easy_strerror(result) << std::endl;
        return std::nullopt;
    }
    
    return readBuffer;
}

void MyCurl::cleanup(){
    curl_easy_cleanup(m_curl);
}