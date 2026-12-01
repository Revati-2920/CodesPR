
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main()
{
    int n, tq;
    int at[20], bt[20], rem[20], ct[20], tat[20], wt[20];
    bool visited[20] = {false};

    queue<int> q;
    vector<int> gantt, endTime;

    int time = 0, completed = 0;
    float avgWT = 0, avgTAT = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    for(int i = 0; i < n; i++)
    {
        cout << "Enter AT and BT of P" << i+1 << ": ";
        cin >> at[i] >> bt[i];

        rem[i] = bt[i];
    }

    cout << "Enter Time Quantum: ";
    cin >> tq;

    // Add processes arriving at time 0
    for(int i = 0; i < n; i++)
    {
        if(at[i] == 0)
        {
            q.push(i);
            visited[i] = true;
        }
    }

    while(completed < n)
    {
        // If queue is empty, move time to next arrival
        if(q.empty())
        {
            int next = -1;

            for(int i = 0; i < n; i++)
            {
                if(!visited[i] && (next == -1 || at[i] < at[next]))
                    next = i;
            }

            gantt.push_back(-1);
            time = at[next];
            endTime.push_back(time);

            for(int i = 0; i < n; i++)
            {
                if(!visited[i] && at[i] <= time)
                {
                    q.push(i);
                    visited[i] = true;
                }
            }
        }

        int p = q.front();
        q.pop();

        int run;

        if(rem[p] > tq)
            run = tq;
        else
            run = rem[p];

        time = time + run;
        rem[p] = rem[p] - run;

        gantt.push_back(p);
        endTime.push_back(time);

        // Add newly arrived processes
        for(int i = 0; i < n; i++)
        {
            if(!visited[i] && at[i] <= time)
            {
                q.push(i);
                visited[i] = true;
            }
        }

        // Check process completion
        if(rem[p] == 0)
        {
            ct[p] = time;
            tat[p] = ct[p] - at[p];
            wt[p] = tat[p] - bt[p];

            avgWT += wt[p];
            avgTAT += tat[p];

            completed++;
        }
        else
        {
            q.push(p);
        }
    }

    // Gantt Chart
    cout << "\nGANTT CHART\n";

    cout << "|";
    for(int i = 0; i < gantt.size(); i++)
    {
        if(gantt[i] == -1)
            cout << " IDLE |";
        else
            cout << " P" << gantt[i]+1 << " |";
    }

    cout << "\n0";
    for(int i = 0; i < endTime.size(); i++)
        cout << "\t" << endTime[i];

    // Process Table
    cout << "\n\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << i+1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage WT = " << avgWT/n;
    cout << "\nAverage TAT = " << avgTAT/n;

    return 0;
}
