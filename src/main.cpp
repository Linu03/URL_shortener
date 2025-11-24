#include <iostream>
#include <string>
#include "UrlShortener.h"
using namespace std;

void showMenu()
{
    cout << "\n--- Options ---\n";
    cout << "1. Shorten URL\n";
    cout << "2. Access URL (Lookup & Track)\n";
    cout << "3. Stats\n";
    cout << "4. Exit Program & Save data\n";
    cout << "\nSelect an option: ";
}

int main()
{

    UrlShortener app;
    
    int choice;
    string input;

    while(true)
    {
        showMenu();
        if (!(cin >> choice))
        { 
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        
        cin.ignore(); // Clear newline from buffer

        switch(choice)
        {
            case 1:
            {
                cout<<"Enter the long URL: ";
                getline(cin, input);
                if( input.empty() )
                    break;
                
                string shortUrl = app.shortenUrl(input);
                cout<<">> URL Scurtat generat: "<< shortUrl <<endl;
                break;
            }
            case 2: 
            {
                cout<<"Enter the shortened URL ( http://tiny.local/XyZ123 or XyZ123 ): ";
                getline(cin, input);
                
                string longUrl = app.expandUrl(input);
                
                if(!longUrl.empty())
                {
                    cout<<">> Redirect to: "<< longUrl <<endl;
                    
                    #ifdef _WIN32
                        string command = "start " + longUrl;
                        system(command.c_str());
                    #endif
                    

                    
                }else{
                    cout <<"Error - not found!"<<endl;
                }
                break;
            }

            case 3:
                app.printStatistics();
                break;
            case 4:
                cout << "Save data\n";
                return 0;
            default:
                cout<<"Not valid option!\n";
        }
    }
    return 0;
}