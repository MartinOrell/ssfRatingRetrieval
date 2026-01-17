#include "Player.h"

#include <iostream>

Player::Player()
: m_standard{0}
, m_rapid{0}
, m_blitz{0}
, m_lask{0}
, m_topStandard{0}
, m_topRapid{0}
, m_topBlitz{0}
, m_topLask{0}{}

void Player::load(const Date& date, const SSFAPIPlayer& ssfPlayer){

    if(m_history.size() == 0){
        m_firstName = ssfPlayer.getFirstName();
        m_lastName = ssfPlayer.getLastName();
        m_yearOfBirth = ssfPlayer.getYearOfBirth();
        m_isMale = ssfPlayer.isMale();

        m_title = ssfPlayer.getTitle();
        m_fideId = ssfPlayer.getFideId();
        m_country = ssfPlayer.getCountry();
        m_club = ssfPlayer.getClub();
        m_clubId = ssfPlayer.getClubId();
        m_standard = ssfPlayer.getStandardRating();
        m_rapid = ssfPlayer.getRapidRating();
        m_blitz = ssfPlayer.getBlitzRating();
        m_lask = ssfPlayer.getLaskRating();
    }
    else if(m_history.rbegin()->first < date){
        m_title = ssfPlayer.getTitle();
        m_fideId = ssfPlayer.getFideId();
        m_country = ssfPlayer.getCountry();
        m_club = ssfPlayer.getClub();
        m_clubId = ssfPlayer.getClubId();
        m_standard = ssfPlayer.getStandardRating();
        m_rapid = ssfPlayer.getRapidRating();
        m_blitz = ssfPlayer.getBlitzRating();
        m_lask = ssfPlayer.getLaskRating();
    }

    if(ssfPlayer.getStandardRating() > m_topStandard){
        m_topStandard = ssfPlayer.getStandardRating();
    }

    if(ssfPlayer.getRapidRating() > m_topRapid){
        m_topRapid = ssfPlayer.getRapidRating();
    }

    if(ssfPlayer.getBlitzRating() > m_topBlitz){
        m_topBlitz = ssfPlayer.getBlitzRating();
    }

    if(ssfPlayer.getLaskRating() > m_topLask){
        m_topLask = ssfPlayer.getLaskRating();
    }

    if(ssfPlayer.getStandardRating() > 0){
        if(!m_standardRatedSince){
            m_standardRatedSince = std::make_unique<Date>(date);
        }
        else if(date < *m_standardRatedSince){
            *m_standardRatedSince = date;
        }
    }

    if(ssfPlayer.getRapidRating() > 0){
        if(!m_rapidRatedSince){
            m_rapidRatedSince = std::make_unique<Date>(date);
        }
        else if(date < *m_rapidRatedSince){
            *m_rapidRatedSince = date;
        }
    }

    if(ssfPlayer.getBlitzRating() > 0){
        if(!m_blitzRatedSince){
            m_blitzRatedSince = std::make_unique<Date>(date);
        }
        else if(date < *m_blitzRatedSince){
            *m_blitzRatedSince = date;
        }
    }

    if(ssfPlayer.getLaskRating() > 0){
        if(!m_laskRatedSince){
            m_laskRatedSince = std::make_unique<Date>(date);
        }
        else if(date < *m_laskRatedSince){
            *m_laskRatedSince = date;
        }
    }

    PlayerHistoryRecord record;
    record.title = ssfPlayer.getTitle();
    record.standard = ssfPlayer.getStandardRating();
    record.rapid = ssfPlayer.getRapidRating();
    record.blitz = ssfPlayer.getBlitzRating();
    record.lask = ssfPlayer.getLaskRating();
    record.standardK = ssfPlayer.getStandardKValue();
    record.rapidK = ssfPlayer.getRapidKValue();
    record.blitzK = ssfPlayer.getBlitzKValue();
    record.isMember = ssfPlayer.isMember();
    record.country = ssfPlayer.getCountry();
    record.club = ssfPlayer.getClub();
    record.clubId = ssfPlayer.getClubId();
    m_history.insert({date,record});
}

bool Player::isMale() const{
    return m_isMale;
}

std::string Player::getClub() const{
    return m_club;
}

std::string Player::getFirstName() const{
    return m_firstName;
}

std::string Player::getLastName() const{
    return m_lastName;
}

int Player::getYearOfBirth() const{
    return m_yearOfBirth;
}

std::string Player::getCountry() const{
    return m_country;
}

int Player::getFideId() const{
    return m_fideId;
}

int Player::getClubId() const{
    return m_clubId;
}

std::string Player::getTitle() const{
    return m_title;
}

