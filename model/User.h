#pragma once 
#include <string>
#include <format>
#include <iostream>
#include <iomanip>
#include "utils.h"

class User{
    protected:
        int userID;
        std::string fullName;
        std::string username;
        std::string password;
        std::string email;
        std::string role;
        std::string createdAt;
        std::string modifiedAt;
    public:
        User(int userID,std::string fullName, std::string username,std::string password,std::string email,std::string role, std::string createdAt, std::string modifiedAt){
            this->userID = userID;
            this->fullName = fullName;
            this->username = username;
            this->password = password;
            this->email = email;
            this->role = role;
            this->createdAt = createdAt;
            this->modifiedAt = modifiedAt;
        }
        virtual void showMenu() = 0;
        virtual void displayUserInfo() const {
            const std::string border = std::string(100, '=');
            std::cout << std::endl << border << std::endl;
            int headingLen = 16;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << std::string(pad, ' ') << "\033[1;36mUser Information\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::left << std::setw(18) << "\033[1;36mUserID:\033[0m" << userID << std::endl;
            std::cout << std::left << std::setw(18) << "\033[1;36mFull Name:\033[0m" << fullName << std::endl;
            std::cout << std::left << std::setw(18) << "\033[1;36mUsername:\033[0m" << username << std::endl;
            std::cout << std::left << std::setw(18) << "\033[1;36mEmail:\033[0m" << email << std::endl;
            std::cout << std::left << std::setw(18) << "\033[1;36mRole:\033[0m" << role << std::endl;
            std::cout << std::left << std::setw(18) << "\033[1;36mCreated At:\033[0m" << createdAt << std::endl;
            std::cout << std::left << std::setw(18) << "\033[1;36mModified At:\033[0m" << modifiedAt << std::endl;
            std::cout << border << std::endl;
        }
        virtual ~User() = default;
};