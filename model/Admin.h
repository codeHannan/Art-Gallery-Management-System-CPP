#pragma once
#include <fstream>
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include "utils.h"
#include "AuctionApplicationRequest.h"

extern const std::string auctionApplicationFile;
extern const std::string userDataFile;
extern const std::string artistApplicationsFile;
extern const std::string bookingsDataFile;

class Admin : public User {
    private:
    
    public:
        
        Admin(int userID,std::string fullName, std::string username,std::string password,std::string email,std::string role, std::string createdAt, std::string modifiedAt) : User(userID, fullName, username, password, email, role, createdAt, modifiedAt){}
        Gallery galleryData;
        void showMenu() {
            int choice;
            do {
                clearScreen();
                std::string border(100, '=');
                std::cout << '\n' << border << std::endl;
                int headingLen = 15;
                int pad = (int)((border.length() - headingLen) / 2);
                std::cout << std::string(pad, ' ') << "\033[1;34mAdmin Dashboard\033[0m" << std::endl;
                std::cout << border << std::endl;
                std::cout << "[1] Manage Gallery" << std::endl;
                std::cout << "[2] Manage Users" << std::endl;
                std::cout << "[3] Manage Bookings" << std::endl;
                std::cout << "[4] Manage Auctions" << std::endl;
                std::cout << "[5] View Auction Requests" << std::endl;
                std::cout << "[6] View Artist Applications" << std::endl;
                std::cout << "[7] Exit" << std::endl;
                std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
                std::cout << std::setfill(' ');
                std::cout << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                switch(choice) {
                    case 1: manageGallery(); break;
                    case 2: manageUsers(); break;
                    case 3: manageBookings(); break;
                    case 4: manageAuctions(); break;
                    case 5: viewAuctionRequests(); break;
                    case 6: viewArtistApplications(); break;
                    case 7: break;
                    default:
                        std::cout << "\033[1;31mInvalid selection. Press Enter to continue...\033[0m";
                        std::cin.get();
                }
                if(choice != 7) {
                    std::cout << "\nPress Enter to return to dashboard...";
                    std::cin.get();
                }
            } while(choice != 7);
        }
        void manageGallery() {
            clearScreen();
            std::string border(100, '=');
            int headingLen = 12;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;36mGallery Info\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::left << std::setw(24) << "GalleryID:" << std::right << galleryData.getGalleryID() << std::endl;
            std::cout << std::left << std::setw(24) << "Gallery Name:" << std::right << galleryData.getName() << std::endl;
            std::cout << std::left << std::setw(24) << "Contact Mail:" << std::right << galleryData.getContactMail() << std::endl;
            std::cout << std::left << std::setw(24) << "Location:" << std::right << galleryData.getLocation() << std::endl;
            std::cout << std::left << std::setw(24) << "Opening Hours:" << std::right << galleryData.getOpeningHours() << std::endl;
            std::cout << std::left << std::setw(24) << "Description:" << std::right << galleryData.getDescription() << std::endl;
            std::cout << border << std::endl;
            std::cout << "[1] Edit Gallery Info" << std::endl;
            std::cout << "[2] Back" << std::endl;
            std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
            std::cout << std::setfill(' ');
            int choice = 0;
            std::cout << "[*] Selection: ";
            std::cin >> choice;
            std::cin.ignore();
            if(choice == 1){
                std::fstream galleryFile;
                galleryFile.open(galleryDataFile, std::ios::in);
                std::string temp, galleryInfo, line, selectedGalleryID, selectedGalleryName, selectedGalleryContactMail, selectedGalleryLocation, selectedOpeningHours, selectedDescription;
                getline(galleryFile, line);
                std::stringstream ss(line);
                getline(ss, selectedGalleryID, '\x1F');
                getline(ss, selectedGalleryName, '\x1F');
                getline(ss, selectedGalleryContactMail, '\x1F');
                getline(ss, selectedGalleryLocation, '\x1F');
                getline(ss, selectedOpeningHours, '\x1F');
                getline(ss, selectedDescription, '\x1F');
                galleryFile.close();
                do{
                    std::string border2(100, '=');
                    int headingLen2 = 19;
                    int pad2 = (int)((border2.length() - headingLen2) / 2);
                    std::cout << '\n' << border2 << std::endl;
                    std::cout << std::string(pad2, ' ') << "\033[1;33mEdit Gallery Field\033[0m" << std::endl;
                    std::cout << border2 << std::endl;
                    std::cout << std::left << std::setw(24) << "GalleryID:" << std::right << selectedGalleryID << std::endl;
                    std::cout << std::left << std::setw(24) << "Gallery Name:" << std::right << selectedGalleryName << std::endl;
                    std::cout << std::left << std::setw(24) << "Contact Mail:" << std::right << selectedGalleryContactMail << std::endl;
                    std::cout << std::left << std::setw(24) << "Location:" << std::right << selectedGalleryLocation << std::endl;
                    std::cout << std::left << std::setw(24) << "Opening Hours:" << std::right << selectedOpeningHours << std::endl;
                    std::cout << std::left << std::setw(24) << "Description:" << std::right << selectedDescription << std::endl;
                    std::cout << border2 << std::endl;
                    std::cout << "Select Field to Edit {0 to Exit}" << std::endl;
                    std::cout << "[1] GalleryID" << std::endl;
                    std::cout << "[2] Gallery Name" << std::endl;
                    std::cout << "[3] Contact Mail" << std::endl;
                    std::cout << "[4] Gallery Location" << std::endl;
                    std::cout << "[5] Opening Hours" << std::endl;
                    std::cout << "[6] Description" << std::endl;
                    std::cout << "[0] Back" << std::endl;
                    std::cout << "\033[1;36m[*] Selection: \033[0m";
                    std::cin >> choice; 
                    std::cin.ignore();
                    if(choice == 1){
                        int value;
                        std::cout << "Current Allocated GalleryID: " << selectedGalleryID << std::endl;
                        std::cout << "New GalleryID: ";
                        std::cin >> temp;
                        std::cin.ignore();
                        try{
                            value = std::stoi(temp);
                            if(!temp.empty()){
                                selectedGalleryID = temp;
                                galleryData.setGalleryID(value);
                                temp = "";
                            }
                            }
                            catch(const std::exception&){
                                std::cout << "\033[1;31mInvalid Value!\033[0m" << std::endl;
                                temp = "";
                            }
                    }
                    else if(choice == 2){
                            std::cout << "Current Gallery Name: " << selectedGalleryName << std::endl;
                            std::cout << "New Gallery Name: ";
                            getline(std::cin, temp);
                            if(!temp.empty()){
                                    selectedGalleryName = temp;
                                    galleryData.setName(temp);
                                    temp = "";
                            }
                    }
                    else if(choice == 3){
                            std::cout << "Current Gallery Mail: " << selectedGalleryContactMail << std::endl;
                            std::cout << "New Gallery Mail: ";
                            getline(std::cin, temp);
                            if(!temp.empty()){
                                    selectedGalleryContactMail = temp;
                                    galleryData.setContactMail(temp);
                                    temp = "";
                            }
                    }
                    else if (choice == 4){
                            std::cout << "Current Gallery Location: " << selectedGalleryLocation << std::endl;
                            std::cout << "New Gallery Location: ";
                            getline(std::cin, temp);
                            if(!temp.empty()){
                                    selectedGalleryLocation = temp;
                                    galleryData.setLocation(temp);
                                    temp = "";
                            }
                    }
                    else if(choice == 5){
                            std::cout << "Current Gallery Timing: " << selectedOpeningHours << std::endl;
                            std::cout << "New Gallery Timing: ";
                            getline(std::cin, temp);
                            if(!temp.empty()){
                                    selectedOpeningHours = temp;
                                    galleryData.setOpeningHours(temp);
                                    temp = "";
                            }
                    }
                    else if(choice == 6){
                            std::cout << "Current Gallery Description: " << selectedDescription << std::endl;
                            std::cout << "New Gallery Description: ";
                            getline(std::cin, temp);
                            if(!temp.empty()){
                                    selectedDescription = temp;
                                    galleryData.setDescription(temp);
                                    temp = "";
                            }
                    }
                    else if(choice == 0) {}
                    else{
                            std::cout << "\033[1;31mInvalid Selection\033[0m" << std::endl;
                    }
                }while(choice != 0);
                galleryInfo = selectedGalleryID + '\x1F' + selectedGalleryName + '\x1F' + selectedGalleryContactMail + '\x1F' + selectedGalleryLocation + '\x1F' + selectedOpeningHours + '\x1F' + selectedDescription;
                if(galleryInfo == line){return;}
                galleryFile.open(galleryDataFile, std::ios::trunc | std::ios::out);
                galleryFile << galleryInfo;
                galleryFile.close();
            }
            std::cout << "Press Enter to continue...";
            std::cin.get();
        }
        std::vector<std::string> listUsers(){
            std::fstream userFile;
            userFile.open(userDataFile, std::ios::in);
            std::vector<std::string> userData;
            std::string line, temp_userID, temp_fullName;
            std::string border(100, '=');
            int headingLen = 9;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;35mUser List\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::left << std::setw(8) << "[No]" << std::setw(12) << "UserID" << std::setw(30) << "Full Name" << std::endl;
            std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
            std::cout << std::setfill(' ');
            int row = 0;
            while(getline(userFile, line)){
                if(line.empty()) {break;}
                userData.push_back(line);
            }
            for(size_t i = 0; i < userData.size(); i++){
                std::stringstream ss(userData[i]);
                getline(ss, temp_userID, '\x1F');
                getline(ss, temp_fullName, '\x1F');
                std::cout << std::setfill(' ') << std::left << std::setw(8) << (i+1) << std::setw(12) << temp_userID << std::setw(30) << temp_fullName << std::endl;
            }
            std::cout << border << std::endl;
            userFile.close();
            return userData;
        }
        void displayUserInfo(std::string parseFromLine){
            std::stringstream ss(parseFromLine);
            std::string temp;
            std::string border(100, '=');
            int headingLen = 9;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;35mUser Info\033[0m" << std::endl;
            std::cout << border << std::endl;
            getline(ss, temp, '\x1F'); // userID
            std::cout << std::left << std::setw(24) << "UserID:" << std::right << temp << std::endl;
            getline(ss, temp, '\x1F'); // fullName
            std::cout << std::left << std::setw(24) << "Full Name:" << std::right << temp << std::endl;
            getline(ss, temp, '\x1F'); // userName
            std::cout << std::left << std::setw(24) << "Username:" << std::right << temp << std::endl;
            getline(ss, temp, '\x1F'); // password
            std::cout << std::left << std::setw(24) << "Password:" << std::right << temp << std::endl;
            getline(ss, temp, '\x1F'); // email
            std::cout << std::left << std::setw(24) << "Email:" << std::right << temp << std::endl;
            getline(ss, temp, '\x1F'); // role
            std::cout << std::left << std::setw(24) << "Role:" << std::right << temp << std::endl;
            getline(ss, temp, '\x1F'); // createdAt
            std::cout << std::left << std::setw(24) << "CreatedAt:" << std::right << temp << std::endl;
            getline(ss, temp, '\x1F'); // modified at
            std::cout << std::left << std::setw(24) << "ModifiedAt:" << std::right << temp << std::endl;
            std::cout << border << std::endl;
        }
        void editUserData(std::vector<std::string>& usersData, int userIndex){
                int choice = 0;
                std::string temp, defaultInfo, userInfo, selectedUserID, selectedFullName, selectedUsername, selectedPassword, selectedEmail, selectedRole, selectedCreatedAt, selectedModifiedAt;
                defaultInfo = usersData[userIndex];
                std::stringstream ss(defaultInfo);
                getline(ss, selectedUserID, '\x1F');
                getline(ss, selectedFullName, '\x1F');
                getline(ss, selectedUsername, '\x1F');
                getline(ss, selectedPassword, '\x1F');
                getline(ss, selectedEmail, '\x1F');
                getline(ss, selectedRole, '\x1F');
                getline(ss, selectedCreatedAt, '\x1F');
                getline(ss, selectedModifiedAt, '\x1F');
                do{
                std::cout << "Select Field to Edit {0 to Exit}" << std::endl;
                std::cout << "---Warning: It's not recommended to change username and password without letting user know personally!---" << std::endl;
                std::cout << "[1] UserID" << std::endl;
                std::cout << "[2] Full Name" << std::endl;
                std::cout << "[3] Username" << std::endl;
                std::cout << "[4] Password" << std::endl;
                std::cout << "[5] Email" << std::endl;
                std::cout << "[6] Role" << std::endl;
                std::cout << "[0] Back" << std::endl;
                std::cout << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                if(choice == 1){
                        std::cout << "Current UserID: " << selectedUserID << std::endl;
                        std::cout << "New UserID (Only Numeric Value): ";
                        getline(std::cin, temp);
                        try{
                                if(!temp.empty()){
                                        // Only allow numeric input
                                        if (std::all_of(temp.begin(), temp.end(), ::isdigit)) {
                                            selectedUserID = temp;
                                        } else {
                                            // Warning: yellow
                                            std::cout << "\033[1;33mPlease enter a valid numeric value.\033[0m" << std::endl;
                                        }
                                        temp = "";
                                }
                        }
                        catch(const std::exception&) {
                                // Error: red
                                std::cout << "\033[1;31mInvalid input. Please enter a numeric value.\033[0m" << std::endl;
                                temp = "";
                        }
                }
                else if(choice == 2){
                        std::cout << "Current Full Name: " << selectedFullName << std::endl;
                        std::cout << "New Full Name: ";
                        getline(std::cin, temp);
                        if(!temp.empty()){
                        selectedFullName = temp;
                        temp = "";
                        }
                }
                else if(choice == 3){
                        std::cout << "Current Username: " << selectedUsername << std::endl;
                        std::cout << "New Username: ";
                        getline(std::cin, temp);
                        if(!temp.empty()){
                        selectedUsername = temp;
                        temp = "";
                        }
                }
                else if(choice == 4){
                        std::cout << "Current Password: " << selectedPassword << std::endl;
                        std::cout << "New Password: ";
                        getline(std::cin, temp);
                        if(!temp.empty()){
                        selectedPassword = temp;
                        temp = "";
                        } 
                }
                else if(choice == 5){
                        std::cout << "Current Email: " << selectedEmail << std::endl;
                        std::cout << "New Email: ";
                        getline(std::cin, temp);
                        if(!temp.empty()){
                        selectedEmail = temp;
                        temp = "";
                        }
                }
                else if(choice == 6){
                        std::cout << "Choose Role: " << std::endl;
                        std::cout << "[1] Admin" << std::endl;
                        std::cout << "[2] Artist" << std::endl;
                        std::cout << "[3] Visitor" << std::endl;
                        std::cout << "Selection: " << std::endl;
                        std::cin >> choice;
                        std::cin.ignore();
                        if(choice == 1){
                                selectedRole = "Admin";
                        }
                        else if(choice == 2){
                                selectedRole = "Artist";
                        }
                        else if(choice == 3){
                                selectedRole = "Visitor";
                        }
                        else{
                                // Error: red
                                std::cout << "\033[1;31mInvalid Option\033[0m" << std::endl;
                        }
                }
                else if(choice == 0){}
                else{
                        // Error: red
                        std::cout << "\033[1;31mInvalid Selection\033[0m" << std::endl;
                }
                }while(choice != 0);
                userInfo = selectedUserID + '\x1F' + selectedFullName + '\x1F' + selectedUsername  + '\x1F' + selectedPassword + '\x1F' + selectedEmail + '\x1F' + selectedRole + '\x1F' + selectedCreatedAt + '\x1F' + selectedModifiedAt + '\n';
                if(defaultInfo == userInfo){return;}
                time_t currentTime = time(0);
                selectedModifiedAt = ctime(&currentTime);
                selectedModifiedAt.pop_back();
                userInfo = selectedUserID + '\x1F' + selectedFullName + '\x1F' + selectedUsername  + '\x1F' + selectedPassword + '\x1F' + selectedEmail + '\x1F' + selectedRole + '\x1F' + selectedCreatedAt + '\x1F' + selectedModifiedAt + '\n';
                usersData[userIndex] = userInfo;
                std::fstream userFile;
                userFile.open(userDataFile, std::ios::trunc | std::ios::out);
                for(size_t i = 0; i < usersData.size(); i++){
                        // Ensure each user record ends with a single newline
                        std::string line = usersData[i];
                        if (!line.empty() && line.back() != '\n') line += '\n';
                        userFile << line;
                }
                // Success: green
                std::cout << "\033[1;32mData Successfully Edited\033[0m" << std::endl;
        }
        void deleteUserData(std::vector<std::string>& usersData, int userIndex){
                char choice;
                std::cout << "Are you sure to delete this user[y/n]: ";
                std::cin >> choice;
                std::cin.ignore();
                if(choice == 'y' || choice == 'Y'){
                        usersData.erase(usersData.begin() + userIndex);
                        std::fstream userFile;
                        userFile.open(userDataFile, std::ios::trunc | std::ios::out);
                        for(size_t i = 0; i < usersData.size(); i++){
                                userFile << usersData[i] << '\n';
                        }
                        // Success: green
                        std::cout << "\033[1;32mUser Successfully Deleted\033[0m" << std::endl;
                }
                else{
                        return;
                }
        }
        void manageUsers(){     // CASE 2
                int choice, selectedUser;
                std::vector<std::string> usersData;
                std::fstream userFile;
                userFile.open(userDataFile);
                std::cout << "Listing Users..." << std::endl;
                usersData = listUsers();
                std::cout << "[*] Select User" << std::endl;
                std::cout << "[0] Back" << std::endl;
                // Prompts: bold cyan
                std::cout << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                selectedUser = choice - 1;
                std::cin.ignore();
                if(choice < static_cast<int>(usersData.size()) + 1 && choice != 0 && !(choice < 0)){
                        choice = 0;
                        std::cout << "Manage User" << std::endl;
                        displayUserInfo(usersData[selectedUser]);
                        std::cout << "[1] Edit User Data" << std::endl;
                        std::cout << "[2] Delete User Permanently" << std::endl;
                        std::cout << "[3] Back" << std::endl;
                        std::cout << "[*] Selection: ";
                        std::cin >> choice;
                        std::cin.ignore();
                        switch(choice){
                                case 0: 
                                        break;
                                case 1: editUserData(usersData, selectedUser);
                                        break;
                                case 2: deleteUserData(usersData, selectedUser);
                                        break;
                                default: std::cout << "Select an appropriate option." << std::endl;
                        }
                }
        }
        void manageBookings(){  //CASE 3
                std::fstream bookingsFile;
                int choice, selectedBooking;
                std::string line, bookingID, fileUserID, visitData, visitType, status, requestDate;
                std::vector<BookingSystem> bookings;
                bookingsFile.open(bookingsDataFile, std::ios::in);
                for(size_t i = 0; getline(bookingsFile, line); i++){
                        std::stringstream ss(line);
                        getline(ss, bookingID,'\x1F');
                        getline(ss, fileUserID, '\x1F');
                        getline(ss, visitData,'\x1F');
                        getline(ss, visitType,'\x1F');
                        getline(ss, status,'\x1F');
                        getline(ss, requestDate,'\x1F');
                        BookingSystem request;
                        request.setBookingID(std::stoi(bookingID));
                        request.setBookingUserID(std::stoi(fileUserID));
                        request.setVisitDate(visitData);
                        request.setVisitType(visitType);
                        request.setStatus(status);
                        request.setRequestDate(requestDate);
                        bookings.push_back(request);
                }
                bookingsFile.close();
                std::cout << "Listing Bookings..." << std::endl;
                for(size_t i = 0; i < bookings.size(); i++){
                        std::cout << "[" << i + 1 << "] " << bookings[i].getBookingID() << " | " << bookings[i].getBookingUserID() << " | " << bookings[i].getVisitDate() << " | " << bookings[i].getVisitType()  << " | " << bookings[i].getStatus() << " | " << bookings[i].getRequestDate() << std::endl;
                }
                do{
                std::cout << "[*] Select Booking for Approval" << std::endl;
                std::cout << "[0] Back" << std::endl;
                // Prompts: bold cyan
                std::cout << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                selectedBooking = choice - 1;
                std::cin.ignore();
                if (choice == 0) {
                    break;
                }
                if (static_cast<size_t>(choice) <= bookings.size() && choice > 0){
                        char select;
                        std::cout << "Are you sure to approve visitor booking? [y/n]: ";
                        std::cin >> select;
                        std::cin.ignore();
                        if(select == 'y' || select == 'Y'){
                                bookings[selectedBooking].setStatus("Approved");
                                bookingsFile.open(bookingsDataFile, std::ios::trunc | std::ios::out);
                                for(size_t i = 0; i < bookings.size(); i++){
                                        bookingsFile << std::to_string(bookings[i].getBookingID()) + '\x1F' + std::to_string(bookings[i].getBookingUserID()) + '\x1F' + bookings[i].getVisitDate() + '\x1F' + bookings[i].getVisitType() + '\x1F' + bookings[i].getStatus() + '\x1F' + bookings[i].getRequestDate() + '\n';
                                }
                                bookingsFile.close();
                        }
                        else if(select == 'n' || select == 'N'){
                                bookingsFile.open(bookingsDataFile, std::ios::trunc | std::ios::out);
                                bookings[selectedBooking].setStatus("Disapproved");
                                std::cout << "Do you want to keep the booking record? [y/n]: ";
                                std::cin >> select;
                                for(size_t i = 0; i < bookings.size(); i++){
                                        if(select == 'n' || select == 'N'){
                                                if(i == static_cast<size_t>(selectedBooking)){
                                                        continue;
                                                }
                                        }
                                        bookingsFile << bookings[i].getBookingID() << '\x1F' << bookings[i].getBookingUserID() << '\x1F' << bookings[i].getVisitDate() << '\x1F' << bookings[i].getVisitType() << '\x1F' << bookings[i].getStatus() << '\x1F' << bookings[i].getRequestDate() << '\n';
                                }
                                bookingsFile.close();
                        } 
                }
                else if (choice != 0) {
                    std::cout << "\033[1;31mInvalid Selection\033[0m" << std::endl;
                }
                }while(choice != 0);
        }
        void manageAuctions(){
            clearScreen();
            std::string border(100, '=');
            int headingLen = 19;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            // Submenus: auctions (yellow)
            std::cout << std::string(pad, ' ') << "\033[1;33mAuction Management\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::fstream auctionFile;
            auctionFile.open(auctionDataFile, std::ios::in);
            std::vector<AuctionSystem> auctions;
            std::string line;
            while(getline(auctionFile, line)){
                if(line.empty()) continue;
                std::stringstream ss(line);
                std::vector<std::string> fields;
                std::string field;
                while(getline(ss, field, '\x1F')) fields.push_back(field);
                if(fields.size() < 7) continue;
                try {
                    int auctionID = std::stoi(fields[0]);
                    int artworkID = std::stoi(fields[1]);
                    int artistID = std::stoi(fields[2]);
                    std::string startTime = fields[3];
                    std::string endTime = fields[4];
                    double startingBid = std::stod(fields[5]);
                    std::string status = fields[6];
                    AuctionSystem auctionObj;
                    auctionObj.setAuctionID(auctionID);
                    auctionObj.setArtworkID(artworkID);
                    auctionObj.setArtistID(artistID);
                    auctionObj.setStartTime(startTime);
                    auctionObj.setEndTime(endTime);
                    auctionObj.setStartingBid(startingBid);
                    auctionObj.setStatus(status);
                    auctions.push_back(auctionObj);
                } catch (...) { continue; }
            }
            auctionFile.close();
            if(auctions.empty()){
                std::cout << "No Auctions Found." << std::endl;
                return;
            }
            int choice = 0;
            do {
                std::string border(100, '=');
                int headingLen = 17;
                int pad = (int)((border.length() - headingLen) / 2);
                std::cout << '\n' << border << std::endl;
                std::cout << std::string(pad, ' ') << "\033[1;33mAuction List\033[0m" << std::endl;
                std::cout << border << std::endl;
                for (size_t i = 0; i < auctions.size(); ++i) {
                    std::cout << border << std::endl;
                    std::cout << std::left << std::setw(24) << "[Auction #]" << std::right << (i + 1) << std::endl;
                    std::cout << std::left << std::setw(24) << "AuctionID:" << std::right << auctions[i].getAuctionID() << std::endl;
                    std::cout << std::left << std::setw(24) << "ArtworkID:" << std::right << auctions[i].getArtworkID() << std::endl;
                    std::cout << std::left << std::setw(24) << "ArtistID:" << std::right << auctions[i].getArtistID() << std::endl;
                    std::cout << std::left << std::setw(24) << "Start Time:" << std::right << auctions[i].getStartTime() << std::endl;
                    std::cout << std::left << std::setw(24) << "End Time:" << std::right << auctions[i].getEndTime() << std::endl;
                    std::cout << std::left << std::setw(24) << "Status:" << std::right << auctions[i].getStatus() << std::endl;
                    std::cout << std::left << std::setw(24) << "Starting Bid:" << std::right << auctions[i].getStartingBid() << std::endl;
                }
                std::cout << border << std::endl;
                std::cout << "[0] Back" << std::endl;
                std::cout << "\033[1;36m[*] Select Auction to Manage: \033[0m";
                std::cin >> choice;
                std::cin.ignore();
                if(choice > 0 && static_cast<size_t>(choice) <= auctions.size()){
                    int idx = choice - 1;
                    std::cout << "\n[1] Close Auction" << std::endl;
                    std::cout << "[2] Open Auction" << std::endl;
                    std::cout << "[3] Delete Auction" << std::endl;
                    std::cout << "[4] Back" << std::endl;
                    std::cout << "\033[1;36m[*] Selection: \033[0m";
                    int action;
                    std::cin >> action;
                    std::cin.ignore();
                    if(action == 1){
                        auctions[idx].updateStatus("Closed");
                        std::cout << "\033[1;32mAuction closed.\033[0m" << std::endl;
                    } else if(action == 2){
                        auctions[idx].updateStatus("Open");
                        std::cout << "\033[1;32mAuction opened.\033[0m" << std::endl;
                    } else if(action == 3){
                        auctions.erase(auctions.begin() + idx);
                        std::cout << "\033[1;32mAuction deleted.\033[0m" << std::endl;
                    } else if(action == 4) {
                        continue;
                    } else {
                        std::cout << "\033[1;31mInvalid option.\033[0m" << std::endl;
                    }
                    // Save changes to file
                    std::fstream outFile;
                    outFile.open(auctionDataFile, std::ios::trunc | std::ios::out);
                    for(size_t i = 0; i < auctions.size(); ++i) {
                        outFile << auctions[i].getAuctionID() << '\x1F' << auctions[i].getArtworkID() << '\x1F' << auctions[i].getArtistID() << '\x1F' << auctions[i].getStartTime() << '\x1F' << auctions[i].getEndTime() << '\x1F' << auctions[i].getStartingBid() << '\x1F' << auctions[i].getStatus() << '\n';
                    }
                    outFile.close();
                }
            } while(choice != 0);
        }
        void viewAuctionRequests(){
            clearScreen();
            std::string border(100, '=');
            int headingLen = 20;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            // Submenus: auction requests (yellow)
            std::cout << std::string(pad, ' ') << "\033[1;33mAuction Requests\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::fstream applicationFile;
            int choice, selectedApplication;
            std::string line, requestID, fileArtworkID, fileUserID, applicationDate, status, description;
            std::vector<AuctionApplicationRequest> applications;
            applicationFile.open(auctionApplicationFile,  std::ios::in);
            while(getline(applicationFile, line)){
                if(line.empty()) continue;
                std::stringstream ss(line);
                getline(ss, requestID, '\x1F');
                getline(ss, fileArtworkID, '\x1F');
                getline(ss, fileUserID, '\x1F');
                getline(ss, applicationDate, '\x1F');
                getline(ss, status, '\x1F');
                getline(ss, description, '\x1F');
                try {
                    AuctionApplicationRequest request;
                    request.setRequestID(std::stoi(requestID));
                    request.setArtworkID(std::stoi(fileArtworkID));
                    request.setRequestUserID(std::stoi(fileUserID));
                    request.setApplicationDate(applicationDate);
                    request.setStatus(status);
                    request.setAuctionDescription(description);
                    applications.push_back(request);
                } catch (...) { continue; }
            }
            applicationFile.close();
            if(applications.empty()) {
                std::string msg = "No Auction Requests Found";
                int msgPad = (int)((border.length() - msg.length()) / 2);
                std::cout << std::string(msgPad, ' ') << msg << std::endl;
                std::cout << border << std::endl;
                std::cout << "Press Enter to return...";
                std::cin.get();
                return;
            }
for(size_t i = 0; i < applications.size(); i++){
    std::cout << border << std::endl;
    std::cout << std::left << std::setw(24) << "[Request #]" << std::right << (i + 1) << std::endl;
    std::cout << std::left << std::setw(24) << "Request ID:" << std::right << applications[i].getRequestID() << std::endl;
    std::cout << std::left << std::setw(24) << "Artwork ID:" << std::right << applications[i].getArtworkID() << std::endl;
    std::cout << std::left << std::setw(24) << "Artist/User ID:" << std::right << applications[i].getRequestUserID() << std::endl;
    std::cout << std::left << std::setw(24) << "Application Date:" << std::right << applications[i].getApplicationDate() << std::endl;
    std::cout << std::left << std::setw(24) << "Status:" << std::right << applications[i].getStatus() << std::endl;
    std::cout << std::left << std::setw(24) << "Auction Description:" << std::right << applications[i].getAuctionDescription() << std::endl;
}
std::cout << border << std::endl;
do{
    std::cout << "[*] Select Application for Approval" << std::endl;
    std::cout << "[0] Back" << std::endl;
    // Prompts: bold cyan
    std::cout << "\033[1;36m[*] Selection: \033[0m";
    std::cin >> choice;
    selectedApplication = choice - 1;
    std::cin.ignore();
    if (static_cast<size_t>(choice) <= applications.size() && choice > 0){
        char select;
        std::cout << "Are you sure to approve auction request [y/n]: ";
        std::cin >> select;
        std::cin.ignore();
        if(select == 'Y' || select == 'y'){
            applications[selectedApplication].setStatus("Approved");
            applicationFile.open(auctionApplicationFile, std::ios::trunc | std::ios::out);
            for(size_t i = 0; i < applications.size(); i++){
                applicationFile << applications[i].getRequestID() << '\x1F' << applications[i].getArtworkID() << '\x1F' << applications[i].getRequestUserID()  << '\x1F' << applications[i].getApplicationDate() << '\x1F' << applications[i].getStatus() << '\x1F' << applications[i].getAuctionDescription() << '\n';
            }
            applicationFile.close();
        }
        else if(select == 'N' || select == 'n'){
            applications[selectedApplication].setStatus("Disapproved");
            applicationFile.open(auctionApplicationFile, std::ios::trunc | std::ios::out);
            for(size_t i = 0; i < applications.size(); i++){
                applicationFile << applications[i].getRequestID() << '\x1F' << applications[i].getArtworkID() << '\x1F' << applications[i].getRequestUserID() << '\x1F' <<  applications[i].getApplicationDate() << '\x1F' << applications[i].getStatus() << '\x1F' << applications[i].getAuctionDescription() << '\n';
            }
            applicationFile.close();
        }
        else{
            std::cout << "\033[1;31mInvalid Selection\033[0m" << std::endl;
        }
    }
    else if (choice != 0) {
        // Error: red
        std::cout << "\033[1;31mInvalid Selection\033[0m" << std::endl;
    }
}while(choice != 0);
        }
        void viewArtistApplications(){
            clearScreen();
            std::string border(100, '=');
            int headingLen = 19;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            // Submenus: applications (green)
            std::cout << std::string(pad, ' ') << "\033[1;32mArtist Applications\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::fstream applicationFile;
            int choice, selectedApplication;
            std::string line, requestID, fileUserID, applicationDate, status, reason;
            std::vector<ArtistApplicationRequest> applications;
            applicationFile.open(artistApplicationsFile, std::ios::in);
            while(getline(applicationFile, line)){
                if(line.empty()) continue;
                std::stringstream ss(line);
                getline(ss, requestID, '\x1F');
                getline(ss, fileUserID, '\x1F');
                getline(ss, applicationDate, '\x1F');
                getline(ss, status, '\x1F');
                getline(ss, reason, '\x1F');
                try {
                    ArtistApplicationRequest request;
                    request.setRequestID(std::stoi(requestID));
                    request.setRequestUserID(std::stoi(fileUserID));
                    request.setApplicationDate(applicationDate);
                    request.setStatus(status == "1" || status == "true" || status == "Approved");
                    request.setReason(reason);
                    applications.push_back(request);
                } catch (...) { continue; }
            }
            applicationFile.close();
            if(applications.empty()) {
                std::string msg = "No Artist Applications Found";
                int msgPad = (int)((border.length() - msg.length()) / 2);
                std::cout << std::string(msgPad, ' ') << msg << std::endl;
                std::cout << border << std::endl;
                std::cout << "Press Enter to return...";
                std::cin.get();
                return;
            }
            for(size_t i = 0; i < applications.size(); i++){
                std::cout << border << std::endl;
                std::cout << std::left << std::setw(24) << "[Application #]" << std::right << (i + 1) << std::endl;
                std::cout << std::left << std::setw(24) << "Request ID:" << std::right << applications[i].getRequestID() << std::endl;
                std::cout << std::left << std::setw(24) << "User ID:" << std::right << applications[i].getRequestUserID() << std::endl;
                std::cout << std::left << std::setw(24) << "Application Date:" << std::right << applications[i].getApplicationDate() << std::endl;
                std::cout << std::left << std::setw(24) << "Status:" << std::right << (applications[i].getStatus() ? "Approved" : "Pending/Rejected") << std::endl;
                std::cout << std::left << std::setw(24) << "Reason:" << std::right << applications[i].getReason() << std::endl;
            }
            std::cout << border << std::endl;
            do{
                std::cout << "[*] Select Application for Approval" << std::endl;
                std::cout << "[0] Back" << std::endl;
                // Prompts: bold cyan
                std::cout << "\033[1;36m[*] Selection: \033[0m";
                std::cin >> choice;
                selectedApplication = choice - 1;
                std::cin.ignore();
                if (choice == 0) {
                    break;
                }
                if (static_cast<size_t>(choice) <= applications.size() && choice > 0){
                    char select;
                    std::cout << "Are you sure to approve User to Artist Role [y/n]: ";
                    std::cin >> select;
                    std::cin.ignore();
                    if(select == 'y' || select == 'Y'){
                        applications[selectedApplication].setStatus(1);
                        std::vector<std::string> usersData;
                        std::string line, fileUserID, fileFullName, fileUsername, filePassword, fileEmail, fileRole, fileCreatedAt, fileModifiedAt;
                        std::fstream userFile;
                        userFile.open(userDataFile, std::ios::in);
                        while(getline(userFile, line)){
                            usersData.push_back(line);
                        }
                        userFile.close();
                        userFile.open(userDataFile, std::ios::trunc | std::ios:: out);
                        for(size_t i = 0; i < usersData.size(); i++){
                            std::stringstream ss(usersData[i]);
                            getline(ss, fileUserID, '\x1F');
                            getline(ss, fileFullName, '\x1F');
                            getline(ss, fileUsername, '\x1F');
                            getline(ss, filePassword, '\x1F');
                            getline(ss, fileEmail, '\x1F');
                            getline(ss, fileRole, '\x1F');
                            getline(ss, fileCreatedAt, '\x1F');
                            getline(ss, fileModifiedAt, '\x1F');
                            if(fileUserID == std::to_string(applications[selectedApplication].getRequestUserID())){
                                fileRole = "Artist";
                            }
                            usersData[i] = fileUserID + '\x1F' + fileFullName + '\x1F' + fileUsername + '\x1F' + filePassword + '\x1F' + fileEmail + '\x1F' + fileRole + '\x1F' + fileCreatedAt + '\x1F' + fileModifiedAt;
                        }
                        for(size_t i = 0; i < usersData.size(); i++){
                            userFile << usersData[i] << '\n';
                        }
                        userFile.close();
                        applicationFile.open(artistApplicationsFile, std::ios::trunc | std::ios::out);
                        for(size_t i = 0; i < applications.size(); i++){
                            if(i == static_cast<size_t>(selectedApplication)){
                                continue;
                            }
                            applicationFile << applications[i].getRequestID() << '\x1F' << applications[i].getRequestUserID() << '\x1F' << applications[i].getApplicationDate() << '\x1F' << applications[i].getStatus() << '\x1F' << applications[i].getReason() << '\n';
                        }
                        applicationFile.close();
                    }
                    else if(select == 'n' || select == 'N'){
                        applicationFile.open(artistApplicationsFile, std::ios::trunc | std::ios::out);
                        for(size_t i = 0; i < applications.size(); i++){
                            if(i == static_cast<size_t>(selectedApplication)){
                                continue;
                            }
                            applicationFile << applications[i].getRequestID() << '\x1F' << applications[i].getRequestUserID() << '\x1F' << applications[i].getApplicationDate() << '\x1F' << applications[i].getStatus() << '\x1F' << applications[i].getReason() << '\n';
                        }
                        applicationFile.close();
                    } 
                }
                else{
                    // Error: red
                    std::cout << "\033[1;31mInvalid Selection\033[0m" << std::endl;
                }
            }while(choice != 0);
        }
        using User::displayUserInfo;
};