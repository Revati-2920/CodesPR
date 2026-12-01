
#include <iostream>
#include <cstdlib>
using namespace std;

int main()
{
    int ch;
    string name, newname;

    do
    {
        cout << "\n1. Create File";
        cout << "\n2. Display File";
        cout << "\n3. Create Directory";
        cout << "\n4. List Files";
        cout << "\n5. Rename File";
        cout << "\n6. Delete File";
        cout << "\n7. Delete Directory";
        cout << "\n8. Exit";

        cout << "\nEnter choice: ";
        cin >> ch;

        switch(ch)
        {
            case 1:
                cout << "Enter file name: ";
                cin >> name;
                system(("touch " + name).c_str());
                break;

            case 2:
                cout << "Enter file name: ";
                cin >> name;
                system(("cat " + name).c_str());
                break;

            case 3:
                cout << "Enter directory name: ";
                cin >> name;
                system(("mkdir " + name).c_str());
                break;

            case 4:
                system("ls -l");
                break;

            case 5:
                cout << "Enter old name: ";
                cin >> name;
                cout << "Enter new name: ";
                cin >> newname;
                system(("mv " + name + " " + newname).c_str());
                break;

            case 6:
                cout << "Enter file name: ";
                cin >> name;
                system(("rm " + name).c_str());
                break;

            case 7:
                cout << "Enter directory name: ";
                cin >> name;
                system(("rmdir " + name).c_str());
                break;

            case 8:
                cout << "Exiting...";
                break;

            default:
                cout << "Invalid choice!";
        }

    } while(ch != 8);

    return 0;
}
