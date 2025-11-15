#pragma once
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include <iomanip>
#include "utils.h"

extern const std::string auctionApplicationFile;

class Artist;

class AuctionApplicationRequest{
    private:
        int requestID;
        int artworkID;
        int requestUserID;
        std::string applicationDate;
        std::string status;
        std::string auctionDescription;
    public:
    void setRequestID(int requestID){
        this->requestID = requestID;
    }
    void setArtworkID(int artworkID){
        this->artworkID = artworkID;
    }
    void setRequestUserID(int requestUserID){
        this->requestUserID = requestUserID;
    }
    void setApplicationDate(std::string applicationDate){
        this->applicationDate = applicationDate;
    }
    void setStatus(std::string status){
        this->status = status;
    }
    void setAuctionDescription(std::string auctionDescription){
        this-> auctionDescription = auctionDescription;
    }
    int getRequestID(){
        return requestID;
    }
    int getArtworkID(){
        return artworkID;
    }
    int getRequestUserID(){
        return requestUserID;
    }
    std::string getApplicationDate(){
        return applicationDate;
    }
    std::string getStatus(){
        return status;
    }
    std::string getAuctionDescription(){
        return auctionDescription;
    }
    AuctionApplicationRequest(){

    }
    AuctionApplicationRequest(std::string auctionDescription, int artworkID, int requestUserID){
        this-> requestID = assignRequestID();
        this-> artworkID = artworkID;
        this-> requestUserID = requestUserID;
        time_t currentTime = time(0);
        this-> applicationDate = ctime(&currentTime);
        this-> applicationDate.pop_back();
        this-> status = "Not Approved";
        this-> auctionDescription = auctionDescription;
    }
    int assignRequestID(){
        std::fstream requestFile;
        requestFile.open(auctionApplicationFile, std::ios::in);
        std::string line, lastline, fileRequestID;
        while(getline(requestFile, line)){
            if(!line.empty()){
                lastline = line;
            }
        }
        if(lastline.empty()){return 400;}
        std::stringstream ss(lastline);
        getline(ss, fileRequestID, '\x1F');
        return std::stoi(fileRequestID) + 1;
    }
    void displayApplicationInfo() const {
        std::string border(100, '=');
        std::cout << border << std::endl;
        int headingLen = 19; // "Auction Application"
        int pad = (int)((border.length() - headingLen) / 2);
        std::cout << std::string(pad, ' ') << "\033[1;33mAuction Application\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::cout << std::setfill(' ');
        std::cout << std::left << std::setw(24) << "Request ID:" << std::right << requestID << std::endl;
        std::cout << std::left << std::setw(24) << "Artwork ID:" << std::right << artworkID << std::endl;
        std::cout << std::left << std::setw(24) << "User ID:" << std::right << requestUserID << std::endl;
        std::cout << std::left << std::setw(24) << "Date:" << std::right << applicationDate << std::endl;
        std::cout << std::left << std::setw(24) << "Status:" << std::right << status << std::endl;
        std::cout << std::left << std::setw(24) << "Description:" << std::right << auctionDescription << std::endl;
        std::cout << border << std::endl;
    }

    void process(){
        std::fstream applicationFile;
        applicationFile.open(auctionApplicationFile, std::ios::app);
        applicationFile << requestID << '\x1F' << artworkID << '\x1F' << requestUserID << '\x1F' << applicationDate << '\x1F' << status << '\x1F';
        if (!auctionDescription.empty())
            applicationFile << auctionDescription;
        applicationFile << '\n';
        applicationFile.close();
        std::string border(100, '=');
        std::cout << border << std::endl;
        int headingLen = 20; // "Application Submitted"
        int pad = (int)((border.length() - headingLen) / 2);
        std::cout << std::string(pad, ' ') << "\033[1;32mApplication Submitted\033[0m" << std::endl;
        std::cout << border << std::endl;
        displayApplicationInfo();
        std::cout << "\033[1;37mPress Enter to continue...\033[0m";
        std::cin.get();
    }
    AuctionApplicationRequest retrieveData(std::string line){
        AuctionApplicationRequest myReq;
        if(line.empty()){return myReq;}
        std::stringstream ss(line);
        std::string fileRequestID, fileArtworkID, fileArtistID, fileApplicationDate, fileStatus, fileDescription;
        getline(ss, fileRequestID, '\x1F');
        getline(ss, fileArtworkID, '\x1F');
        getline(ss, fileArtistID, '\x1F');
        getline(ss, fileApplicationDate, '\x1F');
        getline(ss, fileStatus, '\x1F');
        getline(ss, fileDescription, '\x1F');
        if (fileRequestID.empty() || fileArtworkID.empty() || fileArtistID.empty() || fileApplicationDate.empty() || fileStatus.empty()) {
            return myReq;
        }
        try {
            myReq.requestID = std::stoi(fileRequestID);
            myReq.artworkID = std::stoi(fileArtworkID);
            myReq.requestUserID = std::stoi(fileArtistID);
        } catch (const std::invalid_argument&) {
            return myReq;
        }
        myReq.applicationDate = fileApplicationDate;
        myReq.status = fileStatus;
        myReq.auctionDescription = fileDescription;
        return myReq;
    }
};