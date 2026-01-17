#pragma once

#include <map>

#include "Date.h"

#include <memory>

#include "SSFAPIPlayer.h"

class Player{
    public:
        Player();

        void load(const Date& date, const SSFAPIPlayer& ssfPlayer);

        bool isMale() const;
        std::string getClub() const;
        std::string getFirstName() const;
        std::string getLastName() const;
        int getYearOfBirth() const;
        std::string getCountry() const;
        int getFideId() const;
        int getClubId() const;
        std::string getTitle() const;
        int getStandardRating() const;
        int getRapidRating() const;
        int getBlitzRating() const;
        int getLaskRating() const;
        int getTopStandardRating() const;
        int getTopRapidRating() const;
        int getTopBlitzRating() const;
        int getTopLaskRating() const;

        int getStandardRatingAt(const Date& date) const;
        int getRapidRatingAt(const Date& date) const;
        int getBlitzRatingAt(const Date& date) const;
        int getLaskRatingAt(const Date& date) const;

        int getStandardKValueAt(const Date& date) const;
        int getRapidKValueAt(const Date& date) const;
        int getBlitzKValueAt(const Date& date) const;
        
        bool isMemberAt(const Date& date) const;
        
        std::string getTitleAt(const Date& date) const;
        std::string getCountryAt(const Date& date) const;
        std::string getClubAt(const Date& date) const;
        int getClubIdAt(const Date& date) const;
        

        std::string getLastMembershipString() const;
        std::string getStandardRatedSinceString() const;
        std::string getRapidRatedSinceString() const;
        std::string getBlitzRatedSinceString() const;
        std::string getLaskRatedSinceString() const;

        bool isRated(const Date& date) const;
        Date getFirstRatingDate() const;
        std::string getName() const;
        bool hasHistoryAt(const Date& date) const;

        void setMembership(const Date& date, const bool isMember);
        void setCurrentRating(const Date& date);

    private:

    struct PlayerHistoryRecord{
        std::string title;
        int standard;
        int rapid;
        int blitz;
        int standardK;
        int rapidK;
        int blitzK;
        int lask;
        bool isMember;
        std::string country;
        std::string club;
        int clubId;
    };

    std::string m_firstName;
    std::string m_lastName;
    int m_yearOfBirth;
    bool m_isMale;
    std::unique_ptr<Date> m_lastMembership;
    std::string m_country;
    std::string m_club;
    int m_fideId;
    int m_clubId;
    std::string m_title;
    int m_standard;
    int m_rapid;
    int m_blitz;
    int m_lask;
    int m_topStandard;
    int m_topRapid;
    int m_topBlitz;
    int m_topLask;
    std::unique_ptr<Date> m_standardRatedSince;
    std::unique_ptr<Date> m_rapidRatedSince;
    std::unique_ptr<Date> m_blitzRatedSince;
    std::unique_ptr<Date> m_laskRatedSince;
  
    std::map<Date, PlayerHistoryRecord> m_history;

};