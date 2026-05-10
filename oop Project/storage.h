#ifndef STORAGE_H
#define STORAGE_H

#include <iostream>
using namespace std;

template <class T>
class Storage {
private:
    T data[100];
    int count;

public:
    Storage() {
        count = 0;
    }

    void add(T item) {
        if (count < 100) {
            data[count] = item;
            count++;
        }
        else {
            cout << "Storage is full." << endl;
        }
    }

    T& get(int index) {
        return data[index];
    }

    int getCount() {
        return count;
    }

    void displayAll() {
        for (int i = 0; i < count; i++) {
            data[i].display();
        }
    }
};

#endif
