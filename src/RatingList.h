#pragma once

#include <map>

#include <string>

#include <curl/curl.h>

#include "SSFAPIPlayer.h"

#include "MyCurl.h"

#include "Date.h"

#include <vector>

class RatingList{

    public:
        RatingList(const Date& date, const int clubId, const std::string& filePath);

        bool load(MyCurl* curl);
        bool loadSpecial(MyCurl* curl, const Date& memberDate);

        SSFAPIPlayer getPlayer(const int playerId) const;

        std::vector<int> getPlayerIds() const;

        std::string getFirstName(const int playerId) const;
        std::string getLastName(const int playerId) const;
        std::string getTitle(const int playerId) const;
        int getYearOfBirth(const int playerId) const;
        bool isMale(const int playerId) const;
        int getFideId(const int playerId) const;
        std::string getCountry(const int playerId) const;
        std::string getClubName(const int playerId) const;
        int getClubId(const int playerId) const;

        bool isMember(const int playerId) const;
        int getStandardRating(const int playerId) const;
        int getRapidRating(const int playerId) const;
        int getBlitzRating(const int playerId) const;
        int getLaskRating(const int playerId) const;
        int getStandardKValue(const int playerId) const;
        int getRapidKValue(const int playerId) const;
        int getBlitzKValue(const int playerId) const;

        bool isRated(const int playerId) const;
        
        int getSize() const;

        void print() const;

    private:

        
        const std::string getFileName();
        const std::string getURL();

        bool loadFromFile();

        bool loadFromServer(MyCurl* curl);

        bool saveToFile();

        std::map<int, SSFAPIPlayer> m_players;

        Date m_date;
        int m_clubId;
        std::string m_filePath;
};