#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <ctime>
#include <time.h>
#include <vector>
#include <iomanip>

extern const std::string artworkDataFile;
extern const std::string userDataFile;

class Artist;

class Artwork{
    private:
        int artworkID;
        int artistUserID;
        std::string title;
        std::string description;
        std::string creationDate;
        double price;
        std::string imageURL;
        bool isAvailable;
        
    public:
        Artwork() : artworkID(0), artistUserID(0), title(""), description(""), creationDate(""), price(0.0), imageURL(""), isAvailable(true) {}
        Artwork(int artworkID, int artistUserID, const std::string& title, const std::string& description, const std::string& creationDate, double price, const std::string& imageURL, bool isAvailable)
            : artworkID(artworkID), artistUserID(artistUserID), title(title), description(description), creationDate(creationDate), price(price), imageURL(imageURL), isAvailable(isAvailable) {}
        virtual ~Artwork() = default;
        int getArtworkID() const { return this->artworkID; }
        int getArtistUserID() const { return this->artistUserID; }
        std::string getTitle() const { return this->title; }
        std::string getDescription() const { return this->description; }
        std::string getCreationDate() const { return this->creationDate; }
        double getPrice() const { return this->price; }
        std::string getImageURL() const { return this->imageURL; }
        bool getIsAvailable() const { return this->isAvailable; }
        void setArtworkID(int artworkID) { this->artworkID = artworkID; }
        void setArtistUserID(int artistUserID) { this->artistUserID = artistUserID; }
        void setTitle(const std::string& title) { this->title = title; }
        void setDescription(const std::string& description) { this->description = description; }
        void setCreationDate(const std::string& creationDate) { this->creationDate = creationDate; }
        void setPrice(double price) { this->price = price; }
        void setImageURL(const std::string& imageURL) { this->imageURL = imageURL; }
        void setIsAvailable(bool isAvailable) { this->isAvailable = isAvailable; }
        std::string getArtistName() const {
            std::fstream userFile;
            userFile.open(userDataFile, std::ios::in);
            std::string line, fileUserID, fullName;
            while(getline(userFile, line)){
                std::stringstream ss(line);
                getline(ss, fileUserID, '\x1F');
                getline(ss, fullName, '\x1F');
                if(std::stoi(fileUserID) == artistUserID){
                    userFile.close();
                    return fullName;
                }
            }
            userFile.close();
            return "Error";
        }  
        void displayArtworkInfo() const {
            system("cls");
            std::string border(100, '=');
            int headingLen = 19;
            int pad = (int)((border.length() - headingLen) / 2);
            std::cout << '\n' << border << std::endl;
            std::cout << std::string(pad, ' ') << "\033[1;36mArtwork Information\033[0m" << std::endl;
            std::cout << border << std::endl;
            std::cout << std::setfill(' ');
            std::cout << std::left << std::setw(24) << "Artwork ID:" << std::right << artworkID << std::endl;
            std::cout << std::left << std::setw(24) << "Artist:" << std::right << getArtistName() << std::endl;
            std::cout << std::left << std::setw(24) << "Title:" << std::right << title << std::endl;
            std::cout << std::left << std::setw(24) << "Description:" << std::right << description << std::endl;
            std::cout << std::left << std::setw(24) << "Created At:" << std::right << creationDate << std::endl;
            std::cout << std::left << std::setw(24) << "Price:" << std::right << price << std::endl;
            std::cout << std::left << std::setw(24) << "Image URL:" << std::right << imageURL << std::endl;
            std::cout << std::left << std::setw(24) << "Availability:" << std::right << (isAvailable ? "Yes" : "No") << std::endl;
            std::cout << border << std::endl;
            std::cout << "Press Enter to continue...";
            std::cin.get();
        }
        Artwork retrieveData(const std::string& line) const {
            Artwork myArt;
            if(line.empty()){return myArt;}
            std::stringstream ss(line);
            std::string fileArtworkID, fileUserID, fileTitle, fileDescription, fileCreationDate, filePrice, fileImageURL, fileIsAvailable;
            getline(ss, fileArtworkID, '\x1F');
            getline(ss, fileUserID, '\x1F');
            getline(ss, fileTitle, '\x1F');
            getline(ss, fileDescription, '\x1F');
            getline(ss, fileCreationDate, '\x1F');
            getline(ss, filePrice, '\x1F');
            getline(ss, fileImageURL, '\x1F');
            getline(ss, fileIsAvailable, '\x1F');
            // Robust check for valid integers and non-empty fields
            if(fileArtworkID.empty() || fileUserID.empty() || filePrice.empty() || fileIsAvailable.empty()) return myArt;
            try {
                myArt.artworkID = std::stoi(fileArtworkID);
                myArt.artistUserID = std::stoi(fileUserID);
                myArt.price = std::stod(filePrice);
                myArt.isAvailable = (fileIsAvailable == "1" || fileIsAvailable == "Yes" || fileIsAvailable == "yes" || fileIsAvailable == "Y" || fileIsAvailable == "y");
            } catch(...) { return myArt; }
            myArt.title = fileTitle;
            myArt.description = fileDescription;
            myArt.creationDate = fileCreationDate;
            myArt.imageURL = fileImageURL;
            return myArt;
        }
        std::vector<Artwork> viewArtworks(int userID) const {
            std::fstream artworkFile;
            artworkFile.open(artworkDataFile, std::ios::in);
            std::string line, fileArtworkID,fileUserID;
            std::vector<Artwork> Artworks;
            while(getline(artworkFile, line)){
                if(line.empty()) continue;
                std::stringstream ss(line);
                getline(ss, fileArtworkID, '\x1F');
                getline(ss, fileUserID, '\x1F');
                if(fileUserID.empty()) continue;
                int parsedUserID = 0;
                try { parsedUserID = std::stoi(fileUserID); } catch(...) { continue; }
                if(userID == parsedUserID){
                    Artwork myArt = retrieveData(line);
                    if(myArt.getArtworkID() != 0) Artworks.push_back(myArt);
                }
            }
            artworkFile.close();
            return Artworks;
        }
        std::vector<Artwork> viewArtworks() const {
            std::fstream artworkFile;
            artworkFile.open(artworkDataFile, std::ios::in);
            std::string line;
            std::vector<Artwork> Artworks;
            while(getline(artworkFile, line)){
                if(line.empty()) continue;
                Artwork myArt = retrieveData(line);
                // Only add if artworkID and title are valid
                if(myArt.getArtworkID() != 0 && !myArt.getTitle().empty()) Artworks.push_back(myArt);
            }
            artworkFile.close();
            return Artworks;
        }
        int assignArtworkID() const {
            std::fstream artworkFile;
            artworkFile.open(artworkDataFile, std::ios::in);
            std::string lastline, line, temp_artworkID;
            while(getline(artworkFile, line)){
                if(!line.empty()){
                    lastline = line;
                }
            }
            if (lastline.empty()) { return 1; }
            std::stringstream ss(lastline);
            getline(ss, temp_artworkID, '\x1F');
            if(temp_artworkID.empty()) return 1;
            try { return (std::stoi(temp_artworkID) + 1); } catch(...) { return 1; }
        }
        bool uploadArtwork(int userID) {
            int count = 0;
            char temp_Availibility;
            price = 0;
            do {
                std::cout << "Please Enter Correct Details: " << std::endl;
                std::cout << "Title: ";
                getline(std::cin, title);
                std::cout << "Description: ";
                getline(std::cin, description);
                do {
                    std::cout << "Price (Format: 0000.00): ";
                    std::cin >> price;
                    if(std::cin.fail()){
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        std::cout << "\033[1;31mInvalid input. Please enter a numeric value.\033[0m" << std::endl;
                    }
                } while(std::cin.fail());
                std::cin.ignore();
                std::cout << "Enter Image URL: ";
                getline(std::cin, imageURL);
                std::cout << "Availability (y/n): ";
                std::cin >> temp_Availibility;
                std::cin.ignore();
                isAvailable = (temp_Availibility == 'y' || temp_Availibility == 'Y');
                
                if(count > 3){
                    std::cout << "\033[1;31mMaximum attempts reached. Please try again later.\033[0m" << std::endl;
                    return false;
                }
                if(title.empty() || description.empty() || price <= 0 || imageURL.empty()){
                    std::cout << "\033[1;31mAll fields are required and price must be greater than 0!\033[0m" << std::endl;
                    count++;
                }
            } while(title.empty() || description.empty() || price <= 0 || imageURL.empty());

            // Get current time and format it
            time_t currentTime = time(0);
            creationDate = ctime(&currentTime);
            creationDate.pop_back(); // Remove newline character

            artworkID = assignArtworkID();

            std::fstream artworkFile;
            artworkFile.open(artworkDataFile, std::ios::app);
            artworkFile << artworkID << '\x1F' << userID << '\x1F' << title << '\x1F' << description << '\x1F' << creationDate << '\x1F' << price << '\x1F' << imageURL << '\x1F' << isAvailable << '\n';
            artworkFile.close();
            return true;
        }
};