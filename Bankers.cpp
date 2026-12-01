#include <iostream>
using namespace std;

int n, m;
int allocation[10][10], maxNeed[10][10];
int total[10], available[10], need[10][10];

// Safety Function
bool checkSafety()
{
    int work[10], finish[10] = {0};
    int count = 0;

    for(int j = 0; j < m; j++)
        work[j] = available[j];

    cout << "\nSafe Sequence: ";

    while(count < n)
    {
        bool found = false;

        for(int i = 0; i < n; i++)
        {
            if(finish[i] == 0)
            {
                bool possible = true;

                for(int j = 0; j < m; j++)
                {
                    if(need[i][j] > work[j])
                    {
                        possible = false;
                        break;
                    }
                }

                if(possible)
                {
                    for(int j = 0; j < m; j++)
                        work[j] += allocation[i][j];

                    cout << "P" << i+1 << " ";

                    finish[i] = 1;
                    count++;
                    found = true;
                }
            }
        }

        if(!found)
        {
            cout << "\n";
            return false;
        }
    }

    cout << endl;
    return true;
}

int main()
{
    int choice;

    cout << "===== BANKER'S ALGORITHM =====\n";

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    if(n <= 0 || n > 10 || m <= 0 || m > 10)
    {
        cout << "Invalid input!";
        return 0;
    }

    // Input Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
            cin >> allocation[i][j];
    }

    // Input Maximum Matrix
    cout << "\nEnter Maximum Need Matrix:\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
            cin >> maxNeed[i][j];
    }

    // Input Total Resources
    cout << "\nEnter Total Resources:\n";

    for(int j = 0; j < m; j++)
        cin >> total[j];
        
    if(total[j] < 0)
        {
            cout << "Invalid Total Resources!";
            return 0;
        }

    // Validate and calculate Available
    for(int j = 0; j < m; j++)
    {
        int sum = 0;

        for(int i = 0; i < n; i++)
        {
            sum += allocation[i][j];
        }

        available[j] = total[j] - sum;

        if(available[j] < 0)
        {
            cout << "Invalid Total Resources!";
            return 0;
        }
    }

    // Calculate Need Matrix
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
            need[i][j] = maxNeed[i][j] - allocation[i][j];
    }

    // Display Need Matrix
    cout << "\n\nNeed Matrix:\n";
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
            cout << need[i][j] << " ";

        cout << endl;
    }
    
    // Display Available
    cout << "\nAvailable Resources: ";

    for(int j = 0; j < m; j++)
        cout << available[j] << " ";


    // Initial Safety Check
    cout << "\n--- Initial Safety Check ---";

    if(!checkSafety())
    {
        cout << "\nSystem is UNSAFE!";
        return 0;
    }

    cout << "System is SAFE!";

    // Resource Management
    do
    {
        cout << "\n\n===== RESOURCE MANAGEMENT =====";
        cout << "\n1. Increase Available Resources";
        cout << "\n2. Decrease Available Resources";
        cout << "\n3. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        // Increase Resources
        if(choice == 1)
        {
            int add[10];
            bool valid = true;

            cout << "Enter resources to add: ";

            for(int j = 0; j < m; j++)
            {
                cin >> add[j];

                if(add[j] < 0)
                    valid = false;
            }

            if(!valid)
            {
                cout << "Invalid input!";
                continue;
            }

            for(int j = 0; j < m; j++)
                available[j] += add[j];

            cout << "\nResources increased.";

            if(checkSafety())
                cout << "System is SAFE.";
            else
                cout << "System is UNSAFE.";
        }

        // Decrease Resources
        else if(choice == 2)
        {
            int remove[10];
            bool valid = true;

            cout << "Enter resources to remove: ";

            for(int j = 0; j < m; j++)
            {
                cin >> remove[j];

                if(remove[j] < 0 || remove[j] > available[j])
                    valid = false;
            }

            if(!valid)
            {
                cout << "Invalid removal!";
                continue;
            }

            for(int j = 0; j < m; j++)
                available[j] -= remove[j];

            cout << "\nChecking safety after removal...";

            if(checkSafety())
            {
                cout << "System is SAFE.";
                cout << "\nResources removed successfully.";
            }
            else
            {
                cout << "System is UNSAFE.";
                cout << "\nRemoval cancelled.";

                for(int j = 0; j < m; j++)
                    available[j] += remove[j];

                cout << "\nOriginal resources restored.";
            }
        }

        else if(choice != 3)
            cout << "Invalid choice!";

    } while(choice != 3);

    cout << "\nProgram terminated.";

    return 0;
}
