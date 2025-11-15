#pragma once
#include "User.h"
#include "Gallery.h"
#include "Artwork.h"
#include "ArtistApplicationRequest.h"
#include "BookingSystem.h"
#include "AuctionSystem.h"
#include "Bid.h"
#include <fstream>
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "utils.h"

extern const std::string artistApplicationsFile;
extern const std::string auctionWinners;

class Visitor : public User {
    private:
        
    public:
        Visitor(int userID,std::string fullName, std::string username,std::string password,std::string email,std::string role, std::string createdAt, std::string modifiedAt) : User(userID, fullName, username, password, email, role, createdAt, modifiedAt){}
        Gallery galleryData;
        void showMenu(){
            int choice;
            do{
                clearScreen();
                std::string border(100, '=');
                std::cout << '\n' << border << std::endl;
                int headingLen = 17;
                int pad = (int)((border.length() - headingLen) / 2);
                std::cout << std::string(pad, ' ') << "\033[1;36mVisitor Dashboard\033[0m" << std::endl;
                std::cout << border << std::endl;
                std::cout << "[1] Browse Artworks" << std::endl;
                std::cout << "[2] Book Gallery Visit" << std::endl;
                std::cout << "[3] Join Auctions / Place Bids" << std::endl;
                std::cout << "[4] View Won Auctions" << std::endl;
                std::cout << "[5] Apply to Become an Artist" << std::endl;
                std::cout << "[6] Retrieve Account Info" << std::endl;
                std::cout << "[7] Display Gallery Info" << std::endl;
                std::cout << "[8] Exit" << std::endl;
                std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
                std::cout << std::setfill(' ');
                std::cout << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                switch(choice){
                    case 1: browseArtworks(); break;
                    case 2: visitGallery(); break;
                    case 3: browseAuctions(); break;
                    case 4: viewWonAuction(); break;
                    case 5: artistApplication(); break;
                    case 6: displayUserInfo(); break;
                    case 7: galleryData.displayGalleryInfo(); break;
                    case 8: std::cout << "\033[1mLogging Out!\033[0m" << std::endl; break;
                    default:
                        std::cout << "\033[1;31mInvalid selection. Press Enter to continue...\033[0m";
                        std::cin.get();
                }
                if(choice != 8) {
                    std::cout << "\nPress Enter to return to dashboard...";
                    std::cin.get();
                }
            }while(choice != 8);
        }
        void browseArtworks() {
            clearScreen();
            std::string border(100, '=');
            int headingLen = 16;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;35mArtworks Listing\033[0m" << std::endl;
            std::cout << border << std::endl;
            Artwork newArtwork;
            std::vector<Artwork> Artworks;
            Artworks = newArtwork.viewArtworks();
            if(Artworks.empty()) {
                std::cout << std::setfill('=') << std::setw(60) << "" << std::endl;
                std::cout << std::setfill(' ') << std::setw(38) << "No Artworks Found" << std::endl;
                std::cout << std::setfill('=') << std::setw(60) << "" << std::endl;
                std::cout << "Press Enter to continue...";
                std::cin.get();
                return;
            }
            for (size_t i = 0; i < Artworks.size(); i++){
                std::cout << std::setfill(' ') << std::setw(4) << "[" << (i + 1) << "] " << std::setw(20) << std::left << Artworks[i].getTitle();
                if((i + 1)%2 == 0){
                    std::cout << std::endl;
                }
            }
            std::cout << std::endl << std::setfill('-') << std::setw(100) << "" << std::endl;
            int choice;
            do{
                std::cout << "\033[1;36m[*] Selection (0 to Exit): \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                if (choice > 0 && static_cast<size_t>(choice) <= Artworks.size()){
                    Artworks[choice - 1].displayArtworkInfo();
                    std::cout << "Press Enter to continue...";
                    std::cin.get();
                }
                else if(choice != 0){
                    std::cout << "Invalid Input! Press Enter to continue...";
                    std::cin.get();
                }
            }while(choice != 0);
            Artworks.clear();
            return;
        }
        void visitGallery(){
            clearScreen();
            int choice = 0;
            BookingSystem Booking;
            std::string border(100, '=');
            int headingLen = 14;
            int pad = (int)((border.length() - headingLen) / 2);
            do{
                std::cout << '\n' << border << std::endl;
                std::cout << std::string(pad, ' ') << "\033[1;36mBooking System\033[0m" << std::endl;
                std::cout << border << std::endl;
                std::cout << std::setfill(' ') << std::setw(30) << "[1] List Previous Booking / View Status" << std::endl;
                std::cout << std::setw(30) << "[2] Create a Booking" << std::endl;
                std::cout << std::setw(30) << "[0] Back" << std::endl;
                std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
                std::cout << std::setfill(' ') << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                switch(choice){
                    case 0: std::cout << "Returning..." << std::endl; break;
                    case 1: Booking.bookinglistMenu(userID); break;
                    case 2: Booking.createBooking(userID); break;
                    default:
                        std::cout << "Enter a Valid Input. Press Enter to continue...";
                        std::cin.get();
                }
            }while(choice != 0);
            std::cout << "Press Enter to continue...";
            std::cin.get();
            return;
        }
        void browseAuctions(){
            clearScreen();
            std::fstream auctionFile;
            auctionFile.open(auctionDataFile, std::ios::in);
            std::string line;
            std::vector<std::string> auctions;
            std::string fileAuctionID, fileArtworkID, fileArtistID, fileStartTime, fileEndTime, fileStatus, fileStartingBid;
            std::vector<AuctionSystem> activeAuctions;
            while(getline(auctionFile, line)){
                if(!line.empty()){
                    std::stringstream ss(line);
                    std::string fileAuctionID, fileArtworkID, fileArtistID, fileStartTime, fileEndTime, fileStartingBid, fileStatus;
                    getline(ss, fileAuctionID, '\x1F');
                    getline(ss, fileArtworkID, '\x1F');
                    getline(ss, fileArtistID, '\x1F');
                    getline(ss, fileStartTime, '\x1F');
                    getline(ss, fileEndTime, '\x1F');
                    getline(ss, fileStartingBid, '\x1F');
                    getline(ss, fileStatus, '\x1F');
                    if(fileStatus == "Open" || fileStatus == "Live"){
                        AuctionSystem auctionObj;
                        auctionObj.setAuctionID(std::stoi(fileAuctionID));
                        auctionObj.setArtworkID(std::stoi(fileArtworkID));
                        auctionObj.setArtistID(std::stoi(fileArtistID));
                        auctionObj.setStartTime(fileStartTime);
                        auctionObj.setEndTime(fileEndTime);
                        auctionObj.setStartingBid(std::stod(fileStartingBid));
                        auctionObj.setStatus(fileStatus);
                        activeAuctions.push_back(auctionObj);
                    }
                }
            }
            std::string border(100, '=');
            int headingLen = 15;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;34mActive Auctions\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::left << std::setw(6) << "[No]" << std::setw(10) << "AucID" << std::setw(10) << "ArtID" << std::setw(10) << "ArtistID" << std::setw(18) << "StartTime" << std::setw(18) << "EndTime" << std::setw(8) << "Status" << std::setw(10) << "StartBid" << std::endl;
            std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
            std::cout << std::setfill(' ');
            for (size_t i = 0; i < activeAuctions.size(); i++){
                std::cout << std::setfill(' ') << std::left << std::setw(6) << (i+1)
                    << std::setw(10) << activeAuctions[i].getAuctionID()
                    << std::setw(10) << activeAuctions[i].getArtworkID()
                    << std::setw(10) << activeAuctions[i].getArtistID()
                    << std::setw(18) << activeAuctions[i].getStartTime().substr(0,17)
                    << std::setw(18) << activeAuctions[i].getEndTime().substr(0,17)
                    << std::setw(8) << activeAuctions[i].getStatus()
                    << std::setw(10) << activeAuctions[i].getStartingBid()
                    << std::endl;
            }
            std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
            int choice;
            do{
                std::cout << "\033[1;36m[*] Enter Auction Number to Place A Bid\033[0m" << std::endl;
                std::cout << "[0] Back" << std::endl;
                std::cout << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                if (choice > 0 && static_cast<size_t>(choice) <= activeAuctions.size()) {
                    double userBid;
                    AuctionSystem& selectedAuction = activeAuctions[choice-1];
                    std::tm end_tm = {};
                    std::istringstream ss(selectedAuction.getEndTime());
                    ss >> std::get_time(&end_tm, "%a %b %d %H:%M:%S %Y");
                    time_t end_time = mktime(&end_tm);
                    time_t now = time(0);
                    if (difftime(now, end_time) > 0) {
                        std::cout << "\033[1;31mThis auction has ended. You cannot place a bid.\033[0m" << std::endl;
                        std::fstream winnerFile(auctionWinners, std::ios::in);
                        std::string winnerLine;
                        bool winnerExists = false;
                        while(getline(winnerFile, winnerLine)) {
                            if (!winnerLine.empty()) {
                                std::stringstream wss(winnerLine);
                                std::string winAuctionID;
                                getline(wss, winAuctionID, '\x1F');
                                if (std::stoi(winAuctionID) == selectedAuction.getAuctionID()) {
                                    winnerExists = true;
                                    break;
                                }
                            }
                        }
                        winnerFile.close();
                        if (!winnerExists) {
                            std::fstream bidFile("data/bidsData.txt", std::ios::in);
                            std::string bidLine;
                            double highestBid = 0;
                            std::string winnerBidderID, winnerBidTime;
                            while(getline(bidFile, bidLine)) {
                                if (!bidLine.empty()) {
                                    std::stringstream bss(bidLine);
                                    std::string bidID, auctionID, bidderID, bidAmount, bidTime;
                                    getline(bss, bidID, '\x1F');
                                    getline(bss, auctionID, '\x1F');
                                    getline(bss, bidderID, '\x1F');
                                    getline(bss, bidAmount, '\x1F');
                                    getline(bss, bidTime, '\x1F');
                                    if (std::stoi(auctionID) == selectedAuction.getAuctionID()) {
                                        double amt = std::stod(bidAmount);
                                        if (amt > highestBid) {
                                            highestBid = amt;
                                            winnerBidderID = bidderID;
                                            winnerBidTime = bidTime;
                                        }
                                    }
                                }
                            }
                            bidFile.close();
                            if (!winnerBidderID.empty()) {
                                std::fstream winnerFileOut(auctionWinners, std::ios::app);
                                winnerFileOut << selectedAuction.getAuctionID() << '\x1F' << winnerBidderID << '\x1F' << highestBid << '\x1F' << winnerBidTime << '\n';
                                winnerFileOut.close();
                                std::cout << "\033[1;32mWinner has been recorded for this auction.\033[0m" << std::endl;
                            } else {
                                std::cout << "\033[1;33mNo bids were placed on this auction. No winner.\033[0m" << std::endl;
                            }
                        }
                        std::cout << "Press Enter to continue...";
                        std::cin.get();
                        continue;
                    }
                    double minBid;
                    double currentBid = selectedAuction.getStartingBid();
                    std::fstream bidFile("data/bidsData.txt", std::ios::in);
                    std::string bidLine;
                    while(getline(bidFile, bidLine)){
                        if(!bidLine.empty()){
                            std::stringstream bss(bidLine);
                            std::string bidID, auctionID, bidderID, bidAmount, bidTime;
                            getline(bss, bidID, '\x1F');
                            getline(bss, auctionID, '\x1F');
                            getline(bss, bidderID, '\x1F');
                            getline(bss, bidAmount, '\x1F');
                            getline(bss, bidTime, '\x1F');
                            if(std::stoi(auctionID) == selectedAuction.getAuctionID()){
                                double amt = std::stod(bidAmount);
                                if(amt > currentBid) currentBid = amt;
                            }
                        }
                    }
                    bidFile.close();
                    minBid = currentBid + 10;
                    std::string border(100, '=');
                    int headingLen = 19;
                    int pad = (int)((border.length() - headingLen) / 2);
                    std::cout << '\n' << border << std::endl;
                    std::cout << std::string(pad, ' ') << "\033[1;36mCurrent Highest Bid\033[0m" << std::endl;
                    std::cout << border << std::endl;
                    std::cout << std::setfill(' ');
                    std::cout << std::left << std::setw(24) << "Auction ID:" << std::right << selectedAuction.getAuctionID() << std::endl;
                    std::cout << std::left << std::setw(24) << "Highest Bid:" << std::right << currentBid << std::endl;
                    std::cout << std::left << std::setw(24) << "Minimum Next Bid:" << std::right << minBid << std::endl;
                    std::cout << border << std::endl;
                    std::cout << std::endl;
                    std::cout << "[0] To Exit" << std::endl;
                    do{
                        std::cout << "Enter Bid Amount: ";
                        std::cin >> userBid;
                        std::cin.ignore();
                        if(userBid == 0){
                            break;
                        }
                        if(userBid <= minBid){
                            std::cout << "\033[1;31mBid must be greater than minimum bid amount!\033[0m" << std::endl;
                        }
                    }while(userBid != 0 && userBid <= minBid);
                    if(userBid == 0) continue;
                    char validation;
                    std::cout << "Are you sure to place this bid?[y/n]: ";
                    std::cin >> validation;
                    std::cin.ignore();
                    if(validation == 'Y' || validation == 'y'){
                        Bid newBid(selectedAuction.getAuctionID(), userID, userBid);
                        if(newBid.placeBid()){
                            std::string border2(100, '=');
                            int headingLen2 = 13;
                            int pad2 = (int)((border2.length() - headingLen2) / 2);
                            std::cout << '\n' << border2 << std::endl;
                            std::cout << std::string(pad2, ' ') << "\033[1;32mBid Placement\033[0m" << std::endl;
                            std::cout << border2 << std::endl;
                            std::cout << std::setfill(' ');
                            std::cout << std::left << std::setw(24) << "Bid ID:" << std::right << newBid.getBidID() << std::endl;
                            std::cout << std::left << std::setw(24) << "Auction ID:" << std::right << newBid.getAuctionID() << std::endl;
                            std::cout << std::left << std::setw(24) << "Bidder ID:" << std::right << newBid.getBidderID() << std::endl;
                            std::cout << std::left << std::setw(24) << "Bid Amount:" << std::right << newBid.getBidAmount() << std::endl;
                            std::cout << std::left << std::setw(24) << "Bid Time:" << std::right << newBid.getBidTime() << std::endl;
                            std::cout << border2 << std::endl;
                            std::cout << "\033[1;32mBid Placed Successfully\033[0m" << std::endl;
                        }
                        else {
                            std::cout << "\033[1;31mFailed to Place Bid\033[0m" << std::endl;
                        }
                    }
                    else if(validation == 'N' || validation == 'n'){
                        std::cout << "Bid Cancelled!" << std::endl;
                    }
                    else{
                        std::cout << "Invalid Input! bid Cancelled" << std::endl;
                    }
                } else if(choice != 0) {
                    std::cout << "\033[1;31mEnter a valid Auction Number\033[0m" << std::endl;
                }
            }while(choice != 0);
            std::cout << "Press Enter to continue...";
            std::cin.get();
            return;
        }
        bool artistApplication(){
            std::string reason;
            ArtistApplicationRequest application(reason);
            if(application.artistApplicationVerify(artistApplicationsFile, userID)){
                std::string border(100, '=');
                std::string msg = "Application Already Submitted! Once Approved We'll Update Your Dashboard. Thank you for your patience.";
                int pad = (int)((border.length() - msg.length()) / 2);
                std::cout << '\n' << border << std::endl;
                std::cout << std::string(pad, ' ') << msg << std::endl;
                std::cout << border << std::endl;
                return 0;
            }
            std::cout << "Reason: ";
            getline(std::cin, reason);
            application.setReason(reason);
            application.process(userID, artistApplicationsFile);
            return 1;
        }
        void viewWonAuction(){
            std::fstream auctionFile(auctionDataFile, std::ios::in);
            std::string auctionLine;
            time_t now = time(0);
            while(getline(auctionFile, auctionLine)){
                if(!auctionLine.empty()){
                    std::stringstream ss(auctionLine);
                    std::string auctionID, artworkID, artistID, startTime, endTime, startingBid, status;
                    getline(ss, auctionID, '\x1F');
                    getline(ss, artworkID, '\x1F');
                    getline(ss, artistID, '\x1F');
                    getline(ss, startTime, '\x1F');
                    getline(ss, endTime, '\x1F');
                    getline(ss, startingBid, '\x1F');
                    getline(ss, status, '\x1F');
                    std::tm end_tm = {};
                    std::istringstream ess(endTime);
                    ess >> std::get_time(&end_tm, "%a %b %d %H:%M:%S %Y");
                    time_t end_time = mktime(&end_tm);
                    if (difftime(now, end_time) > 0) {
                        std::fstream winnerFile(auctionWinners, std::ios::in);
                        std::string winnerLine;
                        bool winnerExists = false;
                        while(getline(winnerFile, winnerLine)) {
                            if (!winnerLine.empty()) {
                                std::stringstream wss(winnerLine);
                                std::string winAuctionID;
                                getline(wss, winAuctionID, '\x1F');
                                if (winAuctionID == auctionID) {
                                    winnerExists = true;
                                    break;
                                }
                            }
                        }
                        winnerFile.close();
                        if (!winnerExists) {
                            std::fstream bidFile("data/bidsData.txt", std::ios::in);
                            std::string bidLine;
                            double highestBid = 0;
                            std::string winnerBidderID, winnerBidTime;
                            while(getline(bidFile, bidLine)) {
                                if (!bidLine.empty()) {
                                    std::stringstream bss(bidLine);
                                    std::string bidID, bAuctionID, bidderID, bidAmount, bidTime;
                                    getline(bss, bidID, '\x1F');
                                    getline(bss, bAuctionID, '\x1F');
                                    getline(bss, bidderID, '\x1F');
                                    getline(bss, bidAmount, '\x1F');
                                    getline(bss, bidTime, '\x1F');
                                    if (bAuctionID == auctionID) {
                                        double amt = std::stod(bidAmount);
                                        if (amt > highestBid) {
                                            highestBid = amt;
                                            winnerBidderID = bidderID;
                                            winnerBidTime = bidTime;
                                        }
                                    }
                                }
                            }
                            bidFile.close();
                            if (!winnerBidderID.empty()) {
                                std::fstream winnerFileOut(auctionWinners, std::ios::app);
                                winnerFileOut << auctionID << '\x1F' << winnerBidderID << '\x1F' << highestBid << '\x1F' << winnerBidTime << '\n';
                                winnerFileOut.close();
                            }
                        }
                    }
                }
            }
            auctionFile.close();
            clearScreen();
            std::string border(100, '=');
            int headingLen = 12;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;32mWon Auctions\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::fstream winnerFile;
            winnerFile.open(auctionWinners, std::ios::in);
            std::string line;
            bool found = false;
            while(getline(winnerFile, line)){
                if(!line.empty()){
                    std::stringstream ss(line);
                    std::string auctionID, bidderID, amount, time;
                    getline(ss, auctionID, '\x1F');
                    getline(ss, bidderID, '\x1F');
                    getline(ss, amount, '\x1F');
                    getline(ss, time, '\x1F');
                    if(std::stoi(bidderID) == userID){
                        found = true;
                        std::cout << std::left << std::setw(18) << "Auction ID:" << auctionID << std::endl;
                        std::cout << std::setw(18) << "Amount:" << amount << std::endl;
                        std::cout << std::setw(18) << "Won On:" << time << std::endl;
                        std::cout << std::setfill('-') << std::setw(60) << "" << std::endl;
                    }
                }
            }
            if(!found){
                std::string border(100, '=');
                int msgLen = 23; // Length of 'No Winning Auctions Found.'
                int pad = (int)((border.length() - msgLen) / 2);
                std::cout << '\n' << border << std::endl;
                std::cout << std::string(pad, ' ') << "No Winning Auctions Found." << std::endl;
                std::cout << border << std::endl;
            } else {
                std::cout << "\033[1;36mPlease visit the gallery front desk to retrieve your won artwork.\033[0m" << std::endl;
            }
            std::cout << "Press Enter to continue...";
            std::cin.get();
        }
        void displayUserInfo() const override {
            std::string border(100, '=');
            int headingLen = 19;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;36mAccount Information\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::left << std::setw(20) << "UserID:" << userID << std::endl;
            std::cout << std::left << std::setw(20) << "Full Name:" << fullName << std::endl;
            std::cout << std::left << std::setw(20) << "Username:" << username << std::endl;
            std::cout << std::left << std::setw(20) << "Email:" << email << std::endl;
            std::cout << std::left << std::setw(20) << "Role:" << role << std::endl;
            std::cout << std::left << std::setw(20) << "Created At:" << createdAt << std::endl;
            std::cout << std::left << std::setw(20) << "Modified At:" << modifiedAt << std::endl;
            std::cout << border << std::endl;
        }      
};