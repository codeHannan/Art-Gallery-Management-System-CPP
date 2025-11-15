#pragma once
#include "Gallery.h"
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include "utils.h"

extern const std::string bookingsDataFile;

class BookingSystem : public Gallery{
    private:
        int bookingID;
        int bookingUserID;
        std::string visitDate;
        std::string visitType;
        std::string status;
        std::string requestDate;
    public:
        BookingSystem() : bookingID(0), bookingUserID(0), visitDate(""), visitType(""), status(""), requestDate("") {}
        BookingSystem(int bookingID, int bookingUserID, const std::string& visitDate, const std::string& visitType, const std::string& status, const std::string& requestDate)
            : bookingID(bookingID), bookingUserID(bookingUserID), visitDate(visitDate), visitType(visitType), status(status), requestDate(requestDate) {}
        virtual ~BookingSystem() = default;
    void bookinglistMenu(int userID){
        int choice;
        clearScreen();
        std::string border(100, '=');
        std::cout << border << std::endl;
        int headingLen = 18;
        int pad = (int)((border.length() - headingLen) / 2);
        std::cout << std::string(pad, ' ') << "\033[1;36mPrevious Bookings\033[0m" << std::endl;
        std::cout << border << std::endl;
        listBooking(userID);
        do{
            std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
            std::cout << std::setfill(' ');
            std::cout << "\033[1;36m[*] Enter BookingID to Delete\033[0m" << std::endl;
            std::cout << "[0] Back" << std::endl;
            std::cout << "\033[1;36m[*] Selection: \033[0m";
            std::cin >> choice;
            if(choice != 0 && choice > 0){
                deleteBooking(choice);
            }
            else if(choice == 0){
                std::cout << "\033[1mReturning...\033[0m" << std::endl;
            }
            else{
                std::cout << "\033[1;31mEnter a Valid Input\033[0m" << std::endl; 
            }
            std::cout << "Press Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }while(choice != 0);
    }
    void deleteBooking(int deleteID){
        char choice;
        std::string border(100, '=');
        int headingLen = 14;
        int pad = (int)((border.length() - headingLen) / 2);
        std::cout << border << std::endl;
        std::cout << std::string(pad, ' ') << "\033[1;31mDelete Booking\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::cout << "Are you sure to delete this booking [y/n]: ";
        std::cin >> choice;
        if(choice == 'y' || choice == 'Y'){
            std::vector<BookingSystem> totalBookings;
            std::fstream bookingsFile;
            bookingsFile.open(bookingsDataFile, std::ios::in);
            std::vector<BookingSystem> Bookings = listBooking();
            for(size_t index = 0; index < Bookings.size(); index++){
                if(deleteID == Bookings[index].bookingID){
                    Bookings.erase(Bookings.begin() + index);
                    break;
                }
            }
            bookingsFile.close();
            bookingsFile.open(bookingsDataFile, std::ios::trunc | std::ios::out);
            for(size_t i = 0; i < Bookings.size(); i++){
                bookingsFile << std::to_string(Bookings[i].bookingID) + '\x1F' + std::to_string(Bookings[i].bookingUserID) + '\x1F' + Bookings[i].visitDate + '\x1F' + Bookings[i].visitType + '\x1F' + Bookings[i].status + '\x1F' + Bookings[i].requestDate + '\n';
            }
            std::cout << "\033[1;32mBooking Successfully Deleted\033[0m" << std::endl;
        } 
        else if(choice == 'n' || choice == 'N'){
            std::cout << "\033[1mKeeping Booking\033[0m" << std::endl;
        }
        else{
            std::cout << "\033[1;31mInvalid choice! Keeping and Returning\033[0m" << std::endl;
        }
        std::cout << "Press Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
    BookingSystem retrieveData(std::string line){
        BookingSystem myBooking;
        if(line.empty()){return myBooking;}
        std::stringstream ss(line);
        std::string fileBookingID, fileUserID, fileVisitDate, fileVisitType, fileStatus, fileRequestDate;
        getline(ss, fileBookingID, '\x1F');
        getline(ss, fileUserID, '\x1F');
        getline(ss, fileVisitDate, '\x1F');
        getline(ss, fileVisitType, '\x1F');
        getline(ss, fileStatus, '\x1F');
        getline(ss, fileRequestDate, '\x1F');
        myBooking.bookingID = (std::stoi(fileBookingID));
        myBooking.bookingUserID = (std::stoi(fileUserID));
        myBooking.visitDate = fileVisitDate;
        myBooking.visitType = fileVisitType;
        myBooking.status = fileStatus;
        myBooking.requestDate = fileRequestDate;
        return myBooking;
    }
    void listBooking(int userID){
        std::fstream bookingFile;
        bookingFile.open(bookingsDataFile, std::ios::in);
        std::string line, fileBookingID,fileUserID;
        std::vector<BookingSystem> Bookings;
        while(getline(bookingFile, line)){
            std::stringstream ss(line);
            getline(ss, fileBookingID, '\x1F');
            getline(ss, fileUserID, '\x1F');

            if(userID == std::stoi(fileUserID)){
                BookingSystem myBooking = retrieveData(line);
                Bookings.push_back(myBooking);
            }
        }
        bookingFile.close();
        if(Bookings.empty()){
            std::string border(100, '=');
            std::cout << border << std::endl;
            std::cout << std::setw((int)(border.length() / 2) + 19) << std::right << "\033[1;35mNo Bookings Found\033[0m" << std::endl;
            std::cout << border << std::endl;
            return;
        }
        std::cout << std::left << std::setw(10) << "[No]" << std::setw(12) << "BookingID" << std::setw(12) << "Visit Date" << std::setw(12) << "Type" << std::setw(10) << "Status" << std::setw(14) << "Request Date" << std::endl;
        std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
        for(size_t i = 0; i < Bookings.size(); i++){
            std::cout << std::setfill(' ') << std::left << std::setw(10) << (i+1)
                << std::setw(12) << Bookings[i].bookingID
                << std::setw(12) << Bookings[i].visitDate
                << std::setw(12) << Bookings[i].visitType
                << std::setw(10) << Bookings[i].status
                << std::setw(14) << Bookings[i].requestDate
                << std::endl;
        }
        std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
    }
    std::vector<BookingSystem> listBooking(){
        std::fstream bookingFile;
        bookingFile.open(bookingsDataFile, std::ios::in);
        std::string line, fileBookingID,fileUserID;
        std::vector<BookingSystem> Bookings;
        while(getline(bookingFile, line)){
                BookingSystem myBooking = retrieveData(line);
                Bookings.push_back(myBooking);
        }
        bookingFile.close();
        return Bookings;
    }
    int assignBookingID(){
        std::fstream bookingFile;
        bookingFile.open(bookingsDataFile, std::ios::in);
        std::string lastline,line;
        while(getline(bookingFile, line)){
          if(!line.empty()){
              lastline = line;
          }
        }
        if(lastline.empty()) return 100;
        std::stringstream ss(lastline);
        std::string fileBookingID;
        getline(ss, fileBookingID, '\x1F');
        bookingFile.close();
            return (std::stoi(fileBookingID) + 1);
        }
    void createBooking(int userID){
        int day, month, year, choice;
        bool valid;
        clearScreen();
        std::string border(60, '=');
        std::cout << border << std::endl;
        std::cout << std::setw((int)(border.length() / 2) + 10) << std::right << "\033[1;36mCreate Booking\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::cout << "Select Date" << std::endl;
        do{
            std::cout << "Month [1-12]: ";
            std::cin >> month;
            std::cin.ignore();
            if(month >= 1 && month <= 12){
                valid = 1;
            }
            else{
                std::cout << "Enter a Valid Input" << std::endl;
                valid = 0;
            }
        }while(!valid);
        do{
            std::cout << "Day [1-31]: ";
            std::cin >> day;
            std::cin.ignore();
            if(day >= 1 && day <= 31){
                valid = 1;
            }
            else{
                std::cout << "Enter a Valid Input" << std::endl;
                valid = 0;
            }
        }while(!valid);
        do{
            std::cout << "Year [20XX]: ";
            std::cin >> year;
            std::cin.ignore();
            if(year >= 2000 && year <= 2999){
                valid = 1;
            }
            else{
                std::cout << "Enter a Valid Input" << std::endl;
                valid = 0;
            }
        }while(!valid);
        visitDate = std::to_string(month) + "/" + std::to_string(day) + "/" + std::to_string(year); 
        std::cout << "Select Visit Type" << std::endl;
        std::cout << "[1] Real" << std::endl;
        std::cout << "[2] Virtual" << std::endl;
        do{
            std::cout << "\033[1;36m[*] Selection: \033[0m";
            std::cin >> choice;
            if(choice == 1){
                visitType = "Real";
                valid = 1;
            }
            else if(choice == 2){
                visitType = "Virtual";
                valid = 1;
            }
            else{
                std::cout << "Enter a Valid Input" << std::endl;
                valid = 0;
            }
        }while(!valid);
        time_t currentTime = time(0);
        requestDate = ctime(&currentTime);
        requestDate.pop_back();
        bookingUserID = userID;
        bookingID = assignBookingID();
        if(bookingID == 0){
            std::cout << "Failed to assign Booking ID";
            return;
        }
        status = "Pending";
        std::fstream bookingFile;
        bookingFile.open(bookingsDataFile, std::ios::app);
        bookingFile << std::to_string(bookingID) + '\x1F' + std::to_string(bookingUserID) + '\x1F' + visitDate + '\x1F' + visitType + '\x1F' + status + '\x1F' + requestDate + '\n';
        bookingFile.close();
        int headingLen = 16;
        int pad = (int)((100 - headingLen) / 2);
        border = std::string(100, '=');
        std::cout << '\n' << border << std::endl;
        std::cout << std::string(pad, ' ') << "\033[1;32mBooking Created\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::cout << std::left << std::setw(24) << "Booking ID:" << bookingID << std::endl;
        std::cout << std::left << std::setw(24) << "User ID:" << bookingUserID << std::endl;
        std::cout << std::left << std::setw(24) << "Visit Date:" << visitDate << std::endl;
        std::cout << std::left << std::setw(24) << "Visit Type:" << visitType << std::endl;
        std::cout << std::left << std::setw(24) << "Status:" << status << std::endl;
        std::cout << std::left << std::setw(24) << "Request Date:" << requestDate << std::endl;
        std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
        std::cout << std::setfill(' ');
        std::cout << "Press Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
    void setBookingID(int bookingID){
        this->bookingID = bookingID;
    }
    void setBookingUserID(int bookingUserID){
        this->bookingUserID = bookingUserID;
    }
    void setVisitDate(std::string visitDate){
        this->visitDate = visitDate;
    }
    void setVisitType(std::string visitType){
        this->visitType = visitType;
    }
    void setStatus(std::string status){
        this->status = status;
    }
    void setRequestDate(std::string requestDate){
        this->requestDate = requestDate;
    }
    int getBookingID() const {
        return this->bookingID;
    }
    int getBookingUserID() const {
        return this->bookingUserID;
    }
    std::string getVisitDate() const {
        return this->visitDate;
    }
    std::string getVisitType() const {
        return this->visitType;
    }
    std::string getStatus() const {
        return this->status;
    }
    std::string getRequestDate() const {
        return this->requestDate;
    }
};