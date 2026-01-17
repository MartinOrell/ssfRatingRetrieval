#pragma once

#include <string>

#include <optional>

class SSFAPIPlayer{
    public:

        SSFAPIPlayer();

        std::optional<int> loadFromBuffer(const std::string& readBuffer, int& position);
        std::optional<int> loadFromFileStream(std::ifstream& fileStream);

        std::string getFirstName() const;
        std::string getLastName() const;
        int getYearOfBirth() const;
        bool isMale() const;
        int getFideId() const;
        std::string getCountry() const;
        std::string getClub() const;
        int getClubId() const;
        int getStandardRating() const;
        std::string getTitle() const;
        int getStandardKValue() const;
        int getRapidRating() const;
        int getRapidKValue() const;
        int getBlitzRating() const;
        int getBlitzKValue() const;
        int getLaskRating() const;
        bool isMember() const;

        std::string getName() const;

        bool isRated() const;

        void print() const;
    private:

        bool m_isLoaded;

        std::string m_firstName;
        std::string m_lastName;
        int m_yearOfBirth;
        bool m_isMale;
        int m_fideId;
        std::string m_country;
        std::string m_club;
        int m_clubId;
        int m_standardRating;
        std::string m_title;
        int m_standardKValue;
        int m_rapidRating;
        int m_rapidKValue;
        int m_blitzRating;
        int m_blitzKValue;
        int m_laskRating;
        bool m_isMember;
};