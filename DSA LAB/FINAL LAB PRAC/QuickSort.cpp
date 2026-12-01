#include <iostream>
using namespace std;

int partitioncount = 0;

class leaderboard
{
public:
    int id;
    int amount;

    leaderboard()
    {
        id = 0;
        amount = 0;
    }

    leaderboard(int id, int amount)
    {
        this->id = id;
        this->amount = amount;
    }
};

void customswap(leaderboard &a, leaderboard &b)
{
    leaderboard temp = a;
    a = b;
    b = temp;
}

int partition(leaderboard *bid, int start, int end)
{
    leaderboard pivot = bid[end];
    int i = start - 1;
    for (int j = start; j < end; j++)
    {
        if (bid[j].amount > pivot.amount ||
            (bid[j].amount == pivot.amount && bid[j].id < pivot.id))
        {
            i++;
            customswap(bid[i], bid[j]);
        }
    }
    customswap(bid[i + 1], bid[end]);
    return i + 1;
}

void quicksort(leaderboard *bids, int start, int end)
{
    if (start < end)
    {
        int pi = partition(bids, start, end);
        quicksort(bids, start, pi - 1);
        quicksort(bids, pi + 1, end);
    }
}

leaderboard quickselect(leaderboard *bids, int start, int end, int k)
{
    partitioncount++;
    int pi = partition(bids, start, end);

    if (pi == k)
        return bids[pi];
    else if (pi > k)
        return quickselect(bids, start, pi - 1, k);
    else
        return quickselect(bids, pi + 1, end, k);
}

int main()
{
    int n;
    cout << "Number of Bidders: ";
    cin >> n;

    leaderboard *bids = new leaderboard[n];
    leaderboard *copy = new leaderboard[n];

    cout << "Bidder ID Amount" << endl;
    for (int i = 0; i < n; i++)
    {
        cin >> bids[i].id >> bids[i].amount;
        copy[i] = bids[i];
    }

    int k;
    cout << "Required Rank: ";
    cin >> k;

    quicksort(bids, 0, n - 1);

    cout << endl << "Auction Leaderboard:" << endl;
    cout << "Rank Bidder ID Amount" << endl;
    for (int i = 0; i < n; i++)
        cout << i + 1 << " " << bids[i].id << " " << bids[i].amount << endl;

    cout << endl;
    cout << "Highest Bid: " << bids[0].amount << endl;
    cout << "Winning Bidder: " << bids[0].id << endl;

    cout << endl;
    if (k < 1 || k > n)
    {
        cout << "Invalid rank" << endl;
    }
    else
    {
        leaderboard res = quickselect(copy, 0, n - 1, k - 1);
        cout << "Quickselect Result:" << endl;
        cout << "Required Rank: " << k << endl;
        cout << "Bidder ID: " << res.id << endl;
        cout << "Bidding Amount: " << res.amount << endl;
        cout << "Partition Operations: " << partitioncount << endl;
    }

    delete[] bids;
    delete[] copy;
    return 0;
}