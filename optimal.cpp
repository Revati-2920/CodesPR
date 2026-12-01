#include <iostream>
using namespace std;

int main() {
    int pages[100], frames[10];
    int n, f, hits = 0, faults = 0;

    cout << "Enter number of pages: ";
    cin >> n;

    cout << "Enter page reference string: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> f;

    for (int i = 0; i < f; i++)
        frames[i] = -1;

    cout << "\nPage\tFrames\t\tStatus\n";

    for (int i = 0; i < n; i++) {
        int found = 0;

        // Check if page is already in frames (HIT)
        for (int j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                hits++;
                break;
            }
        }

        // If not found (PAGE FAULT)
        if (!found) {
            int replaceIdx = -1;

            // 1. Check if there is any empty frame first
            for (int j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    replaceIdx = j;
                    break;
                }
            }

            // 2. If no empty frame, find the page used farthest in the future
            if (replaceIdx == -1) {
                int farthest = i + 1;
                replaceIdx = 0;

                for (int j = 0; j < f; j++) {
                    int nextUse = -1;

                    // Look ahead in the reference string
                    for (int k = i + 1; k < n; k++) {
                        if (frames[j] == pages[k]) {
                            nextUse = k;
                            break;
                        }
                    }

                    // If a page is never used again, replace it immediately
                    if (nextUse == -1) {
                        replaceIdx = j;
                        break;
                    }

                    // Otherwise, track the one used farthest in the future
                    if (nextUse > farthest) {
                        farthest = nextUse;
                        replaceIdx = j;
                    }
                }
            }

            frames[replaceIdx] = pages[i];
            faults++;
        }

        // Print current state
        cout << pages[i] << "\t";
        for (int j = 0; j < f; j++) {
            if (frames[j] == -1)
                cout << "- ";
            else
                cout << frames[j] << " ";
        }
        cout << "\t" << (found ? "HIT" : "PAGE FAULT") << endl;
    }

    cout << "\nTotal Page Faults: " << faults;
    cout << "\nTotal Page Hits: " << hits << endl;

    return 0;
}
