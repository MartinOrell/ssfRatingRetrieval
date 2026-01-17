#pragma once

#include <curl/curl.h>
#include <string>
#include <optional>

class MyCurl{

    public:

        bool init();
        bool isInitialized() const;
        std::optional<std::string> getStringData(std::string url) const;
        void cleanup();

    private:
        CURL* m_curl;
        bool m_isInitialized = false;

};