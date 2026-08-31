#include <iostream>
#include <string.h>
using namespace std;

class twoDarray {
    int cols;
    int rows;
    int *dynamic_array;

public:
    twoDarray() {
        rows = 0;
        cols = 0;
        dynamic_array = NULL;
    }

    twoDarray(int r, int c) {
        rows = r;
        cols = c;
        int size = rows * cols;
        dynamic_array = new int[size];
    }

    ~twoDarray() {
        delete [] dynamic_array;
        dynamic_array = NULL;
    }

    void insert() {
        int size = rows * cols;
        for (int i = 0; i < size; i++) {
            cout << "Enter value for element " << i << ": ";
            cin >> dynamic_array[i];
        }
    }

    int &operator()(int i, int j) {
        if (i < 0 || i >= rows || j < 0 || j >= cols) { 
            cout << "Array index out of bounds" << endl;
            exit(1);
        }
        long offset = (i * cols) + j;
        return dynamic_array[offset];
    }

    twoDarray(const twoDarray &ob) {
        rows = ob.rows;
        cols = ob.cols;
        int size = rows * cols;
        dynamic_array = new int[size];
        memcpy(dynamic_array, ob.dynamic_array, sizeof(int) * size);
    }

    twoDarray &operator=(const twoDarray &ob1) {
        if (this == &ob1) {
            return *this;
        }

        delete [] dynamic_array;

        rows = ob1.rows;
        cols = ob1.cols;
        int size = rows * cols;
        dynamic_array = new int[size];
        memcpy(dynamic_array, ob1.dynamic_array, sizeof(int) * size);

        return *this;
    }
};

int main() {
    int nr, nc;
    cout << "Enter number of rows and columns: " << endl;
    cin >> nr >> nc;

    twoDarray obj1(nr, nc);
    obj1.insert();

    cout << "--------------------" << endl;

    twoDarray obj2 = obj1;
    twoDarray obj3(2, 2);
    obj3.insert();

    cout << "obj1(1,1): " << obj1(1, 1) << endl;
    cout << "obj3(1,1): " << obj3(1, 1) << endl; 

    return 0;
}
