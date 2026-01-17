#include "SSFAPIPlayer.h"

#include <iostream>
#include <fstream>


SSFAPIPlayer::SSFAPIPlayer()
: m_isLoaded(false)
, m_isMember(false)
, m_standardRating{0}
, m_rapidRating{0}
, m_blitzRating{0}
, m_laskRating{0}{}

void removeCommas(std::string& s){
    for(int i = 0; i < s.length();){
        if(s.at(i) == ','){
            s.erase(i);
        }
        else{
            i++;
        }
    }
}

std::optional<int> SSFAPIPlayer::loadFromBuffer(const std::string& readBuffer, int& i){
    int id;
    std::size_t variableEndPos;

    for(;readBuffer.at(i) != '{'; i++){}

    try{
        i += 6; //"id": +1
        variableEndPos = readBuffer.find(',', i);
        id = stoi(readBuffer.substr(i,variableEndPos-i));
        i = variableEndPos;

        i += 14; //"firstName":" +1
        variableEndPos = readBuffer.find('"', i);
        m_firstName = readBuffer.substr(i, variableEndPos-i);
        i = variableEndPos+1;

        i += 13; //"lastName":" +1
        variableEndPos = readBuffer.find('"', i);
        m_lastName = readBuffer.substr(i, variableEndPos-i);
        i = variableEndPos +1;

        i += 14; //"birthdate":" +1
        variableEndPos = i + 4;
        m_yearOfBirth = stoi(readBuffer.substr(i,variableEndPos-i));
        i = variableEndPos +1;

        i += 7; //"sex": +1
        variableEndPos = readBuffer.find(',', i);
        m_isMale = 0 == stoi(readBuffer.substr(i,variableEndPos-i));
        i = variableEndPos;

        i += 10; //"fideid": +1
        variableEndPos = readBuffer.find(',', i);
        m_fideId = stoi(readBuffer.substr(i,variableEndPos-i));
        i = variableEndPos;

        i += 12; //"country":" +1
        variableEndPos = readBuffer.find('"', i);
        m_country = readBuffer.substr(i, variableEndPos-i);
        i = variableEndPos +1;

        i += 9; //"club":" +1
        variableEndPos = readBuffer.find('"', i);
        m_club = readBuffer.substr(i, variableEndPos-i);
        i = variableEndPos +1;

        i += 10; //"clubid": +1
        variableEndPos = readBuffer.find(',', i);
        m_clubId = stoi(readBuffer.substr(i,variableEndPos-i));
        i = variableEndPos;

        i += 7; //"elo:" +1
        if(readBuffer.at(i) == 'n'){
            i+= 4; //null
            
            m_title = "";
            m_standardRating = 0;
            m_standardKValue = 0;
            m_rapidRating = 0;
            m_rapidKValue = 0;
            m_blitzRating = 0;
            m_blitzKValue = 0;
        }
        else{
            i += 10; //"rating": +1
            variableEndPos = readBuffer.find(',', i);
            m_standardRating = stoi(readBuffer.substr(i,variableEndPos-i));
            i = variableEndPos;

            i += 10; //"title":" +1
            variableEndPos = readBuffer.find('"', i);
            m_title = readBuffer.substr(i, variableEndPos-i);
            i = variableEndPos +1;

            i += 25; //"date":"2025-12-01","k": +1
            variableEndPos = readBuffer.find(',', i);
            m_standardKValue = stoi(readBuffer.substr(i,variableEndPos-i));
            i = variableEndPos;

            i += 15; //"rapidRating": +1
            variableEndPos = readBuffer.find(',', i);
            m_rapidRating = stoi(readBuffer.substr(i,variableEndPos-i));
            i = variableEndPos;

            i += 10; //"rapidk": +1
            variableEndPos = readBuffer.find(',', i);
            m_rapidKValue = stoi(readBuffer.substr(i,variableEndPos-i));
            i = variableEndPos;

            i += 15; //"blitzRating": +1
            variableEndPos = readBuffer.find(',', i);
            m_blitzRating = stoi(readBuffer.substr(i,variableEndPos-i));
            i = variableEndPos;

            i += 10; //"blitzk": +1
            variableEndPos = readBuffer.find('}', i);
            m_blitzKValue = stoi(readBuffer.substr(i,variableEndPos-i));
            i = variableEndPos +1;
        }

        i += 8; //"lask": +1
        variableEndPos = readBuffer.find('}', i);
        std::string laskString = readBuffer.substr(i,variableEndPos-i);
        if(laskString == "null"){
            m_laskRating = 0;
        }
        else{
            std::string laskRatingString = laskString.substr(10,4);
            m_laskRating = stoi(laskRatingString);
        }
        i = variableEndPos +1;
    }
    catch(...){
        std::cout << "Failed reading SSF-API-Player from response: " << readBuffer << std::endl;
        return std::nullopt;
    }

    m_isMember = true;

    removeCommas(m_firstName);
    removeCommas(m_lastName);
    removeCommas(m_title);
    removeCommas(m_club);
    removeCommas(m_country);

    return id;
}