int Player::getStandardRating() const{
    return m_standard;
}

int Player::getRapidRating() const{
    return m_rapid;
}

int Player::getBlitzRating() const{
    return m_blitz;
}

int Player::getLaskRating() const{
    return m_lask;
}

int Player::getTopStandardRating() const{
    return m_topStandard;
}

int Player::getTopRapidRating() const{
    return m_topRapid;
}

int Player::getTopBlitzRating() const{
    return m_topBlitz;
}

int Player::getTopLaskRating() const{
    return m_topLask;
}

int Player::getStandardRatingAt(const Date& date) const{
    return m_history.at(date).standard;
}

int Player::getRapidRatingAt(const Date& date) const{
    return m_history.at(date).rapid;
}

int Player::getBlitzRatingAt(const Date& date) const{
    return m_history.at(date).blitz;
}

int Player::getLaskRatingAt(const Date& date) const{
    return m_history.at(date).lask;
}

int Player::getStandardKValueAt(const Date& date) const{
    return m_history.at(date).standardK;
}

int Player::getRapidKValueAt(const Date& date) const{
    return m_history.at(date).rapidK;
}

int Player::getBlitzKValueAt(const Date& date) const{
    return m_history.at(date).blitzK;
}

bool Player::isMemberAt(const Date& date) const{
    return m_history.at(date).isMember;
}

std::string Player::getTitleAt(const Date& date) const{
    return m_history.at(date).title;
}

std::string Player::getCountryAt(const Date& date) const{
    return m_history.at(date).country;
}

std::string Player::getClubAt(const Date& date) const{
    return m_history.at(date).club;
}

int Player::getClubIdAt(const Date& date) const{
    return m_history.at(date).clubId;
}

std::string Player::getLastMembershipString() const{
    if(m_lastMembership){
        return m_lastMembership->toString();
    }
    return "";
}

std::string Player::getStandardRatedSinceString() const{
    if(m_standardRatedSince){
        return m_standardRatedSince->toString();
    }
    return "";
}

std::string Player::getRapidRatedSinceString() const{
    if(m_rapidRatedSince){
        return m_rapidRatedSince->toString();
    }
    return "";
}

std::string Player::getBlitzRatedSinceString() const{
    if(m_blitzRatedSince){
        return m_blitzRatedSince->toString();
    }
    return "";
}

std::string Player::getLaskRatedSinceString() const{
    if(m_laskRatedSince){
        return m_laskRatedSince->toString();
    }
    return "";
}

bool Player::isRated(const Date& date) const{
    if(!hasHistoryAt(date)){
        return false;
    }
    return m_history.at(date).standard > 0 ||
        m_history.at(date).rapid > 0 ||
        m_history.at(date).blitz > 0 ||
        m_history.at(date).lask > 0;
}

Date Player::getFirstRatingDate() const{
    Date date(3000,1);
    if(m_standardRatedSince){
        date = *m_standardRatedSince;
    }
    if(m_rapidRatedSince && *m_rapidRatedSince < date){
        date = *m_rapidRatedSince;
    }
    if(m_blitzRatedSince && *m_blitzRatedSince < date){
        date = *m_blitzRatedSince;
    }
    if(m_laskRatedSince && *m_laskRatedSince < date){
        date = *m_laskRatedSince;
    }
    return date;
}

std::string Player::getName() const{
    std::string out;
    if(m_firstName.length() == 0){
        return "<Name Missing>";
    }

    if(m_title.length() > 0){
        out.append(m_title);
        out.append(" ");
    }
    out.append(m_firstName);
    out.append(" ");
    out.append(m_lastName);
    return out;
}

bool Player::hasHistoryAt(const Date& date) const{
    return m_history.find(date) != m_history.end();
}

void Player::setMembership(const Date& date, const bool isMember){

    if(isMember){
        if(!m_lastMembership){
            m_lastMembership = std::make_unique<Date>(date);
        }
        else if(*m_lastMembership < date){
            *m_lastMembership = date;
        }  
    }
    m_history.at(date).isMember = isMember;
}

void Player::setCurrentRating(const Date& date){
    if(m_history.count(date) == 0){
        std::cout << getName() << " missing history at " << date.toString() << std::endl;
        return;
    }
    m_title = m_history.at(date).title;
    m_standard = m_history.at(date).standard;
    m_rapid = m_history.at(date).rapid;
    m_blitz = m_history.at(date).blitz;
    m_lask = m_history.at(date).lask;
    m_country = m_history.at(date).country;
    m_club = m_history.at(date).club;
    m_clubId = m_history.at(date).clubId;
}