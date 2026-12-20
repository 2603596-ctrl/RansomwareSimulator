#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;
using namespace std;

const string SANDBOX = "./SandboxFiles";
const char KEY = 'K';

void xorFile(const string &inPath, const string &outPath) {
    ifstream in(inPath, ios::binary);
    string data((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();

    for (size_t i = 0; i < data.size(); i++) {
        data[i] ^= KEY;
    }

    ofstream out(outPath, ios::binary);
    out.write(data.c_str(), data.size());
    out.close();
}

void initSandbox() {
    if (!fs::exists(SANDBOX)) {
        fs::create_directory(SANDBOX);
    }
    if (!fs::exists(SANDBOX + "/notes.txt") && !fs::exists(SANDBOX + "/notes.txt.locked")) {
        ofstream f1(SANDBOX + "/notes.txt");
        f1 << "Cyber Security Semester 1 Project Notes\n";
        f1.close();

        ofstream f2(SANDBOX + "/grades.txt");
        f2 << "Intro to Cyber Security: A\n";
        f2.close();
    }
}

int main()
{
    int choice;
    initSandbox();

    do
    {
        cout << "\n==============================\n";
        cout << "     RANSOMWARE SIMULATOR\n";
        cout << "==============================\n";

        cout << "\n1. Ransomware Simulation";
        cout << "\n2. Awareness";
        cout << "\n3. Prevention";
        cout << "\n4. Backup and Recovery";
        cout << "\n5. Decrypt Simulation";
        cout << "\n6. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1: {
                int lockedCount = 0;
                for (const auto &entry : fs::directory_iterator(SANDBOX)) {
                    string p = entry.path().string();
                    if (entry.path().filename() != "README_DECRYPT.txt" && entry.path().extension() != ".locked") {
                        xorFile(p, p + ".locked");
                        fs::remove(p);
                        lockedCount++;
                    }
                }
                ofstream note(SANDBOX + "/README_DECRYPT.txt");
                note << "SIMULATION ONLY: Your sandbox files are locked.\nUse Option 5 (Decrypt Simulation) to restore them.\n";
                note.close();

                cout << "\nSIMULATION WARNING";
                cout << "\nYour files appear locked! (" << lockedCount << " files encrypted in ./SandboxFiles)";
                cout << "\nThis is only a safe demonstration.\n";
                break;
            }

            case 2:
                cout << "\nAWARENESS";
                cout << "\nBe careful with suspicious emails and unknown attachments.\n";
                break;

            case 3:
                cout << "\nPREVENTION";
                cout << "\nUse strong passwords, antivirus, and keep your system updated.\n";
                break;

            case 4:
                cout << "\nBACKUP AND RECOVERY";
                cout << "\nKeep regular offline backups to recover without paying ransom.\n";
                break;

            case 5: {
                int restoredCount = 0;
                for (const auto &entry : fs::directory_iterator(SANDBOX)) {
                    string p = entry.path().string();
                    if (entry.path().extension() == ".locked") {
                        string orig = p.substr(0, p.size() - 7);
                        xorFile(p, orig);
                        fs::remove(p);
                        restoredCount++;
                    }
                }
                if (fs::exists(SANDBOX + "/README_DECRYPT.txt")) {
                    fs::remove(SANDBOX + "/README_DECRYPT.txt");
                }

                cout << "\nDECRYPT SIMULATION";
                cout << "\nFictional recovery demonstration complete (" << restoredCount << " files restored).\n";
                break;
            }

            case 6:
                cout << "\nThank you for using our simulator!\n";
                break;

            default:
                cout << "\nInvalid choice!\n";
        }

    } while(choice != 6);

    return 0;
}
