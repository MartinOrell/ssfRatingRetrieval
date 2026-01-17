#include "PlayerList.h"

#include "MyCurl.h"

#include <iostream>

#include <fstream>

#include <ranges>

const std::string PlayerList::getFileName(const std::string&date){
    return "" + std::string(m_filePath) + "/rating" + date + ".csv";
}

const std::string getURL(const std::string& date, const int& playerId){
    return "https://member.schack.se/public/api/v1/player/" + std::to_string(playerId) + "/date/" + date;
}

PlayerList::PlayerList(const std::string& filePath)
: m_filePath(filePath){
    if(m_filePath.back() == 0){
        m_filePath.pop_back();
    }
}

void PlayerList::load(const std::map<Date,RatingList>& ratingHistory){
    for(const auto ratingList : ratingHistory){
        const Date date = ratingList.first;
        std::cout << "load from history " << date.toString() << std::endl;
        for(const auto playerId: ratingList.second.getPlayerIds()){

            auto it = m_players.find(playerId);
            if(it == m_players.end()){
                Player player;
                player.load(date,ratingList.second.getPlayer(playerId));
                if(player.isMemberAt(date)){
                    player.setMembership(date,true);
                }
                
                if(player.isRated(date)){
                    m_players.insert({playerId,std::move(player)});
                }
                else{
                    auto it2 = ratingHistory.find(date+1);
                    if(it2 != ratingHistory.end()){
                        if(it2->second.isRated(playerId)){
                            m_players.insert({playerId,std::move(player)});
                        }
                    }
                }
            }
            else{
                it->second.load(date, ratingList.second.getPlayer(playerId));
                if(it->second.isMemberAt(date)){
                    it->second.setMembership(date,true);
                }
            }
        }
    }
}

bool PlayerList::loadMissingValuesFromServer(MyCurl* curl, const Date& endDate){
    int numPlayers = m_players.size();
    int currentPlayer = 0;
    for(auto& player: m_players){
        currentPlayer++;

        Date startDate(player.second.getFirstRatingDate());

        for(Date date(player.second.getFirstRatingDate()); date <= endDate; ++date){

            if(player.second.hasHistoryAt(date)){
                continue;
            }

            if(!curl->isInitialized()){
                std::cout << "PlayerList: init curl" << std::endl;
                if(!(curl->init())){
                    std::cout << "Failed to init curl" << std::endl;
                    return false;
                }
            }

            std::cout << "Request data for " << player.second.getName() << " (" << currentPlayer << "/" << numPlayers << ") " << date.toString() << std::endl;
            auto readBufferResult = curl->getStringData(getURL(date.toString(),player.first));
            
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

            player.second.load(date,ssfPlayer);
            player.second.setMembership(date,false);
        }
    }
    return true;
}

bool PlayerList::loadMissingValuesFromServerReverse(MyCurl* curl, const Date& endDate){

    int numPlayers = m_players.size();
    int currentPlayer = 0;
    for(auto& player: m_players){
        currentPlayer++;

        Date startDate(player.second.getFirstRatingDate());

        for(Date date(player.second.getFirstRatingDate()); endDate <= date; --date){

            if(player.second.hasHistoryAt(date)){
                if(!player.second.isRated(date)){
                    break;
                }
                continue;
            }

            if(!curl->isInitialized()){
                std::cout << "PlayerList: init curl" << std::endl;
                if(!(curl->init())){
                    std::cout << "Failed to init curl" << std::endl;
                    return false;
                }
            }

            std::cout << "Request data for " << player.second.getName() << " (" << currentPlayer << "/" << numPlayers << ") " << date.toString() << std::endl;
            auto readBufferResult = curl->getStringData(getURL(date.toString(),player.first));
            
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

            player.second.load(date,ssfPlayer);
            player.second.setMembership(date,false);

            if(!player.second.isRated(date)){
                break;
            }
        }
    }
    return true;
}

void PlayerList::setCurrentRating(const Date& date){
    for(auto& player: m_players){
        player.second.setCurrentRating(date);
    }
}

