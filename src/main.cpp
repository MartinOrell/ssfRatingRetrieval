#include <iostream>
#include <map>
#include "MyCurl.h"
#include "Date.h"
#include "RatingList.h"
#include "PlayerList.h"

#include <filesystem>

#include <fstream>
#include <cstdlib>

std::string getClubFilename(const std::string& saveDataFilename, const std::string clubName){
    
    std::string modClubName(clubName);

    size_t index = modClubName.find(" ");
    while(index != std::string::npos){
        modClubName.replace(index,1,"_");
        index = modClubName.find(" ", index);
    }

    index = modClubName.find(",");
    while(index != std::string::npos){
        modClubName.replace(index,1,"");
        index = modClubName.find(",", index);
    }

    index = modClubName.find(".");
    while(index != std::string::npos){
        modClubName.replace(index,1,"");
        index = modClubName.find(".", index);
    }
    
    index = modClubName.find("Å");
    while(index != std::string::npos){
        modClubName.replace(index,2,"A");
        index = modClubName.find("Å", index);
    }

    index = modClubName.find("Ä");
    while(index != std::string::npos){
        modClubName.replace(index,2,"A");
        index = modClubName.find("Ä",index);
    }

    index = modClubName.find("Ö");
    while(index != std::string::npos){
        modClubName.replace(index,2,"O");
        index = modClubName.find("Ö",index);
    }

    index = modClubName.find("å");
    while(index != std::string::npos){
        modClubName.replace(index,2,"a");
        index = modClubName.find("å",index);
    }

    index = modClubName.find("ä");
    while(index != std::string::npos){
        modClubName.replace(index,2,"a");
        index = modClubName.find("ä",index);
    }

    index = modClubName.find("ö");
    while(index != std::string::npos){
        modClubName.replace(index,2,"o");
        index = modClubName.find("ö",index);
    }

    return saveDataFilename + "/" + modClubName;
}

int main(int argc, char* argv[]){

    if (argc < 5){
        std::cout << "Not enough command line arguments" << std::endl;
        std::cout << "Program should be called with: " << std::endl;
        std::cout << "[Club name] [Club id] [start date] [end date]" << std::endl;
        std::cout << "or" << std::endl;
        std::cout << "[Club name] [Club id] [start date] [end date] -S [special member date] [special rating date]" << std::endl;
        std::cout << "with date format: yyyy-mm-dd" << std::endl;
        return 1;
    }

    int clubId{atoi(argv[2])};
    std::string clubName = argv[1];
    Date startDate(argv[3]);
    Date endDate(argv[4]);

    Date specialMemberDate(3000,12);
    Date specialRatingDate(3001,1);
    bool useSpecialDate(false);
    if(argc > 7){
        useSpecialDate = true;
        specialMemberDate = Date(argv[6]);
        specialRatingDate = Date(argv[7]);
    }

    std::string saveDataFilename = "saveData";

    if(!std::filesystem::exists(saveDataFilename)){
        std::cout << "Create saveData folder" << std::endl;
        bool success;
        success = std::filesystem::create_directory(saveDataFilename);
        if(!success){
            std::cout << "Failed to create saveData folder" << std::endl;
            return 1;
        }
    }

    std::string clubFilename = getClubFilename(saveDataFilename, clubName);

    if(!std::filesystem::exists(clubFilename)){
        std::cout << "Create " << clubName << " club folder" << std::endl;
        bool success;
        success = std::filesystem::create_directory(clubFilename);
        if(!success){
            std::cout << "Failed to create club folder" << std::endl;
            return 1;
        }
    }

    std::map<Date,RatingList> history;

    MyCurl curl;

    std::cout << "Load ratinglists for " << clubName << " (" << clubId << ")" << std::endl;
    for(Date date(startDate); date <= Date(endDate); ++date){
        RatingList ratingList(date, clubId, clubFilename);
        if(!ratingList.load(&curl)){
            std::cout << "Failed to load ratinglist " << date.toString() << std::endl;
            return 1;
        }
        history.insert({date, ratingList});
        std::cout << "Loaded " << ratingList.getSize() << " players " << date.toString() << std::endl;
    }
    std::cout << "Ratinglists loaded" << std::endl;

    if(useSpecialDate){
        std::cout << "Load special" << std::endl;
        RatingList ratingList(specialRatingDate, clubId, clubFilename);
        if(!(ratingList.loadSpecial(&curl, specialMemberDate))){
            std::cout << "Failed to load special ratinglist " << specialRatingDate.toString() << " from members at " << specialMemberDate.toString();
            return 1;
        }
        history.insert({specialRatingDate, ratingList});
        std::cout << "Completed loading special" << std::endl;
        if(endDate < specialRatingDate){
            endDate = specialRatingDate;
        }
    }

    PlayerList players(clubFilename);

    players.load(history);

    std::cout << "Setting missing values (forwards)" << std::endl;

    players.loadMissingValuesFromServer(&curl, endDate);

    std::cout << "Setting missing values (backwards)" << std::endl;

    players.loadMissingValuesFromServerReverse(&curl, startDate);

    std::cout << "Finished receiving missing values" << std::endl;

    if(curl.isInitialized()){
        curl.cleanup();
    }

    players.setCurrentRating(endDate);

    std::cout << "Save results" << std::endl;
    players.save(startDate, endDate);

    std::cout << "Results saved, exiting program" << std::endl;
}