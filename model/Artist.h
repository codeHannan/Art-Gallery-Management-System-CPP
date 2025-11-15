#pragma once
#include "User.h"
#include "Gallery.h"
#include "Artwork.h"
#include "AuctionApplicationRequest.h"
#include "AuctionSystem.h"
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "utils.h"

extern const std::string auctionDataFile;
extern const std::string auctionApplicationFile;

class Artist : public User {
    private:
        std::vector<Artwork> Artworks;
    public:
        Artist(int userID,std::string fullName, std::string username,std::string password,std::string email,std::string role, std::string createdAt, std::string modifiedAt) : User(userID, fullName, username, password, email, role, createdAt, modifiedAt){}
        Gallery galleryData;
        void showMenu(){
            int choice;
            do{
                clearScreen();
                std::string border(100, '=');
                std::cout << '\n' << border << std::endl;
                int headingLen = 16;
                int pad = (int)((border.length() - headingLen) / 2);
                std::cout << std::string(pad, ' ') << "\033[1;35mArtist Dashboard\033[0m" << std::endl;
                std::cout << border << std::endl;
                std::cout << "[1] View My Artworks" << std::endl;
                std::cout << "[2] Browse Artworks" << std::endl;
                std::cout << "[3] Upload New Artwork" << std::endl;
                std::cout << "[4] Request Auction" << std::endl;
                std::cout << "[5] View Auction Status" << std::endl;
                std::cout << "[6] Retrieve Account Info" << std::endl;
                std::cout << "[7] Display Gallery Info" << std::endl;
                std::cout << "[8] Exit" << std::endl;
                std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
                std::cout << std::setfill(' ');
                std::cout << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                switch(choice){
                    case 1: viewMyArtworks(); break;
                    case 2: browseArtworks(); break;
                    case 3: uploadArtwork(); break;
                    case 4: requestAuction(); break;
                    case 5: auctionStatus(); break;
                    case 6: displayUserInfo(); break;
                    case 7: galleryData.displayGalleryInfo(); break;
                    case 8:
                        std::cout << "\033[1mLogging Out!\033[0m" << std::endl;
                        break;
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
        bool viewMyArtworks(){
            clearScreen();
            int choice;
            Artwork newArtwork;
            Artworks = newArtwork.viewArtworks(userID);
            if(Artworks.empty()) {
                std::string border(100, '=');
                int msgLen = 17;
                int pad = (int)((border.length() - msgLen) / 2);
                std::cout << border << std::endl;
                std::cout << std::string(pad, ' ') << "\033[1;35mNo Artworks Found\033[0m" << std::endl;
                std::cout << border << std::endl;
                std::cout << "Press Enter to continue...";
                std::cin.get();
                return 0;
            }
            std::string border(100, '=');
            int headingLen = 12;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;36mMy Artworks\033[0m" << std::endl;
            std::cout << border << std::endl;
            for (size_t i = 0; i < Artworks.size(); i++) {
                std::cout << std::setfill(' ') << std::setw(4) << "[" << std::setw(2) << i + 1 << "] ";
                std::string title = Artworks[i].getTitle();
                if (!title.empty() && title != " ") {
                    std::cout << std::setw(20) << std::left << title;
                } else {
                    std::cout << std::setw(20) << std::left << "(Untitled)";
                }
                if((i + 1)%2 == 0){
                    std::cout << std::endl;
                }
            }
            if (Artworks.size() % 2 != 0) std::cout << std::endl;
            std::cout << std::endl << std::setfill('-') << std::setw(100) << "" << std::endl;
            do{
                std::cout << "\033[1;36m[*] Selection (0 to Exit): \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                if (choice > 0 && static_cast<size_t>(choice) <= Artworks.size()) {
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
            return 1;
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
            Artworks = newArtwork.viewArtworks();
            if(Artworks.empty()) {
                int msgLen = 17; 
                int pad = (int)((border.length() - msgLen) / 2);
                std::cout << border << std::endl;
                std::cout << std::string(pad, ' ') << "\033[1;35mNo Artworks Found\033[0m" << std::endl;
                std::cout << border << std::endl;
                std::cout << "Press Enter to continue...";
                std::cin.get();
                return;
            }
            for (size_t i = 0; i < Artworks.size(); i++) {
                std::cout << std::setfill(' ') << std::setw(4) << "[" << std::setw(2) << i + 1 << "] ";
                std::string title = Artworks[i].getTitle();
                if (!title.empty() && title != " ") {
                    std::cout << std::setw(20) << std::left << title;
                } else {
                    std::cout << std::setw(20) << std::left << "(Untitled)";
                }
                if((i + 1)%2 == 0){
                    std::cout << std::endl;
                }
            }
            if (Artworks.size() % 2 != 0) std::cout << std::endl;
            std::cout << std::endl << std::setfill('-') << std::setw(100) << "" << std::endl;
            int choice = 0;
            do{
                std::cout << "\033[1;36m[*] Selection (0 to Exit): \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                if (choice > 0 && static_cast<size_t>(choice) <= Artworks.size()) {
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
        bool uploadArtwork(){
                Artwork newArtwork;
                if(newArtwork.uploadArtwork(userID)){
                        return true;
                }
                else return false;
        }
        void requestAuction(){
            clearScreen();
            std::string border(100, '=');
            int headingLen = 15;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;33mRequest Auction\033[0m" << std::endl;
            std::cout << border << std::endl;
            int selectedArtwork;
            char valid;
            std::string auctionDescription;
            Artwork newArtwork;
            Artworks = newArtwork.viewArtworks(userID);
            std::vector<Artwork> availableArtworks;
            std::fstream applicationFile;
            applicationFile.open(auctionApplicationFile, std::ios::in);
            std::vector<int> requestedArtworkIDs;
            std::string line, fileRequestID, fileArtworkID, fileArtistID, fileStatus;
            while (getline(applicationFile, line)) {
                if(line.empty()) continue;
                std::stringstream ss(line);
                getline(ss, fileRequestID, '\x1F');
                getline(ss, fileArtworkID, '\x1F');
                getline(ss, fileArtistID, '\x1F');
                getline(ss, fileStatus, '\x1F');
                if(fileArtistID.empty() || fileArtworkID.empty()) continue;
                int parsedArtistID = 0, parsedArtworkID = 0;
                try { parsedArtistID = std::stoi(fileArtistID); parsedArtworkID = std::stoi(fileArtworkID); } catch(...) { continue; }
                if(parsedArtistID == userID && (fileStatus == "Approved" || fileStatus == "Live")) {
                    requestedArtworkIDs.push_back(parsedArtworkID);
                }
            }
            applicationFile.close();
            for(const auto& art : Artworks) {
                if(std::find(requestedArtworkIDs.begin(), requestedArtworkIDs.end(), art.getArtworkID()) == requestedArtworkIDs.end()) {
                    availableArtworks.push_back(art);
                }
            }
            if(availableArtworks.empty()) {
                std::string msg = "No eligible artworks for auction request.";
                int msgLen = (int)msg.length();
                int pad = (int)((border.length() - msgLen) / 2);
                std::cout << border << std::endl;
                std::cout << std::string(pad, ' ') << "\033[1;31m" << msg << "\033[0m" << std::endl;
                std::cout << border << std::endl;
                std::cout << "Press Enter to continue...";
                std::cin.get();
                return;
            }
            std::cout << "\033[1mListing Artworks...\033[0m" << std::endl;
            for (size_t i = 0; i < availableArtworks.size(); i++) {
                std::cout << std::setfill(' ') << std::setw(4) << "[" << i + 1 << "] " << std::setw(20) << std::left << availableArtworks[i].getTitle();
                if((i + 1)%2 == 0){
                    std::cout << std::endl;
                }
            }
            if (availableArtworks.size() % 2 != 0) std::cout << std::endl;
            std::cout << std::endl << std::setfill('-') << std::setw(100) << "" << std::endl;
            do{
                std::cout << "\033[1;36m[*] Selection (Artwork Number): \033[0m";
                std::cin >> selectedArtwork;
                std::cin.ignore();
            } while (selectedArtwork <= 0 || static_cast<size_t>(selectedArtwork) > availableArtworks.size());
            selectedArtwork = selectedArtwork - 1;
            std::cout << "Add Auction Description (Optional But Recommended): ";
            getline(std::cin, auctionDescription);
            std::cout << "Are you sure you want to submit auction request [y/n]: ";
            std::cin >> valid;
            std::cin.ignore();
            if(valid == 'y' || valid == 'Y'){
                AuctionApplicationRequest auctionRequest(auctionDescription, availableArtworks[selectedArtwork].getArtworkID(), availableArtworks[selectedArtwork].getArtistUserID());
                auctionRequest.process();
                std::cout << "\033[1;32mRequest Generated Successfully!\033[0m" << std::endl; 
            }
            else{
                std::cout << "Returning..." << std::endl;
            }
            std::cout << "Press Enter to continue...";
            std::cin.get();
            return;
        }
        void auctionStatus(){
            clearScreen();
            std::fstream applicationFile;
            applicationFile.open(auctionApplicationFile, std::ios::in);
            int selectedRequest;
            std::string line, fileRequestID, fileArtworkID, fileArtistID, fileApplicationDate, fileStatus, fileDescription;
            std::vector<AuctionApplicationRequest> requests;
            std::vector<std::string> statuses;
            while (getline(applicationFile, line))
            {
                if(line.empty()) continue;
                std::stringstream ss(line);
                getline(ss, fileRequestID, '\x1F');
                getline(ss, fileArtworkID, '\x1F');
                getline(ss, fileArtistID, '\x1F');
                getline(ss, fileApplicationDate, '\x1F');
                getline(ss, fileStatus, '\x1F');
                getline(ss, fileDescription, '\x1F');
                if(fileArtistID.empty() || fileArtworkID.empty()) continue;
                int parsedArtistID = 0;
                try { parsedArtistID = std::stoi(fileArtistID); } catch(...) { continue; }
                if(parsedArtistID == userID){
                    AuctionApplicationRequest reqObj;
                    AuctionApplicationRequest myReq = reqObj.retrieveData(line);
                    if(myReq.getRequestID() != 0 && myReq.getArtworkID() != 0 && myReq.getRequestUserID() != 0){
                        requests.push_back(myReq);
                        statuses.push_back(fileStatus);
                    }
                }
            }
            applicationFile.close();
            std::string border(100, '=');
            if(requests.empty()) {
                std::cout << border << std::endl;
                int msgLen = 21;
                int pad = (int)((border.length() - msgLen) / 2);
                std::cout << std::string(pad, ' ') << "\033[1;35mNo Applications Found\033[0m" << std::endl;
                std::cout << border << std::endl;
                std::cout << "Press Enter to continue...";
                std::cin.get();
                return;
            }
            std::cout << border << std::endl;
            int headingLen = 20;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << std::string(pad, ' ') << "\033[1;36mAuction Applications\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::left << std::setw(6) << "[No]" << std::setw(10) << "ReqID" << std::setw(10) << "ArtID" << std::setw(12) << "Status" << std::setw(20) << "Date" << std::setw(40) << "Description" << std::endl;
            std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
            std::cout << std::setfill(' ');
            for (size_t i = 0; i < requests.size(); i++) {
                std::string statusStr;
                if (statuses[i] == "Approved") statusStr = "Approved";
                else if (statuses[i] == "Live") statusStr = "Live";
                else if (statuses[i] == "Disapproved" || statuses[i] == "Not Approved") statusStr = "Disapproved";
                else statusStr = "Pending";
                std::cout << std::setfill(' ') << std::left
                    << std::setw(6) << (i+1)
                    << std::setw(10) << requests[i].getRequestID()
                    << std::setw(10) << requests[i].getArtworkID()
                    << std::setw(12) << statusStr
                    << std::setw(20) << (requests[i].getApplicationDate().empty() ? "-" : requests[i].getApplicationDate().substr(0,19))
                    << std::setw(40) << (requests[i].getAuctionDescription().empty() ? "-" : (requests[i].getAuctionDescription().length()>38?requests[i].getAuctionDescription().substr(0,37)+"...":requests[i].getAuctionDescription()))
                    << std::endl;
            }
            std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
            std::cout << std::setfill(' ');
            std::string instruction = "Select an approved application to start an auction.";
            int instPad = (int)((border.length() - instruction.length()) / 2);
            std::cout << std::string(instPad, ' ') << "\033[1;33m" << instruction << "\033[0m" << std::endl;
            std::cout << border << std::endl;
            do{
                std::cout << "\033[1;36m[*] Selection (0 to Exit): \033[0m";
                std::cin >> selectedRequest;
                std::cin.ignore();
                if(selectedRequest == 0) break;
                if (selectedRequest > 0 && static_cast<size_t>(selectedRequest) <= requests.size()) {
                    std::string fileStatus = statuses[selectedRequest-1];
                    if(fileStatus == "Approved"){
                        AuctionApplicationRequest& app = requests[selectedRequest-1];
                        AuctionSystem auctionSys;
                        double startBid = 0;
                        std::cout << "Enter Starting Bid Amount: ";
                        std::cin >> startBid;
                        std::cin.ignore();
                        bool started = auctionSys.createAuction(app.getArtworkID(), app.getRequestUserID(), startBid);
                        std::vector<std::string> lines;
                        std::ifstream inFile(auctionApplicationFile);
                        std::string l;
                        while (getline(inFile, l)) {
                            if (!l.empty()) {
                                std::stringstream ss(l);
                                std::string rid;
                                getline(ss, rid, '\x1F');
                                if (std::stoi(rid) != app.getRequestID()) {
                                    lines.push_back(l);
                                }
                            }
                        }
                        inFile.close();
                        std::ofstream outFile(auctionApplicationFile, std::ios::trunc);
                        for (const auto& ln : lines) outFile << ln << std::endl;
                        outFile.close();
                        std::string border(100, '=');
                        std::string msg = started ? "Auction Started Successfully!" : "Failed to Start Auction!";
                        int msgPad = (int)((border.length() - msg.length()) / 2);
                        std::cout << border << std::endl;
                        std::cout << std::string(msgPad, ' ') << (started ? "\033[1;32m" : "\033[1;31m") << msg << "\033[0m" << std::endl;
                        std::cout << border << std::endl;
                    } else if(fileStatus == "Live"){
                        std::string liveMsg = "Auction already live for this application!";
                        int livePad = (int)((border.length() - liveMsg.length()) / 2);
                        std::cout << border << std::endl;
                        std::cout << std::string(livePad, ' ') << "\033[1;32m" << liveMsg << "\033[0m" << std::endl;
                        std::cout << border << std::endl;
                    } else if(fileStatus == "Disapproved" || fileStatus == "Not Approved"){
                        std::string rejMsg = "This application has been rejected!";
                        int rejPad = (int)((border.length() - rejMsg.length()) / 2);
                        std::cout << border << std::endl;
                        std::cout << std::string(rejPad, ' ') << "\033[1;31m" << rejMsg << "\033[0m" << std::endl;
                        std::cout << border << std::endl;
                    } else {
                        std::string pendMsg = "This application is not approved yet.";
                        int pendPad = (int)((border.length() - pendMsg.length()) / 2);
                        std::cout << border << std::endl;
                        std::cout << std::string(pendPad, ' ') << pendMsg << std::endl;
                        std::cout << border << std::endl;
                    }
                } else {
                    std::string invMsg = "Invalid selection!";
                    int invPad = (int)((border.length() - invMsg.length()) / 2);
                    std::cout << std::string(invPad, ' ') << invMsg << std::endl;
                }
                std::cout << "Press Enter to continue...";
                std::cin.get();
            }while(selectedRequest != 0);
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