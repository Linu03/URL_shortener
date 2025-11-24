#include "UrlShortener.h"
#include <iostream>
#include <random>    
#include <algorithm> 
#include <iomanip>   
using namespace std;



// Builder & destroyer

UrlShortener::UrlShortener()
{
    loadData();
}

UrlShortener::~UrlShortener()
{
    saveData();
}


void UrlShortener::saveData()
{
    ofstream outFile(DB_FILENAME);
    
    if(!outFile.is_open())
    {
        cerr<<"Error - data could not be saved!\n";
        return;
    }

    for(const auto& [code, data] : shortToDataMap)
    {
        outFile << data.shortCode << " " << data.originalUrl << "\n";
    }
    
    outFile.close();
}

void UrlShortener::loadData()
{
    ifstream inFile(DB_FILENAME);

    if(!inFile.is_open())return;

    string code, url;


    while(inFile >> code >> url )
    {
        UrlData data;
        data.shortCode = code;
        data.originalUrl = url;

    // remake memoory
        shortToDataMap[code] = data;
        longToShortMap[url] = code;
    }

    inFile.close();
}

//  Logic 

string UrlShortener::generateRandomCode()
{
    const string charset = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    
    // generator (Mersenne Twister) - thread safe at initialization, uniform distribution
    static random_device rd;
    static mt19937 gen(rd());
    
    uniform_int_distribution<> dis(0, charset.length() - 1);

    string code = "";
    for (int i = 0; i < CODE_LENGTH; ++i)
    {
        code += charset[dis(gen)];
    }
    return code;
}

string UrlShortener::shortenUrl(const string& longUrl) 
{
    // check 
    if (longToShortMap.find(longUrl) != longToShortMap.end()) {
        return BASE_URL + longToShortMap[longUrl];
    }

    // generate unique code
    string code;
    do
    {
        code = generateRandomCode();
    }while(shortToDataMap.find(code) != shortToDataMap.end());

    //save in memory
    UrlData newData;
    newData.originalUrl = longUrl;
    newData.shortCode = code;

    shortToDataMap[code] = newData;
    longToShortMap[longUrl] = code;

    return BASE_URL + code;
}

string UrlShortener::expandUrl(const string& shortCode)
{
    string cleanCode = shortCode;
    size_t found = shortCode.find(BASE_URL);
    if(found != string::npos)
    {
        cleanCode = shortCode.substr(found + BASE_URL.length());
    }

    if(shortToDataMap.find(cleanCode) != shortToDataMap.end())
    {
        return shortToDataMap[cleanCode].originalUrl;
    }

    return ""; // not found
}

void UrlShortener::printStatistics()
{
    if(shortToDataMap.empty())
    {
        cout << "Statistics do not exist!\n";
        return;
    }


    vector<UrlData> stats;
    for (auto const& [key, val] : shortToDataMap) {
        stats.push_back(val);
    }
    
    cout << "\n--- INFO ---\n";
    cout << left << setw(25) << "Short Code" << setw(10) << "Original URL" << endl;
    cout << "--------------------------------------------------------\n";

    for(const auto& data : stats)
    {
        cout << left << setw(25) << (BASE_URL + data.shortCode)<< setw(10) << data.originalUrl << endl;
    }
    cout << "--------------------------------------------------------\n";
}