bool PlayerList::save(const Date& startDate, const Date& endDate){
    std::ofstream outStandardRatingFile;
    outStandardRatingFile.open("" + m_filePath + "/standardRating.csv");

    if(!outStandardRatingFile.is_open()){
        std::cout << "Failed to open standard rating output file" << std::endl;
        return false;
    }

    std::ofstream outRapidRatingFile;
    outRapidRatingFile.open("" + m_filePath + "/rapidRating.csv");

    if(!outRapidRatingFile.is_open()){
        std::cout << "Failed to open rapid rating output file" << std::endl;
        return false;
    }

    std::ofstream outBlitzRatingFile;
    outBlitzRatingFile.open("" + m_filePath + "/blitzRating.csv");

    if(!outBlitzRatingFile.is_open()){
        std::cout << "Failed to open blitz rating output file" << std::endl;
        return false;
    }

    std::ofstream outLaskRatingFile;
    outLaskRatingFile.open("" + m_filePath + "/laskRating.csv");

    if(!outLaskRatingFile.is_open()){
        std::cout << "Failed to open lask rating output file" << std::endl;
        return false;
    }

    std::ofstream outPlayerProfilesFile;
    outPlayerProfilesFile.open("" + m_filePath + "/profiles.csv");

    if(!outPlayerProfilesFile.is_open()){
        std::cout << "Failed to open player profile output file" << std::endl;
        return false;
    }

    std::ofstream outMembersFile;
    outMembersFile.open("" + m_filePath + "/members.csv");

    if(!outMembersFile.is_open()){
        std::cout << "Failed to open member output file" << std::endl;
        return false;
    }

    std::ofstream outTitlesFile;
    outTitlesFile.open("" + m_filePath + "/titles.csv");

    if(!outTitlesFile.is_open()){
        std::cout << "Failed to open title output file" << std::endl;
        return false;
    }

    std::ofstream outAffiliationsFile;
    outAffiliationsFile.open("" + m_filePath + "/affiliations.csv");

    if(!outAffiliationsFile.is_open()){
        std::cout << "Failed to open affiliation output file" << std::endl;
        return false;
    }

    outStandardRatingFile << "SSF id,";
    outRapidRatingFile << "SSF id,";
    outBlitzRatingFile << "SSF id,";
    outLaskRatingFile << "SSF id,";

    outPlayerProfilesFile << "SSF id,First Name,Last Name,YOB,Gender,Last Membership,Country,Main Club,FIDE id,Club Id,Title,Standard,Rapid,Blitz,Top Standard,Top Rapid,Top Blitz,Standard Rated Since,Rapid Rated Since,Blitz Rated since\n";

    outMembersFile << "SSF id,";
    outTitlesFile << "SSF id,";
    outAffiliationsFile << "SSF id,";

    std::vector<int> playerIds;

    for(const auto& player : m_players){
        playerIds.push_back(player.first);
        
        outStandardRatingFile << player.first << ",";
        outRapidRatingFile << player.first << ",";
        outBlitzRatingFile << player.first << ",";
        outLaskRatingFile << player.first << ",";

        outMembersFile << player.first << ",";
        outTitlesFile << player.first << ",";
        outAffiliationsFile << player.first << ",,,";

        std::string genderString;
        if(player.second.isMale()){
            genderString = "Male";
        }
        else{
            genderString = "Female";
        }

        outPlayerProfilesFile << player.first << ","
            << player.second.getFirstName() << ","
            << player.second.getLastName() << ","
            << player.second.getYearOfBirth() << ","
            << genderString << ","
            << player.second.getLastMembershipString() << ","
            << player.second.getCountry() << ","
            << player.second.getClub() << ","
            << player.second.getFideId() << ","
            << player.second.getClubId() << ","
            << player.second.getTitle() << ","
            << player.second.getStandardRating() << ","
            << player.second.getRapidRating() << ","
            << player.second.getBlitzRating() << ","
            << player.second.getTopStandardRating() << ","
            << player.second.getTopRapidRating() << ","
            << player.second.getTopBlitzRating() << ","
            << player.second.getStandardRatedSinceString() << ","
            << player.second.getRapidRatedSinceString() << ","
            << player.second.getBlitzRatedSinceString() << "\n";
    }

    outStandardRatingFile << "\n,";
    outRapidRatingFile << "\n,";
    outBlitzRatingFile << "\n,";
    outLaskRatingFile << "\n,";

    outMembersFile << "\n,";
    outTitlesFile << "\n,";
    outAffiliationsFile << "\n,";

    

    for(const auto& player : m_players){
        std::string fullName;
        std::string title = player.second.getTitle();
        if(title.length() != 0){
            fullName += title + " ";
        }
        fullName += player.second.getFirstName() + " " + player.second.getLastName();
        outStandardRatingFile << fullName << ",";
        outRapidRatingFile << fullName << ",";
        outBlitzRatingFile << fullName << ",";
        outLaskRatingFile << fullName << ",";

        outMembersFile << fullName << ",";
        outTitlesFile << fullName << ",";
        outAffiliationsFile << fullName << ",,,";
    }
    outStandardRatingFile << "\n";
    outRapidRatingFile << "\n";
    outBlitzRatingFile << "\n";
    outLaskRatingFile << "\n";

    outMembersFile << "\n";
    outTitlesFile << "\n";

    outAffiliationsFile << "\n";
    for(int i = 0; i < m_players.size(); i++){
        outAffiliationsFile << ",Country,Club,Club id";
    }
    outAffiliationsFile << "\n";

    for(Date date(startDate); date <= Date(endDate); ++date){
        outStandardRatingFile << date.toString() << ",";
        outRapidRatingFile << date.toString() << ",";
        outBlitzRatingFile << date.toString() << ",";
        outLaskRatingFile << date.toString() << ",";

        outMembersFile << date.toString() << ",";
        outTitlesFile << date.toString() << ",";
        outAffiliationsFile << date.toString() << ",";
        for(int i = 0; i < m_players.size(); i++){

            if(!m_players.at(playerIds.at(i)).hasHistoryAt(date)){
                outStandardRatingFile << ",";
                outRapidRatingFile << ",";
                outBlitzRatingFile << ",";
                outLaskRatingFile << ",";
                outMembersFile << ",";
                outTitlesFile << ",";
                outAffiliationsFile << ",,,";
                continue;
            }


            if(m_players.at(playerIds.at(i)).getStandardRatingAt(date) > 0){
                outStandardRatingFile << m_players.at(playerIds.at(i)).getStandardRatingAt(date);
            }
            outStandardRatingFile << ",";

            if(m_players.at(playerIds.at(i)).getRapidRatingAt(date) > 0){
                outRapidRatingFile << m_players.at(playerIds.at(i)).getRapidRatingAt(date);
            }
            outRapidRatingFile << ",";

            if(m_players.at(playerIds.at(i)).getBlitzRatingAt(date) > 0){
                outBlitzRatingFile << m_players.at(playerIds.at(i)).getBlitzRatingAt(date);
            }
            outBlitzRatingFile << ",";

            if(m_players.at(playerIds.at(i)).getLaskRatingAt(date) > 0){
                outLaskRatingFile << m_players.at(playerIds.at(i)).getLaskRatingAt(date);
            }
            outLaskRatingFile << ",";

            if(m_players.at(playerIds.at(i)).isMemberAt(date)){
                outMembersFile << "1,";
            }
            else{
                outMembersFile << "0,";
            }

            outTitlesFile << m_players.at(playerIds.at(i)).getTitleAt(date) << ",";
            outAffiliationsFile << m_players.at(playerIds.at(i)).getCountryAt(date) << ","
                << m_players.at(playerIds.at(i)).getClubAt(date) << ","
                << m_players.at(playerIds.at(i)).getClubIdAt(date) << ",";
        }
        outStandardRatingFile << "\n";
        outRapidRatingFile << "\n";
        outBlitzRatingFile << "\n";
        outLaskRatingFile << "\n";
        outMembersFile << "\n";
        outTitlesFile << "\n";
        outAffiliationsFile << "\n";
    }


    for(Date date(startDate); date <= Date(endDate); ++date){
        std::ofstream outFile;
        outFile.open(getFileName(date.toString()));

        if(!outFile.is_open()){
            std::cout << "failed to open output file" << std::endl;
            return false;
        }

        outFile << "SSF id,YOB,Gender,First Name,Last Name,Country,Main Club,Club id,FIDE id,Title,Standard,Rapid,Blitz,LASK,S_K,R_K,B_K,Is Member\n";

        for(const auto& player: m_players){

            if(!player.second.hasHistoryAt(date)){
                continue;
            }

            std::string gender;
            if(player.second.isMale()){
                gender = "Male";
            }
            else{
                gender = "Female";
            }

            std::string isMemberString;
            if(player.second.isMemberAt(date)){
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
                << player.second.getCountryAt(date) << ","
                << player.second.getClubAt(date) << ","
                << player.second.getClubIdAt(date) << ","
                << player.second.getFideId() << ","
                << player.second.getTitleAt(date) << ","
                << player.second.getStandardRatingAt(date) << ","
                << player.second.getRapidRatingAt(date) << ","
                << player.second.getBlitzRatingAt(date) << ","
                << player.second.getLaskRatingAt(date) << ","
                << player.second.getStandardKValueAt(date) << ","
                << player.second.getRapidKValueAt(date) << ","
                << player.second.getBlitzKValueAt(date) << ","
                << isMemberString << "\n";    
        }
    }
    return true;
}