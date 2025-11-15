#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <vector>
#include "model/User.h"
#include "model/Visitor.h"
#include "model/Admin.h"
#include "model/Artist.h"
#include "model/utils.h"

enum : int { kInitialUserID = 241000 };
const std::string auctionDataFile = "data/auctionsInfo.txt";
const std::string auctionApplicationFile = "data/auctionApplications.txt";
const std::string galleryDataFile = "data/galleryInfo.txt";
const std::string userDataFile = "data/usersInfo.txt";
const std::string artworkDataFile = "data/artworksInfo.txt";
const std::string artistApplicationsFile = "data/artistApplications.txt";
const std::string bookingsDataFile = "data/BookingsInfo.txt";
const std::string bidsDataFile = "data/bidsData.txt";
const std::string auctionWinners = "data/auctionWinners.txt";

bool userSignup();
int assignUserID();
bool userLogin();
bool userInfoVerify(const std::string& username);
bool userInfoVerify(const std::string& username, const std::string& password);
std::string userInfoDetails(const std::string& username, const std::string& password);

int main() {
    int choice = 0;
    const std::string border(100, '=');
    do {
        clearScreen();
        std::cout << '\n' << border << std::endl;
        int headingLen = 38;
        int pad = (int)((border.length() - headingLen) / 2);
        std::cout << std::string(pad, ' ') << "\033[1;36mWelcome to Art Gallery Management System\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::cout << "\033[1;37m[1] Login\n[2] Signup\n[3] Exit\033[0m" << std::endl;
        std::cout << std::setfill('-') << std::setw(100) << "" << std::endl;
        std::cout << std::setfill(' ');
        std::cout << "\033[1;36m[*] Selection: \033[0m";
        std::cin >> choice;
        std::cin.ignore();
        clearScreen();
        switch (choice) {
            case 1:
                if (userLogin()) {
                    std::cout << border << std::endl;
                    std::cout << "\033[1;32mUser Logged Out Successfully.\033[0m" << std::endl;
                    std::cout << border << std::endl;
                } else {
                    std::cout << border << std::endl;
                    std::cout << "\033[1;31mError While Logging.\033[0m" << std::endl;
                    std::cout << border << std::endl;
                }
                break;
            case 2:
                if (userSignup()) {
                    std::cout << border << std::endl;
                    std::cout << "\033[1;32mUser Created Successfully.\033[0m" << std::endl;
                    std::cout << border << std::endl;
                } else {
                    std::cout << border << std::endl;
                    std::cout << "\033[1;31mError Creating User.\033[0m" << std::endl;
                    std::cout << border << std::endl;
                }
                break;
            case 3:
                std::cout << border << std::endl;
                std::cout << "\033[1;36mHave a Great Time...\033[0m" << std::endl;
                std::cout << "\033[1;36mExiting Program...\033[0m" << std::endl;
                std::cout << border << std::endl;
                break;
            default:
                std::cerr << border << std::endl;
                std::cerr << "\033[1;31mError! Select an appropriate option [1-3]!\033[0m" << std::endl;
                std::cerr << border << std::endl;
        }
        if (choice != 3) {
            std::cout << "\nPress Enter to continue...";
            std::cin.get();
        }
    } while (choice != 3);
    return 0;
}

bool userSignup() {
    int userID;
    std::string fullName, username, password, confirmPassword, email;
    const std::string role = "Visitor";
    std::string createdAt, modifiedAt;

    const std::string border(100, '=');
    std::cout << border << std::endl;
    std::cout << std::setw((int)(border.length() / 2) + 10) << std::right << "\033[1mSignup - Enter Details\033[0m" << std::endl;
    std::cout << border << std::endl;
    std::cout << "Enter Full Name: ";
    getline(std::cin, fullName);
    while (username.empty()) {
        std::cout << "Choose Username: ";
        getline(std::cin, username);
        if (userInfoVerify(username)) {
            break;
        } else {
            std::cout << "\033[1;31mUsername Already Taken!\033[0m" << std::endl;
            username.clear();
        }
    }
    std::cout << "Enter Email: ";
    getline(std::cin, email);
    do {
        std::cout << "Enter Password: ";
        getline(std::cin, password);
        std::cout << "Confirm Password: ";
        getline(std::cin, confirmPassword);
        if (password != confirmPassword) {
            std::cout << "\033[1;31mEnter Same Password!\033[0m" << std::endl;
        }
    } while (password != confirmPassword);

    time_t currentTime = time(0);
    createdAt = ctime(&currentTime);
    createdAt.pop_back();
    modifiedAt = createdAt;
    userID = assignUserID();

    std::fstream userFile(userDataFile, std::ios::app);
    if (!userFile) {
        std::cerr << "\033[1;31mError: Could not open user data file for writing.\033[0m" << std::endl;
        return false;
    }
    userFile << userID << '\x1F' << fullName << '\x1F' << username << '\x1F' << password << '\x1F' << email << '\x1F' << role << '\x1F' << createdAt << '\x1F' << modifiedAt << '\n';
    userFile.close();
    return true;
}

int assignUserID() {
    std::fstream userFile(userDataFile, std::ios::in);
    std::string lastline, line;
    while (getline(userFile, line)) {
        if (!line.empty()) {
            lastline = line;
        }
    }
    userFile.close();
    if (lastline.empty()) return kInitialUserID;
    std::stringstream ss(lastline);
    std::string userID;
    getline(ss, userID, '\x1F');
    return (std::stoi(userID) + 1);
}

bool userInfoVerify(const std::string& username) {
    std::string line, userID, fullName, fileUsername;
    std::fstream userFile(userDataFile, std::ios::in);
    while (getline(userFile, line)) {
        std::stringstream ss(line);
        getline(ss, userID, '\x1F');
        getline(ss, fullName, '\x1F');
        getline(ss, fileUsername, '\x1F');
        if (fileUsername == username) {
            userFile.close();
            return false;
        }
    }
    userFile.close();
    return true;
}

bool userInfoVerify(const std::string& username, const std::string& password) {
    std::string line, userID, fullName, fileUsername, filePassword;
    std::fstream userFile(userDataFile, std::ios::in);
    while (getline(userFile, line)) {
        std::stringstream ss(line);
        getline(ss, userID, '\x1F');
        getline(ss, fullName, '\x1F');
        getline(ss, fileUsername, '\x1F');
        getline(ss, filePassword, '\x1F');
        if (fileUsername == username && password == filePassword) {
            userFile.close();
            return true;
        }
    }
    userFile.close();
    return false;
}

std::string userInfoDetails(const std::string& username, const std::string& password) {
    std::string line, userID, fullName, fileUsername, filePassword, email, role, createdAt, modifiedAt;
    std::fstream userFile(userDataFile, std::ios::in);
    while (getline(userFile, line)) {
        std::stringstream ss(line);
        getline(ss, userID, '\x1F');
        getline(ss, fullName, '\x1F');
        getline(ss, fileUsername, '\x1F');
        getline(ss, filePassword, '\x1F');
        if (fileUsername == username && password == filePassword) {
            userFile.close();
            return line;
        }
    }
    userFile.close();
    return "Error";
}

bool userLogin() {
    std::string username, password;
    const std::string border(100, '=');
    std::cout << '\n' << border << std::endl;
    std::cout << std::setw((int)(border.length() / 2) + 10) << std::right << "\033[1mLogin\033[0m" << std::endl;
    std::cout << border << std::endl;
    std::cout << "Enter Username: ";
    getline(std::cin, username);
    std::cout << "Enter Password: ";
    getline(std::cin, password);
    std::cout << border << std::endl;
    if (userInfoVerify(username, password)) {
        std::cout << border << std::endl;
        std::cout << "\033[1;32mUser Logged In Successfully.\033[0m" << std::endl;
        std::cout << border << std::endl;
        std::string userInfo = userInfoDetails(username, password);
        if (userInfo == "Error") {
            std::cout << border << std::endl;
            std::cout << "\033[1;31mUnexpected Error! Exiting...\033[0m" << std::endl;
            std::cout << border << std::endl;
            return false;
        }
        std::string temp_userID, fullName, fileUsername, filePassword, email, role, createdAt, modifiedAt;
        std::stringstream ss(userInfo);
        getline(ss, temp_userID, '\x1F');
        getline(ss, fullName, '\x1F');
        getline(ss, fileUsername, '\x1F');
        getline(ss, filePassword, '\x1F');
        getline(ss, email, '\x1F');
        getline(ss, role, '\x1F');
        getline(ss, createdAt, '\x1F');
        getline(ss, modifiedAt, '\x1F');
        int userID = std::stoi(temp_userID);
        User* currentSession = nullptr;
        if (role == "Visitor") {
            currentSession = new Visitor(userID, fullName, fileUsername, filePassword, email, role, createdAt, modifiedAt);
        } else if (role == "Artist") {
            currentSession = new Artist(userID, fullName, fileUsername, filePassword, email, role, createdAt, modifiedAt);
        } else if (role == "Admin") {
            currentSession = new Admin(userID, fullName, fileUsername, filePassword, email, role, createdAt, modifiedAt);
        }
        if (currentSession) {
            currentSession->showMenu();
            delete currentSession;
            return true;
        }
    } else {
        std::cout << border << std::endl;
        std::cout << "\033[1;31mInvalid username or password.\033[0m" << std::endl;
        std::cout << border << std::endl;
    }
    return false;
}
