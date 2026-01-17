#include "RatingList.h"



#include <fstream>

#include <iostream>

#include <filesystem>

const std::string RatingList::getFileName(){
    return "" + std::string(m_filePath) + "/rating" + m_date.toString() + ".csv";
}

const std::string RatingList::getURL(){
    return "https://member.schack.se/public/api/v1/ratinglist/club/" +
        std::to_string(m_clubId) +
        "/date/" +
        m_date.toString() +
        "/ratingtype/1/category/0";
}

const std::string getPlayerURL(const std::string& date, const int& playerId){
    return "https://member.schack.se/public/api/v1/player/" +
    std::to_string(playerId) +
    "/date/" +
    date;
}

RatingList::RatingList(const Date& date, const int clubId, const std::string& filePath)
: m_date(date)
, m_clubId(clubId)
, m_filePath(filePath){
    if(m_filePath.back() == 0){
        m_filePath.pop_back();
    }
}

std::vector<int> RatingList::getPlayerIds() const{
    std::vector<int> ids;
    for(const auto player : m_players){
        ids.push_back(player.first);
    }
    return ids;
}

std::string RatingList::getFirstName(const int playerId) const{
    return m_players.at(playerId).getFirstName();
}

std::string RatingList::getLastName(const int playerId) const{
    return m_players.at(playerId).getLastName();
}

std::string RatingList::getTitle(const int playerId) const{
    return m_players.at(playerId).getTitle();
}

int RatingList::getYearOfBirth(const int playerId) const{
    return m_players.at(playerId).getYearOfBirth();
}

bool RatingList::isMale(const int playerId) const{
    return m_players.at(playerId).isMale();
}

int RatingList::getFideId(const int playerId) const{
    return m_players.at(playerId).getFideId();
}

std::string RatingList::getCountry(const int playerId) const{
    return m_players.at(playerId).getCountry();
}

std::string RatingList::getClubName(const int playerId) const{
    return m_players.at(playerId).getClub();
}

int RatingList::getClubId(const int playerId) const{
    return m_players.at(playerId).getClubId();
}

bool RatingList::isMember(const int playerId) const{
    return m_players.at(playerId).isMember();
}

int RatingList::getStandardRating(const int playerId) const{
    return m_players.at(playerId).getStandardRating();
}

int RatingList::getRapidRating(const int playerId) const{
    return m_players.at(playerId).getRapidRating();
}

int RatingList::getBlitzRating(const int playerId) const{
    return m_players.at(playerId).getBlitzRating();
}

int RatingList::getLaskRating(const int playerId) const{
    return m_players.at(playerId).getLaskRating();
}

int RatingList::getStandardKValue(const int playerId) const{
    return m_players.at(playerId).getStandardKValue();
}

int RatingList::getRapidKValue(const int playerId) const{
    return m_players.at(playerId).getRapidKValue();
}
int RatingList::getBlitzKValue(const int playerId) const{
    return m_players.at(playerId).getBlitzKValue();
}

bool RatingList::load(MyCurl* curl){

    if(loadFromFile()){
        return true;
    }

    if(loadFromServer(curl)){
        saveToFile();
        return true;
    }

    return false;
}

bool RatingList::loadSpecial(MyCurl* curl, const Date& memberDate){

    Date ratingDate(m_date);
    m_date = memberDate;

    if(!loadFromServer(curl)){
        return false;
    }
    std::cout << "loaded members at " << memberDate.toString() << std::endl;

    int numPlayers = m_players.size();
    int currentPlayer = 0;
    for(auto& player: m_players){
        currentPlayer++;

        if(!curl->isInitialized()){
            std::cout << "PlayerList: init curl" << std::endl;
            if(!(curl->init())){
                std::cout << "Failed to init curl" << std::endl;
                return false;
            }
        }

        std::cout << "Request data for " << player.second.getName() <<
            " (" << currentPlayer << "/" << numPlayers << ") " <<
            ratingDate.toString() << std::endl;
            
        auto readBufferResult = curl->getStringData(getPlayerURL(ratingDate.toString(),player.first));
        
        if(!readBufferResult.has_value()){
            std::cout << "Failed receiving data" << std::endl;
            return false;
        }
        
        std::string readBuffer = readBufferResult.value();
        
        std::cout << "Data received" << std::endl;

        int i = 0;

        SSFAPIPlayer ssfPlayer;
        auto id_o = ssfPlayer.loadFromBuffer(readBuffer, i);

        if(!id_o.has_value()){
            return false;
        }

        player.second = ssfPlayer;
    }

    m_date = ratingDate;
    return true;
}

SSFAPIPlayer RatingList::getPlayer(const int playerId) const{
    return m_players.at(playerId);
}

