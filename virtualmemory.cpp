#include <iostream>
#include <vector>
#include <queue>
#include <list>
#include <unordered_map>
#include <set>
#include <iomanip>
using namespace std;

// Function to display current frame state
void displayFrames(const vector<int> &frames, int fault = -1)
{
    cout << "[ ";
    for (int page : frames)
    {
        if (page == fault)
            cout << "(" << page << ") ";
        else if (page == -1)
            cout << " -  ";
        else
            cout << page << " ";
    }
    cout << "]";
}

// FIFO Page Replacement with step-by-step display
int fifoPageReplacement(const vector<int> &pageRef, int frameSize, bool showSteps = false)
{
    queue<int> frameQueue;
    set<int> frameSet;
    int pageFaults = 0;
    vector<int> frames(frameSize, -1); // For display purposes
    int queueIndex = 0;

    if (showSteps)
    {
        cout << "\nFIFO Page Replacement Simulation:\n";
        cout << "Reference String: ";
        for (int page : pageRef)
            cout << page << " ";
        cout << "\nFrame Size: " << frameSize << "\n\n";
    }

    for (int i = 0; i < pageRef.size(); i++)
    {
        int page = pageRef[i];
        bool fault = false;

        if (showSteps)
        {
            cout << "Access " << page << ": ";
        }

        if (frameSet.find(page) == frameSet.end())
        {
            pageFaults++;
            fault = true;

            if (frameQueue.size() == frameSize)
            {
                int oldPage = frameQueue.front();
                frameQueue.pop();
                frameSet.erase(oldPage);

                // Update display frames
                for (int &p : frames)
                {
                    if (p == oldPage)
                    {
                        p = page;
                        break;
                    }
                }
            }
            else
            {
                frames[queueIndex++] = page;
            }

            frameQueue.push(page);
            frameSet.insert(page);
        }

        if (showSteps)
        {
            displayFrames(frames, fault ? page : -1);
            if (fault)
                cout << " (Page Fault)";
            cout << "\n";
        }
    }

    if (showSteps)
    {
        cout << "\nTotal Page Faults: " << pageFaults << "\n";
    }

    return pageFaults;
}

// LRU Page Replacement with step-by-step display
int lruPageReplacement(const vector<int> &pageRef, int frameSize, bool showSteps = false)
{
    list<int> frameList;
    unordered_map<int, list<int>::iterator> pageMap;
    int pageFaults = 0;
    vector<int> frames(frameSize, -1); // For display purposes

    if (showSteps)
    {
        cout << "\nLRU Page Replacement Simulation:\n";
        cout << "Reference String: ";
        for (int page : pageRef)
            cout << page << " ";
        cout << "\nFrame Size: " << frameSize << "\n\n";
    }

    for (int i = 0; i < pageRef.size(); i++)
    {
        int page = pageRef[i];
        bool fault = false;

        if (showSteps)
        {
            cout << "Access " << page << ": ";
        }

        if (pageMap.find(page) == pageMap.end())
        {
            pageFaults++;
            fault = true;

            if (frameList.size() == frameSize)
            {
                int oldPage = frameList.back();
                frameList.pop_back();
                pageMap.erase(oldPage);

                // Update display frames
                for (int &p : frames)
                {
                    if (p == oldPage)
                    {
                        p = page;
                        break;
                    }
                }
            }
            else
            {
                frames[frameList.size()] = page;
            }
        }
        else
        {
            frameList.erase(pageMap[page]);
        }

        frameList.push_front(page);
        pageMap[page] = frameList.begin();

        if (showSteps)
        {
            // Update frames in LRU order for display
            auto it = frameList.begin();
            for (int j = 0; j < frameSize; j++)
            {
                if (j < frameList.size())
                {
                    frames[j] = *it;
                    ++it;
                }
                else
                {
                    frames[j] = -1;
                }
            }

            displayFrames(frames, fault ? page : -1);
            if (fault)
                cout << " (Page Fault)";
            cout << "\n";
        }
    }

    if (showSteps)
    {
        cout << "\nTotal Page Faults: " << pageFaults << "\n";
    }

    return pageFaults;
}

