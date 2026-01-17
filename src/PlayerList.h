#pragma once

#include <map>

#include "Player.h"

#include "RatingList.h"

class PlayerList{

    public:

        PlayerList(const std::string& filePath);

        void load(const std::map<Date,RatingList>& ratingHistory);

        bool loadMissingValuesFromServer(MyCurl* curl, const Date& endDate);

        bool loadMissingValuesFromServerReverse(MyCurl* curl, const Date& startDate);

        void setCurrentRating(const Date& date);

        bool save(const Date& startDate, const Date& endDate);

    private:

    const std::string getFileName(const std::string&date);

    std::map<int, Player> m_players;

    std::string m_filePath;
};