std::optional<int> SSFAPIPlayer::loadFromFileStream(std::ifstream& inFile){
    int id;

    try{
        inFile >> id;
        inFile.ignore(1);
        inFile >> m_yearOfBirth;
        inFile.ignore(1);
        std::string gender;
        std::getline(inFile, gender,',');
        m_isMale = gender == "Male";
        std::getline(inFile, m_firstName,',');
        std::getline(inFile, m_lastName,',');
        std::getline(inFile, m_country,',');
        std::getline(inFile, m_club,',');
        inFile >> m_clubId;
        inFile.ignore(1);
        inFile >> m_fideId;
        inFile.ignore(1);
        std::getline(inFile, m_title,',');
        inFile >> m_standardRating;
        inFile.ignore(1);
        inFile >> m_rapidRating;
        inFile.ignore(1);
        inFile >> m_blitzRating;
        inFile.ignore(1);
        inFile >> m_laskRating;
        inFile.ignore(1);
        inFile >> m_standardKValue;
        inFile.ignore(1);
        inFile >> m_rapidKValue;
        inFile.ignore(1);
        inFile >> m_blitzKValue;
        inFile.ignore(1);
        int isMember;
        inFile >> isMember;
        m_isMember = isMember == 1;
        inFile.ignore(1);
        inFile.peek();//Removes "ghost" data at end
    }
    catch(...){
        return std::nullopt;
    }
    return id;
}

std::string SSFAPIPlayer::getFirstName() const{
    return m_firstName;
}

std::string SSFAPIPlayer::getLastName() const{
    return m_lastName;
}

int SSFAPIPlayer::getYearOfBirth() const{
    return m_yearOfBirth;
}

bool SSFAPIPlayer::isMale() const{
    return m_isMale;
}

int SSFAPIPlayer::getFideId() const{
    return m_fideId;
}

std::string SSFAPIPlayer::getCountry() const{
    return m_country;
}

std::string SSFAPIPlayer::getClub() const{
    return m_club;
}

int SSFAPIPlayer::getClubId() const{
    return m_clubId;
}

int SSFAPIPlayer::getStandardRating() const{
    return m_standardRating;
}

std::string SSFAPIPlayer::getTitle() const{
    return m_title;
}

int SSFAPIPlayer::getStandardKValue() const{
    return m_standardKValue;
}

int SSFAPIPlayer::getRapidRating() const{
    return m_rapidRating;
}

int SSFAPIPlayer::getRapidKValue() const{
    return m_rapidKValue;
}

int SSFAPIPlayer::getBlitzRating() const{
    return m_blitzRating;
}

int SSFAPIPlayer::getBlitzKValue() const{
    return m_blitzKValue;
}

int SSFAPIPlayer::getLaskRating() const{
    return m_laskRating;
}

bool SSFAPIPlayer::isMember() const{
    return m_isMember;
}

std::string SSFAPIPlayer::getName() const{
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

bool SSFAPIPlayer::isRated() const{
    return m_standardRating > 0 ||
        m_rapidRating > 0 ||
        m_blitzRating > 0 ||
        m_laskRating > 0;
}

void SSFAPIPlayer::print() const{
    std::cout << "Birth Year: " << m_yearOfBirth << std::endl;
    if(m_isMale){
        std::cout << "Gender: Male" << std::endl;
    }
    else{
        std::cout << "Gender: Female" << std::endl;
    }
    std::cout << "First Name: " << m_firstName << std::endl;
    std::cout << "Last Name: " << m_lastName << std::endl;
    std::cout << "Country: " << m_country << std::endl;
    std::cout << "Club: \"" << m_club << "\"" << std::endl;
    std::cout << "Club Id: " << m_clubId << std::endl;

    std::cout << "FIDE Id: " << m_fideId << std::endl;
    std::cout << "Title: " << m_title << std::endl;
    std::cout << "Standard Rating: " << m_standardRating << std::endl;
    std::cout << "Rapid Rating: " << m_rapidRating << std::endl;
    std::cout << "Blitz Rating: " << m_blitzRating << std::endl;
    std::cout << "LASK Rating: " << m_laskRating << std::endl;

    std::cout << "Standard K Value: " << m_standardKValue << std::endl;
    std::cout << "Rapid K Value: " << m_rapidKValue << std::endl;
    std::cout << "Blitz K Value: " << m_blitzKValue << std::endl;    
}