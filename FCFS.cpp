
#include <iostream>
using namespace std;

int main()
{
    int n;
    int at[20], bt[20], ct[20], tat[20], wt[20];
    float avgWT = 0, avgTAT = 0;
    int time = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    // Input process details
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter Arrival Time of P" << i + 1 << ": ";
        cin >> at[i];

        cout << "Enter Burst Time of P" << i + 1 << ": ";
        cin >> bt[i];
    }

    // FCFS Scheduling
    for (int i = 0; i < n; i++)
    {
        if (time < at[i])
            time = at[i];

        time += bt[i];
        ct[i] = time;

        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avgWT += wt[i];
        avgTAT += tat[i];
    }

    // Display Gantt Chart
    cout << "\n\nGANTT CHART\n";

    cout << " ";
    for (int i = 0; i < n; i++)
        cout << "--------";
    cout << "-\n|";

    for (int i = 0; i < n; i++)
        cout << "  P" << i + 1 ;

    cout << "\n ";

    for (int i = 0; i < n; i++)
        cout << "--------";
    cout << "-\n";

    cout << "0";
    for (int i = 0; i < n; i++)
        cout << "\t" << ct[i];

    // Display process table
    cout << "\n\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time = " << avgWT / n;
    cout << "\nAverage Turnaround Time = " << avgTAT / n;

    return 0;
}

