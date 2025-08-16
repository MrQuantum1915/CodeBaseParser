#include <iostream>
#include <iomanip>
#include <filesystem>
#include <fstream>
// Coded by Mr.Quantum (Darshan Patel)
using namespace std;
namespace fs = std::filesystem;

#define ll long long
#define clearPrevLine cout << "\033[A\33[2K\r"

int main()
{
    fs::path dirPath = ".";
    while (true)
    {
        cout << "Enter CodeBase folder path: ";
        string pathInput;
        getline(cin, pathInput);
        dirPath = fs::path(pathInput);

        if (!fs::exists(dirPath) || !fs::is_directory(dirPath))
        {
            cout << "There's no such directory. Please enter a valid path.\n";
        }
        else
        {
            break;
        }
    }

    ll fileCnt = 0;
    cout << "Scanning the folder..." << endl;
    for (auto it : fs::recursive_directory_iterator(dirPath))
    {
        if (it.is_regular_file())
        {
            fileCnt++;
        }
        cout << "File Count: " << fileCnt << endl;
        clearPrevLine;
    }
    cout << "\nThere are " << fileCnt << " files in the directory. Parse files? (Y/n): ";
    char userPrompt = 'n';
    cin >> userPrompt;
    if (userPrompt == 'Y' || userPrompt == 'y')
    {

        ll codeBaseLineCnt = 0;

        ofstream tempLogger("TempData.txt");
        tempLogger << left << setw(40) << "Lines"
                   << setw(80) << "Path" << "\n";
        tempLogger << string(132, '-') << "\n";

        cout << "\nParsing each file..." << endl;

        float progress = 0;
        int filesParsed = 0;
        for (auto &it : fs::recursive_directory_iterator(dirPath, fs::directory_options::skip_permission_denied))
        {
            if (it.is_regular_file())
            {
                filesParsed++;
                fstream stream(it.path());
                if (!stream.is_open())
                { // SKIP UNDREADaBLE FILES
                    continue;
                }
                if (it.path().filename().string().find(".fuse_hidden") == 0)
                {
                    continue; // skip FUSE temp files
                }

                ll localCnt = 0;
                string lineData;
                while (getline(stream, lineData))
                {
                    localCnt++;
                }
                stream.close();

                tempLogger << left << setw(40) << localCnt
                           << setw(80) << it.path().string() << "\n";

                codeBaseLineCnt += localCnt;
            }
            progress = (float(filesParsed) / float(fileCnt)) * 100.0;
            clearPrevLine;
            cout << "Status : " << progress << "%" << endl;
        }
        tempLogger.close();
        cout << "\nParsing Complete!" << endl;

        ifstream tempIn("TempData.txt");
        ofstream finalLogger("ParsedData.txt");

        finalLogger << "Total number of files in the CodeBase = " << fileCnt << "\n";
        finalLogger << "Total number of Lines in the CodeBase = " << codeBaseLineCnt << "\n\n";

        finalLogger << tempIn.rdbuf();

        tempIn.close();
        finalLogger.close();

        fs::remove("TempData.txt");
        cout << "Logged the Data in \"ParsedData.txt\" successfully!" << endl;
    }
    else
    {
        cout << "\nSee you next time!" << endl;
        return 0;
    }
    return 0;
}