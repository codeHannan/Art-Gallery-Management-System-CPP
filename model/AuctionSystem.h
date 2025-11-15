#pragma once
#include "Gallery.h"
#include "Artwork.h"
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "utils.h"

extern const std::string auctionDataFile;
extern const std::string auctionWinners;

class AuctionSystem{
    private:
        int auctionID;
        int artworkID;
        int artistID;
        std::string startTime;
        std::string endTime;
        std::string status;
        double startingBid;
    public:
        AuctionSystem() : auctionID(0), artworkID(0), artistID(0), startTime(""), endTime(""), status(""), startingBid(0.0) {}
        AuctionSystem(int auctionID, int artworkID, int artistID, const std::string& startTime, const std::string& endTime, const std::string& status, double startingBid)
            : auctionID(auctionID), artworkID(artworkID), artistID(artistID), startTime(startTime), endTime(endTime), status(status), startingBid(startingBid) {}
        virtual ~AuctionSystem() = default;
        int getAuctionID() const { return this->auctionID; }
        int getArtworkID() const { return this->artworkID; }
        int getArtistID() const { return this->artistID; }
        std::string getStartTime() const { return this->startTime; }
        std::string getEndTime() const { return this->endTime; }
        std::string getStatus() const { return this->status; }
        double getStartingBid() const { return this->startingBid; }
        void setAuctionID(int auctionID) { this->auctionID = auctionID; }
        void setArtworkID(int artworkID) { this->artworkID = artworkID; }
        void setArtistID(int artistID) { this->artistID = artistID; }
        void setStartTime(const std::string& startTime) { this->startTime = startTime; }
        void setEndTime(const std::string& endTime) { this->endTime = endTime; }
        void setStatus(const std::string& status) { this->status = status; }
        void setStartingBid(double startingBid) { this->startingBid = startingBid; }

    std::vector<AuctionSystem> retreiveData(std::string line){
        std::stringstream ss(line);
        AuctionSystem auction;
        std::string fileAuctionID, fileArtworkID, fileArtistID, fileStartTime, fileEndTime, fileStatus, fileStartingBid;
        getline(ss, fileAuctionID, '\x1F');
        getline(ss, fileArtworkID, '\x1F');
        getline(ss, fileArtistID, '\x1F');
        getline(ss, fileStartTime, '\x1F');
        getline(ss, fileEndTime, '\x1F');
        getline(ss, fileStatus, '\x1F');
        getline(ss, fileStartingBid, '\x1F');
        auction.auctionID = std::stoi(fileAuctionID);
        auction.artworkID = std::stoi(fileArtworkID);
        auction.artistID = std::stoi(fileArtistID);
        auction.startTime = fileStartTime;
        auction.endTime = fileEndTime;
        auction.status = fileStatus;
        auction.startingBid = std::stod(fileStartingBid);
        return {auction};
    }

    int assignAuctionID(){
        std::fstream auctionFile;
        auctionFile.open(auctionDataFile, std::ios::in);
        std::string line, lastline, fileAuctionID;
        while(getline(auctionFile, line)) {
            if(!line.empty()) {
                lastline = line;
            }
        }
        if(lastline.empty()) { return 300; }
        std::stringstream ss(lastline);
        getline(ss, fileAuctionID, '\x1F');
        auctionFile.close();
        return std::stoi(fileAuctionID) + 1;
    }
    void displayAuctionInfo() const {
        std::string border(100, '=');
        std::cout << border << std::endl;
        int headingLen = 19;
        int pad = (int)((border.length() - headingLen) / 2);
        std::cout << std::string(pad, ' ') << "\033[1;36mAuction Information\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::cout << std::left << std::setw(18) << "Auction ID:" << auctionID << std::endl;
        std::cout << std::setw(18) << "Artwork ID:" << artworkID << std::endl;
        std::cout << std::setw(18) << "Artist ID:" << artistID << std::endl;
        std::cout << std::setw(18) << "Start Time:" << startTime << std::endl;
        std::cout << std::setw(18) << "End Time:" << endTime << std::endl;
        std::cout << std::setw(18) << "Status:" << status << std::endl;
        std::cout << std::setw(18) << "Starting Bid:" << startingBid << std::endl;
        std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
        std::cout << std::setfill(' ');
    }
    bool createAuction(int artworkID, int artistID, float startBid){
        this->artworkID = artworkID;
        this->artistID = artistID;
        auctionID = assignAuctionID();
        startingBid = startBid;
        time_t currentTime = time(0);
        startTime = ctime(&currentTime);
        if (!startTime.empty() && startTime.back() == '\n') startTime.pop_back();
        currentTime += 7*24*60*60;
        endTime = ctime(&currentTime);
        if (!endTime.empty() && endTime.back() == '\n') endTime.pop_back();
        status = "Open";
        std::fstream auctionFile;
        auctionFile.open(auctionDataFile, std::ios::app);
        auctionFile << auctionID << '\x1F' << artworkID << '\x1F' << artistID << '\x1F' << startTime << '\x1F' << endTime << '\x1F' << startingBid << '\x1F' << status << '\n';
        auctionFile.close();
        std::string border(100, '=');
        std::cout << border << std::endl;
        std::string msg = "Auction Created";
        int pad = (int)((border.length() - msg.length()) / 2);
        std::cout << std::string(pad, ' ') << "\033[1;32m" << msg << "\033[0m" << std::endl;
        std::cout << border << std::endl;
        displayAuctionInfo();
        std::cout << "Press Enter to continue...";
        std::cin.ignore();
        std::cin.get();
        return true;
    }
    void updateStatus(const std::string& newStatus) {
        status = newStatus;
    }
};