// Second Chance Page Replacement with step-by-step display
int secondChancePageReplacement(const vector<int> &pageRef, int frameSize, bool showSteps = false)
{
    queue<int> frameQueue;
    unordered_map<int, bool> referenceBit;
    set<int> frameSet;
    int pageFaults = 0;
    vector<int> frames(frameSize, -1); // For display purposes
    int queueIndex = 0;

    if (showSteps)
    {
        cout << "\nSecond Chance Page Replacement Simulation:\n";
        cout << "Reference String: ";
        for (int page : pageRef)
            cout << page << " ";
        cout << "\nFrame Size: " << frameSize << "\n\n";
        cout << "Legend: (page) = new/replaced page, * = reference bit set\n\n";
    }

    for (int i = 0; i < pageRef.size(); i++)
    {
        int page = pageRef[i];
        bool fault = false;

        if (showSteps)
        {
            cout << "Access " << page << ": ";
        }

        if (frameSet.find(page) == frameSet.end())
        {
            pageFaults++;
            fault = true;

            while (frameQueue.size() == frameSize)
            {
                int frontPage = frameQueue.front();
                frameQueue.pop();

                if (referenceBit[frontPage])
                {
                    referenceBit[frontPage] = false;
                    frameQueue.push(frontPage);
                }
                else
                {
                    frameSet.erase(frontPage);
                    referenceBit.erase(frontPage);

                    // Update display frames
                    for (int &p : frames)
                    {
                        if (p == frontPage)
                        {
                            p = page;
                            break;
                        }
                    }
                    break;
                }
            }

            if (frameQueue.size() < frameSize)
            {
                frames[queueIndex++] = page;
                if (queueIndex == frameSize)
                    queueIndex = 0;
            }

            frameQueue.push(page);
            frameSet.insert(page);
            referenceBit[page] = false;
        }
        else
        {
            referenceBit[page] = true;
        }

        if (showSteps)
        {
            cout << "[ ";
            for (int p : frames)
            {
                if (p == -1)
                {
                    cout << " -  ";
                }
                else
                {
                    if (p == page && fault)
                        cout << "(" << p << ")";
                    else
                        cout << p;

                    if (referenceBit[p])
                        cout << "*";
                    else
                        cout << " ";

                    cout << " ";
                }
            }
            cout << "]";
            if (fault)
                cout << " (Page Fault)";
            cout << "\n";
        }
    }

    if (showSteps)
    {
        cout << "\nTotal Page Faults: " << pageFaults << "\n";
    }

    return pageFaults;
}

// Main simulation function
void simulatePaging(const vector<int> &pageRef, int frameSize, bool showSteps = false)
{
    cout << "\nVirtual Memory Simulation Results\n";
    cout << "=================================\n";
    cout << "Reference String: ";
    for (int page : pageRef)
        cout << page << " ";
    cout << "\nFrame Size: " << frameSize << "\n\n";

    if (showSteps)
    {
        fifoPageReplacement(pageRef, frameSize, true);
        lruPageReplacement(pageRef, frameSize, true);
        secondChancePageReplacement(pageRef, frameSize, true);
    }

    int fifoFaults = fifoPageReplacement(pageRef, frameSize);
    int lruFaults = lruPageReplacement(pageRef, frameSize);
    int secondChanceFaults = secondChancePageReplacement(pageRef, frameSize);

    cout << "\nAlgorithm\tPage Faults\n";
    cout << "----------------------------\n";
    cout << "FIFO\t\t" << fifoFaults << "\n";
    cout << "LRU\t\t" << lruFaults << "\n";
    cout << "Second Chance\t" << secondChanceFaults << "\n";

    cout << "\nComparison of Page Fault Rates:\n";
    cout << "FIFO               : " << fifoFaults << " faults\n";
    cout << "LRU                : " << lruFaults << "  faults (";
    cout << fixed << setprecision(1) << (float)(fifoFaults - lruFaults) / fifoFaults * 100 << "% better than FIFO)\n";
    cout << "Second Chance      : " << secondChanceFaults << " faults (";
    cout << fixed << setprecision(1) << (float)(fifoFaults - secondChanceFaults) / fifoFaults * 100 << "% better than FIFO)\n";
}

int main()
{
    int n, frameSize;
    bool showSteps;

    cout << "Virtual Memory Simulator\n";
    cout << "========================\n";

    // Input the page reference string
    cout << "Enter the number of pages in the reference string: ";
    cin >> n;

    vector<int> pageRef(n);
    cout << "Enter the page reference string (space separated): ";
    for (int i = 0; i < n; i++)
    {
        cin >> pageRef[i];
    }

    // Input the frame size
    cout << "Enter the number of frames: ";
    cin >> frameSize;

    // Ask if user wants to see step-by-step simulation
    cout << "Show step-by-step simulation? (1 for Yes, 0 for No): ";
    cin >> showSteps;

    // Simulate paging
    simulatePaging(pageRef, frameSize, showSteps);

    return 0;
}
