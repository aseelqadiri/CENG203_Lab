#include "HashTableChaining.h"
#include "HashFunctions.h"
#include <iostream>
#include <iomanip>
using namespace std;

HashTableChaining::HashTableChaining(int tableSize)
{
    table.resize(tableSize);        // tableSize empty chains
    count = 0;
}

// ============================ Q2 ============================
static int homeSlot(int key, int tableSize)
{
    int slot = key % tableSize;     // C++ truncates toward zero
    return slot < 0 ? slot + tableSize : slot;
}

bool HashTableChaining::insert(int key)
{
    if (key < 0 || search(key))     // no negative keys, no duplicates
        return false;
    int slot = homeSlot(key, size());
    table[slot].push_back(key);     // append to the END of the chain
    count++;
    return true;
}

bool HashTableChaining::search(int key) const
{
    if (key < 0)
        return false;
    // Only the chain of the home slot can hold this key.
    for (int k : table[homeSlot(key, size())])
        if (k == key)
            return true;
    return false;
}

int HashTableChaining::longestChain() const
{
    int longest = 0;
    for (const auto& chain : table)
        if ((int)chain.size() > longest)
            longest = (int)chain.size();
    return longest;
}

// ============================ Q7 ============================
bool HashTableChaining::remove(int key)
{
    if (!search(key))               // not in the table
        return false;
    table[homeSlot(key, size())].remove(key);
    count--;
    return true;
}

// ============================ given ============================
int HashTableChaining::size() const
{
    return (int)table.size();
}

int HashTableChaining::keyCount() const
{
    return count;
}

double HashTableChaining::loadFactor() const
{
    return (double)count / size();  // (double): no integer division
}

void HashTableChaining::printTable() const
{
    for (int i = 0; i < size(); i++) {
        cout << setw(4) << i << ":";
        bool first = true;
        for (int k : table[i]) {
            cout << (first ? " " : " -> ") << k;
            first = false;
        }
        cout << endl;
    }
}