void RatingList::print() const{
    for(auto player: m_players){
        std::cout << "SFF Id: " << player.first << std::endl;
        player.second.print();
    }
}

bool RatingList::loadFromFile(){

    std::string fileName = getFileName();

    if(!std::filesystem::exists(fileName)){
        return false;
    }

    std::ifstream inFile;

    inFile.open(fileName);

    if(!inFile.is_open()){
        std::cout << "Failed to open file: " << fileName << std::endl;
        return false;
    }

    inFile.ignore(255,'\n');

    while(!inFile.eof()){

        SSFAPIPlayer ssfPlayer;
        auto id_o = ssfPlayer.loadFromFileStream(inFile);

        if(!id_o.has_value()){
            std::cout << "Failed reading " << ssfPlayer.getName() << " from file: " << fileName << std::endl;
            return false;
        }
        
        m_players.insert({id_o.value(), ssfPlayer});
    }
    inFile.close();

    return true;
}

bool RatingList::loadFromServer(MyCurl *curl){

    if(!curl->isInitialized()){
        std::cout << "RatingList: init curl" << std::endl;
        if(!(curl->init())){
            std::cout << "Failed to init curl" << std::endl;
            return false;
        }
    }

    std::cout << "Request club data " << m_date.toString() << std::endl;

    auto readBufferResult = curl->getStringData(getURL());

    if(!readBufferResult.has_value()){
        std::cout << "Failed receiving data" << std::endl;
        return false;
    }

    std::string readBuffer = readBufferResult.value();

    
    std::cout << "Data received" << std::endl;
    

    for(int i = 0; i < readBuffer.size(); i++){
        if(readBuffer.at(i) == '{'){

            SSFAPIPlayer ssfPlayer;

            auto id_o = ssfPlayer.loadFromBuffer(readBuffer, i);

            if(!id_o.has_value()){
                return false;
            }

            int id = id_o.value();

            if(m_date <= Date(2016,5) && m_date.month % 4 == 1){
                std::cout << "Request LASK for " << ssfPlayer.getName() << " " << m_date.toString() << std::endl;
                auto readBufferResult2 = curl->getStringData(getPlayerURL(m_date.toString(), id));
                if(!readBufferResult2.has_value()){
                    std::cout << "Failed receiving data" << std::endl;
                    return false;
                }

                std::string readBuffer2 = readBufferResult2.value();

                int i2 = 0;
                auto id2_o = ssfPlayer.loadFromBuffer(readBuffer2, i2);

                if(!id2_o.has_value()){
                    std::cout << "Failed reading data" << std::endl;
                    return false;
                }
                
                std::cout << "Data received" << std::endl;
            }

            m_players.insert({id, ssfPlayer});
        }
    }
    return true;
}

bool RatingList::isRated(const int playerId) const{
    auto it = m_players.find(playerId);
    if(it == m_players.end()){
        return false;
    }
    return m_players.at(playerId).isRated();
}

int RatingList::getSize() const{
    return m_players.size();
}

bool RatingList::saveToFile(){

    std::ofstream outFile;
    outFile.open(getFileName());

    if(!outFile.is_open()){
        std::cout << "Failed to open output file" << std::endl;
        return false;
    }

    outFile << "SSF id,YOB,Gender,First Name,Last Name,Country,Main Club,Club id,FIDE id,Title,Standard,Rapid,Blitz,LASK,S_K,R_K,B_K,Is Member\n";

    for(const auto player: m_players){
        std::string gender;
        if(player.second.isMale()){
            gender = "Male";
        }
        else{
            gender = "Female";
        }
        
        std::string club = player.second.getClub();
        for(int i = 0; i < club.size(); i++){
            if(club.at(i) == ','){
                club.erase(i,1);
                i--;
            }
        }

        std::string isMemberString;
        if(player.second.isMember()){
            isMemberString = "1";
        }
        else{
            isMemberString = "0";
        }

        outFile << player.first << "," 
            << player.second.getYearOfBirth() << ","
            << gender << ","
            << player.second.getFirstName() << ","
            << player.second.getLastName() << ","
            << player.second.getCountry() << ","
            << club << ","
            << player.second.getClubId() << ","
            << player.second.getFideId() << ","
            << player.second.getTitle() << ","
            << player.second.getStandardRating() << ","
            << player.second.getRapidRating() << ","
            << player.second.getBlitzRating() << ","
            << player.second.getLaskRating() << ","
            << player.second.getStandardKValue() << ","
            << player.second.getRapidKValue() << ","
            << player.second.getBlitzKValue() << ","
            << isMemberString << "\n";    
    }
    return true;
}