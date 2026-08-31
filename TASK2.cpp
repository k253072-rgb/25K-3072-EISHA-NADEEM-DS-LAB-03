#include <iostream>
#include <string.h>
using namespace std;

class twoDarray {
    int cols;
    int rows;
    int **dynamic_array;

public:
    twoDarray() {
        rows = 0;
        cols = 0;
        dynamic_array = NULL;
    }

    twoDarray(int r, int c) {
        rows = r;
        cols = c;
        dynamic_array = new int*[rows];
        for (int i = 0; i < rows; i++) {
            dynamic_array[i] = new int[cols];
        }
    }

    ~twoDarray() {
        if (dynamic_array != NULL) {
            for (int i = 0; i < rows; i++) {
                delete [] dynamic_array[i]; // Fixed: Delete row arrays
            }
            delete [] dynamic_array; // Delete row pointers array
            dynamic_array = NULL;
        }
    }

    void insert() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << "Enter value [" << i << "][" << j << "]: ";
                cin >> dynamic_array[i][j];
            }
        }
    }

    void display() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << dynamic_array[i][j] << " ";
            }
            cout << endl;
        }
    }

    int &operator()(int i, int j) {
        if (i < 0 || i >= rows || j < 0 || j >= cols) { // Fixed: j >= cols
            cout << "Array index out of bounds" << endl;
            exit(1);
        }
        return dynamic_array[i][j];
    }

    twoDarray(const twoDarray &ob) {
        rows = ob.rows;
        cols = ob.cols;
        dynamic_array = new int*[rows];
        for (int i = 0; i < rows; i++) {
            dynamic_array[i] = new int[cols];
            for (int j = 0; j < cols; j++) {
                dynamic_array[i][j] = ob.dynamic_array[i][j];
            }
        }
    }

    twoDarray &operator=(const twoDarray &ob) {
        if (this == &ob) {
            return *this;
        }

        if (dynamic_array != NULL) {
            for (int i = 0; i < rows; i++) {
                delete [] dynamic_array[i]; 
            }
            delete [] dynamic_array;
        }

        rows = ob.rows;
        cols = ob.cols;
        dynamic_array = new int*[rows];
        for (int i = 0; i < rows; i++) {
            dynamic_array[i] = new int[cols];
            for (int j = 0; j < cols; j++) {
                dynamic_array[i][j] = ob.dynamic_array[i][j];
            }
        }

        return *this;
    }
};

int main() {
    twoDarray obj1(2, 3);
    cout << "Enter values for obj1: " << endl;
    obj1.insert();
    
    cout << endl << "obj1:" << endl;
    obj1.display();

    twoDarray obj2 = obj1;
    cout << endl << "obj2 after copy constructor:" << endl;
    obj2.display();

    twoDarray obj3(2, 3);
    cout << endl << "Enter values for obj3: " << endl;
    obj3.insert();

    obj3 = obj1;
    cout << endl << "obj3 after copy assignment operator:" << endl;
    obj3.display();

    cout << endl << "obj1(1, 2) before modification: " << obj1(1, 2) << endl;
    obj1(1, 2) = 100;
    cout << "after changing obj1(1, 2) = " << obj1(1, 2) << endl;

    return 0;
}
