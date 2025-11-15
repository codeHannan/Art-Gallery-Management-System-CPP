#pragma once
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include <iomanip>
#include "utils.h"

extern const std::string galleryDataFile;

class Gallery{
    private:
        int galleryID;
        std::string name;
        std::string contactMail;
        std::string location;
        std::string openingHours;
        std::string description;
    public:
        Gallery() {
            std::fstream galleryFile;
            galleryFile.open(galleryDataFile, std::ios::in);
            std::string temp_galleryID, line;
            getline(galleryFile, line);
            std::stringstream ss(line);
            getline(ss, temp_galleryID, '\x1F');
            getline(ss, name, '\x1F');
            getline(ss, contactMail, '\x1F');
            getline(ss, location, '\x1F');
            getline(ss, openingHours, '\x1F');
            getline(ss, description, '\x1F');
            try {
                this->galleryID = std::stoi(temp_galleryID);
            } catch(const std::exception&) {
                std::cout << "\033[1;31mError: Initialization of Gallery Info failed!\033[0m" << std::endl;
            }
        }
        virtual ~Gallery() = default;
        void displayGalleryInfo() const {
            std::string border(100, '=');
            std::cout << '\n' << border << std::endl;
            int headingLen = 19;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << std::string(pad, ' ') << "\033[1;36mGallery Information\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::left << std::setw(18) << "GalleryID:" << galleryID << std::endl;
            std::cout << std::left << std::setw(18) << "Gallery Name:" << name << std::endl;
            std::cout << std::left << std::setw(18) << "Contact Mail:" << contactMail << std::endl;
            std::cout << std::left << std::setw(18) << "Location:" << location << std::endl;
            std::cout << std::left << std::setw(18) << "Opening Hours:" << openingHours << std::endl;
            std::cout << std::left << std::setw(18) << "Description:" << description << std::endl;
            std::cout << border << std::endl;
        }
        void updateGallery(){

        }
        int getGalleryID() const { return this->galleryID; }
        std::string getName() const { return this->name; }
        std::string getContactMail() const { return this->contactMail; }
        std::string getLocation() const { return this->location; }
        std::string getOpeningHours() const { return this->openingHours; }
        std::string getDescription() const { return this->description; }
        void setGalleryID(int galleryID) { this->galleryID = galleryID; }
        void setName(const std::string& name) { this->name = name; }
        void setContactMail(const std::string& contactMail) { this->contactMail = contactMail; }
        void setLocation(const std::string& location) { this->location = location; }
        void setOpeningHours(const std::string& openingHours) { this->openingHours = openingHours; }
        void setDescription(const std::string& description) { this->description = description; }
};