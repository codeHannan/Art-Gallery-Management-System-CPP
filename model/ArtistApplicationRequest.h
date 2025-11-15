#pragma once
#include "Visitor.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <time.h>
#include <ctime>
#include <iomanip>
#include "utils.h"
#include <algorithm>

extern const std::string artistApplicationsFile;

class ArtistApplicationRequest{
    private:
        int requestID;
        int requestUserID;
        std::string applicationDate;
        bool status;
        std::string reason;
    public:
        ArtistApplicationRequest() {}
        ArtistApplicationRequest(std::string reason){
            this->reason = reason;
        }
        int assignRequestID(std::string artistApplicationFile){
            std::fstream applicationFile;
            applicationFile.open(artistApplicationFile, std::ios::in);
            std::string lastline, line;
            while(getline(applicationFile, line)){
                if(!line.empty()){
                    lastline = line;
                }
            }
            applicationFile.close();
            if(lastline.empty()) return 1;
            std::stringstream ss(lastline);
            std::string temp_requestID;
            getline(ss, temp_requestID, '\x1F');
            return (std::stoi(temp_requestID) + 1);
        }
        bool artistApplicationVerify(std::string artistApplicationsFile, int userID){
            std::fstream applicationFile;
            applicationFile.open(artistApplicationsFile, std::ios::in);
            std::string line, requestID, fileUserID;
            while(getline(applicationFile, line)){
                if(line.empty()) continue;
                std::stringstream ss(line);
                std::vector<std::string> fields;
                std::string field;
                while(getline(ss, field, '\x1F')) {
                    fields.push_back(field);
                }
                if(fields.size() < 2) continue;
                bool isNumeric = !fields[1].empty() && std::all_of(fields[1].begin(), fields[1].end(), ::isdigit);
                if(!isNumeric) continue;
                if(userID == std::stoi(fields[1])){
                    applicationFile.close();
                    return 1;
                }
            }
            applicationFile.close();
            return 0;
        }
        void displayApplicationInfo() const {
            std::string border(100, '=');
            std::cout << border << std::endl;
            int headingLen = 18;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << std::string(pad, ' ') << "\033[1;32mArtist Application\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::left << std::setw(20) << "Request ID:" << requestID << std::endl;
            std::cout << std::setw(20) << "User ID:" << requestUserID << std::endl;
            std::cout << std::setw(20) << "Date:" << applicationDate << std::endl;
            std::cout << std::setw(20) << "Status:" << (status ? "Approved" : "Pending/Rejected") << std::endl;
            std::cout << std::setw(20) << "Reason:" << reason << std::endl;
            std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
        }
        void process(int userID, std::string artistApplicationFile){
            std::fstream applicationFile;
            applicationFile.open(artistApplicationFile, std::ios::app);
            requestID = assignRequestID(artistApplicationFile);
            time_t currentTime = time(0);
            applicationDate = ctime(&currentTime);
            if (!applicationDate.empty() && applicationDate.back() == '\n') applicationDate.pop_back();
            status = 0;
            applicationFile << requestID << '\x1F' << userID << '\x1F' << applicationDate << '\x1F' << status << '\x1F' << reason << '\n';
            applicationFile.close();
            std::string border(100, '=');
            int headingLen = 20;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;32mApplication Submitted\033[0m" << std::endl;
            std::cout << border << std::endl;
            displayApplicationInfo();
            std::cout << "Press Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }
        void setRequestID(int requestID){
            this->requestID = requestID;
        }
        void setRequestUserID(int requestUserID){
            this->requestUserID = requestUserID;
        }
        void setApplicationDate(std::string applicationDate){
            this->applicationDate = applicationDate;
        }
        void setStatus(bool status){
            this->status = status;
        }
        void setReason(std::string reason){
            this->reason = reason;
        }
        int getRequestID(){
            return requestID;
        }
        int getRequestUserID(){
            return requestUserID;
        }
        std::string getApplicationDate(){
            return applicationDate;
        }
        bool getStatus(){
            return status;
        }
        std::string getReason(){
            return reason;
        }
};