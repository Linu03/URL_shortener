#ifndef URL_SHORTENER_H
#define URL_SHORTENER_H

#include <string>
#include <unordered_map>
#include <vector>
#include <fstream> 

struct UrlData{
    std::string originalUrl;
    std::string shortCode;
    int clickCount;
};

class UrlShortener {
private:
    const std::string BASE_URL = "http://ShLnk/";
    const std::string DB_FILENAME = "urls_db.txt"; 
    const int CODE_LENGTH = 6;

    // Hash maps - fast access
    std::unordered_map<std::string, UrlData> shortToDataMap;
    std::unordered_map<std::string, std::string> longToShortMap;

    // Intern functions
    std::string generateRandomCode();
    void loadData();
    void saveData();

public:
    UrlShortener();   
    ~UrlShortener(); 

    std::string shortenUrl(const std::string& longUrl);
    std::string expandUrl(const std::string& shortCode);
    void printStatistics();
};

#endif