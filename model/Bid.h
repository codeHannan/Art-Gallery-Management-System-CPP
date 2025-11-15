#pragma once
#include <fstream>
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "utils.h"

extern const std::string bidsDataFile;

class Bid{
    private:
        int bidID;
        int auctionID;
        int bidderID;
        double bidAmount;
        std::string bidTime;
        bool isWinningBid;
    public:
        virtual ~Bid() = default;
        int getBidID() const { return this->bidID; }
        int getAuctionID() const { return this->auctionID; }
        int getBidderID() const { return this->bidderID; }
        double getBidAmount() const { return this->bidAmount; }
        std::string getBidTime() const { return this->bidTime; }
        bool getIsWinningBid() const { return this->isWinningBid; }
        void setBidID(int bidID) { this->bidID = bidID; }
        void setAuctionID(int auctionID) { this->auctionID = auctionID; }
        void setBidderID(int bidderID) { this->bidderID = bidderID; }
        void setBidAmount(double bidAmount) { this->bidAmount = bidAmount; }
        void setBidTime(const std::string& bidTime) { this->bidTime = bidTime; }
        void setIsWinningBid(bool isWinningBid) { this->isWinningBid = isWinningBid; }
    Bid(){
        this->bidID = 0;
        this->auctionID = 0;
        this->bidderID = 0;
        this->bidAmount = 0;
        this->bidAmount = 0;
        this->isWinningBid = false;
    }
    Bid(int auctionID, int bidderID, double bidAmount){
        this->bidID = assignBidID();
        this->auctionID = auctionID;
        this->bidderID = bidderID;
        this->bidAmount = bidAmount;
        time_t currentTime = time(0);
        this-> bidTime = ctime(&currentTime);
        this->bidTime.pop_back();
        this->isWinningBid = false;
    }
    int assignBidID(){
        std::fstream bidsFile;
        bidsFile.open(bidsDataFile, std::ios::in);
        std::string line, lastline;
        while(getline(bidsFile, line)){
            if(!line.empty()){
                lastline = line;
            }
        }
        bidsFile.close();
        if(lastline.empty()) { return 400; }
        std::stringstream ss(lastline);
        std::string fileBidID;
        getline(ss, fileBidID, '\x1F');
        return (std::stoi(fileBidID) + 1);
    }
    double getHigestBid(){
        std::fstream bidsFile;
        bidsFile.open(bidsDataFile, std::ios::in);
        std::string line;
        double highestBid = 0;
        while(getline(bidsFile, line)){
            if(!line.empty()){
                std::stringstream ss(line);
                std::string fileBidID, fileAuctionID, fileBidderID, fileBidAmount;
                getline(ss, fileBidID, '\x1F');
                getline(ss, fileAuctionID, '\x1F');
                getline(ss, fileBidderID, '\x1F');
                getline(ss, fileBidAmount, '\x1F');
                if(auctionID == (std::stoi(fileAuctionID))){
                    if(highestBid <= stod(fileBidAmount)){
                        highestBid = stod(fileBidAmount);
                    }
                }
            }
        }
        bidsFile.close();
        std::string border(100, '=');
        std::cout << border << std::endl;
        std::cout << std::setw((int)(border.length() / 2) + 6) << std::right << "\033[1;36mCurrent Highest Bid\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::cout << std::left << std::setw(20) << "Auction ID:" << auctionID << std::endl;
        std::cout << std::setw(20) << "Highest Bid:" << highestBid << std::endl;
        std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
        return highestBid;
    }
    bool placeBid(){
        std::fstream bidsFile;
        bidsFile.open(bidsDataFile, std::ios::app);
        if(!bidsFile.is_open()) return false;
        bidsFile << bidID << '\x1F' << auctionID << '\x1F' << bidderID << '\x1F' << bidAmount << '\x1F' << bidTime << '\n';
        bidsFile.close();
        std::string border(100, '=');
        std::cout << border << std::endl;
        std::cout << std::setw((int)(border.length() / 2) + 6) << std::right << "\033[1;32mBid Placement\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::cout << std::left << std::setw(20) << "Bid ID:" << bidID << std::endl;
        std::cout << std::setw(20) << "Auction ID:" << auctionID << std::endl;
        std::cout << std::setw(20) << "Bidder ID:" << bidderID << std::endl;
        std::cout << std::setw(20) << "Bid Amount:" << bidAmount << std::endl;
        std::cout << std::setw(20) << "Bid Time:" << bidTime << std::endl;
        std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
        return true;
    }
    Bid getWinnigBid(int auctionID){
        std::fstream bidsFile;
        bidsFile.open(bidsDataFile, std::ios::in);
        std::string line;
        double highestBid = 0;
        Bid winningBid;
        while(getline(bidsFile, line)){
            if(!line.empty()){
                std::stringstream ss(line);
                std::string fileBidID, fileAuctionID, fileBidderID, fileBidAmount, fileBidTime;
                getline(ss, fileBidID, '\x1F');
                getline(ss, fileAuctionID, '\x1F');
                getline(ss, fileBidderID, '\x1F');
                getline(ss, fileBidAmount, '\x1F');
                getline(ss, fileBidTime, '\x1F');
                if(std::stoi(fileAuctionID) == auctionID){
                    if(highestBid <= std::stod(fileBidAmount)){
                        highestBid = std::stod(fileBidAmount);
                        winningBid.bidID = std::stoi(fileBidID);
                        winningBid.auctionID = auctionID;
                        winningBid.bidderID = std::stoi(fileBidderID);
                        winningBid.bidAmount = std::stod(fileBidAmount);
                        winningBid.bidTime = fileBidTime;
                        winningBid.isWinningBid = true;
                    }
                }

            }
        }
        bidsFile.close();
        return winningBid;
    }
};