
#include <iostream>
#include <cstdlib>
using namespace std;

int main()
{
    string file;
    int ch, permission;

    cout << "Enter file name: ";
    cin >> file;

    do
    {
        cout << "\n1. Check Permissions";
        cout << "\n2. Set Read Permission";
        cout << "\n3. Set Write Permission";
        cout << "\n4. Set Execute Permission";
        cout << "\n5. Set All Permissions";
        cout << "\n6. Exit";

        cout << "\nEnter choice: ";
        cin >> ch;

        switch(ch)
        {
            case 1:
                system(("ls -l " + file).c_str());
                break;

            case 2:
                system(("chmod u+r " + file).c_str());
                break;

            case 3:
                system(("chmod u+w " + file).c_str());
                break;

            case 4:
                system(("chmod u+x " + file).c_str());
                break;

            case 5:
                cout << "Enter permission (e.g. 755): ";
                cin >> permission;

                system(("chmod " + to_string(permission) + " " + file).c_str());
                break;

            case 6:
                cout << "Exiting...";
                break;

            default:
                cout << "Invalid choice!";
        }

    } while(ch != 6);

    return 0;
}
