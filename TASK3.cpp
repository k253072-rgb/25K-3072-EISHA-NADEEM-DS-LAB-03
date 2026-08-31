#include <iostream>
using namespace std;

class Image {
    int nrows;
    int ncols;
    int **data;

public:
    Image() {
        nrows = 0;
        ncols = 0;
        data = NULL;
    }

    Image(int rows, int cols) {
        nrows = rows;
        ncols = cols;
        data = new int*[nrows];
        for (int i = 0; i < nrows; i++) {
            data[i] = new int[ncols];
            for (int j = 0; j < ncols; j++) {
                data[i][j] = 0;
            }
        }
    }

    ~Image() {
        if (data!=NULL) {
            for (int i = 0; i < nrows; i++) {
                delete [] data[i];
            }
            delete [] data;
            data = NULL;
        }
    }

    Image(const Image &other) {
        nrows = other.nrows;
        ncols = other.ncols;
        data = new int*[nrows];
        for (int i = 0; i < nrows; i++) {
            data[i] = new int[ncols];
            for (int j = 0; j < ncols; j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    Image &operator=(const Image &other) {
        if (this == &other) {
            return *this;
        }

        if (data != NULL) {
            for (int i = 0; i < nrows; i++) {
                delete [] data[i];
            }
            delete [] data;
        }

        nrows = other.nrows;
        ncols = other.ncols;

        data = new int*[nrows];
        for (int i = 0; i < nrows; i++) {
            data[i] = new int[ncols];
            for (int j = 0; j < ncols; j++) {
                data[i][j] = other.data[i][j];
            }
        }

        return *this;
    }

    int &operator()(int row, int col) {
        if (row < 0 || row >= nrows || col < 0 || col >= ncols) {
            cout << "Invalid row or column access!" << endl;
            exit(1);
        }
        return data[row][col];
    }

    Image applyKernel() {
        Image result(3, 3);
        int kernel[3][3] = {
            {1, 1, 1},
            {1, 1, 1},
            {1, 1, 1}
        };

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int sum = 0;

                for (int k = 0; k < 3; k++) {
                    for (int l = 0; l < 3; l++) {
                        sum += data[i + k][j + l] * kernel[k][l];
                    }
                }

                result(i, j) = sum;
            }
        }

        return result;
    }

    void display() {
        for (int i = 0; i < nrows; i++) {
            for (int j = 0; j < ncols; j++) {
                cout << data[i][j] << "\t";
            }
            cout << endl;
        }
    }
};

int main() {
    Image img1(5, 5);

	//looping can also be used
	/*for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            img1(i, j) = (i + 1) * (j + 1) * 10;
        }
    }*/
    
	//r1
    img1(0, 0) = 10;
    img1(0, 1) = 20;
    img1(0, 2) = 30;
    img1(0, 3) = 40;
    img1(0, 4) = 50;
	//r2
    img1(1, 0) = 20;
    img1(1, 1) = 40;
    img1(1, 2) = 60;
    img1(1, 3) = 80;
    img1(1, 4) = 100;
	//r3
    img1(2, 0) = 30;
    img1(2, 1) = 60;
    img1(2, 2) = 90;
    img1(2, 3) = 120;
    img1(2, 4) = 150;
	//r4
    img1(3, 0) = 40;
    img1(3, 1) = 80;
    img1(3, 2) = 120;
    img1(3, 3) = 160;
    img1(3, 4) = 200;
	//r5
    img1(4, 0) = 50;
    img1(4, 1) = 100;
    img1(4, 2) = 150;
    img1(4, 3) = 200;
    img1(4, 4) = 250;

    cout << "Original 5x5 Image:" << endl;
    img1.display();

    cout << endl << "\t***Applying 3x3 Kernel***" << endl;
    Image resultImg = img1.applyKernel();

    cout << endl << "Resulting 3x3 Image:" << endl;
    resultImg.display();

    return 0;
}
