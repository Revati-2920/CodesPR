
#include <iostream>
using namespace std;

int main()
{
    int n, frames, pages[50];
    int choice, faults = 0, hits = 0;

    cout << "Enter number of pages: ";
    cin >> n;

    cout << "Enter page reference string: ";
    for(int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> frames;

    cout << "\n1. FIFO";
    cout << "\n2. LRU";
    cout << "\n3. Optimal";

    cout << "\nEnter choice: ";
    cin >> choice;

    int memory[20];

    for(int i = 0; i < frames; i++)
        memory[i] = -1;

    int pointer = 0;

    int lastUsed[20] = {0};

    for(int i = 0; i < n; i++)
    {
        int page = pages[i];
        bool found = false;

        // Check whether page is already present
        for(int j = 0; j < frames; j++)
        {
            if(memory[j] == page)
            {
                found = true;
                hits++;
                lastUsed[j] = i;
                break;
            }
        }

        if(found == false)
        {
            faults++;

            int pos = -1;

            // Find empty frame
            for(int j = 0; j < frames; j++)
            {
                if(memory[j] == -1)
                {
                    pos = j;
                    break;
                }
            }

            // If no empty frame, apply replacement
            if(pos == -1)
            {
                if(choice == 1)
                {
                    // FIFO
                    pos = pointer;
                    pointer = (pointer + 1) % frames;
                }
                else if(choice == 2)
                {
                    // LRU
                    pos = 0;

                    for(int j = 1; j < frames; j++)
                    {
                        if(lastUsed[j] < lastUsed[pos])
                            pos = j;
                    }
                }
                else if(choice == 3)
                {
                    // Optimal
                    int farthest = -1;

                    for(int j = 0; j < frames; j++)
                    {
                        int k;

                        for(k = i + 1; k < n; k++)
                        {
                            if(memory[j] == pages[k])
                                break;
                        }

                        if(k == n)
                        {
                            pos = j;
                            break;
                        }

                        if(k > farthest)
                        {
                            farthest = k;
                            pos = j;
                        }
                    }
                }
                else
                {
                    cout << "Invalid choice!";
                    return 0;
                }
            }

            memory[pos] = page;
            lastUsed[pos] = i;
        }

        cout << "\nPage " << page << " : ";

        for(int j = 0; j < frames; j++)
        {
            if(memory[j] == -1)
                cout << "- ";
            else
                cout << memory[j] << " ";
        }

        if(found == true)
            cout << "  Hit";
        else
            cout << "  Page Fault";
    }

    cout << "\n\nTotal Page Faults = " << faults;
    cout << "\nTotal Page Hits = " << hits;

    return 0;
}
