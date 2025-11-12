#include <iostream> //  for cout, cin
#include <fstream> // for ifstream
#include <iomanip> // for setw
using namespace std; // remove std:: prefix

class Matrix { // Square matrix class
private:// Private members
    int **data;// 2D array for matrix data
    int n;// Size of the matrix

public:// Public members
    Matrix(int size = 0) : n(size) {// Constructor
        if (n > 0) {// If size > 0
            data = new int*[n];// Allocate memory for rows
            for (int i = 0; i < n; i++)//  For each row
                data[i] = new int[n];// Allocate memory for columns
        } else data = nullptr; //n is 0
    }

    Matrix(const Matrix &m) : n(m.n) { // Copy constructor
        if (n > 0) { // If size > 0
            data = new int*[n]; // Allocate memory for rows
            for (int i = 0; i < n; i++) { // For each row
                data[i] = new int[n]; // Allocate memory for columns
                for (int j = 0; j < n; j++) // Copy data
                    data[i][j] = m.data[i][j]; // from m
            }
        } else data = nullptr; // n is 0
    }

    Matrix& operator=(const Matrix &m) { // Assignment operator
        if (this == &m) return *this; // Self check
        for (int i = 0; i < n; i++) delete[] data[i]; // Free old memory
        delete[] data; // Free row pointers
        n = m.n; // Update size
        if (n > 0) { // If size > 0
            data = new int*[n]; // Allocate memory for rows
            for (int i = 0; i < n; i++) {// For each row
                data[i] = new int[n];// Allocate memory for columns
                for (int j = 0; j < n; j++)// Copy data
                    data[i][j] = m.data[i][j];// from m
            }
        } else data = nullptr;// n is 0

        return *this;// Return current object
    }
    ~Matrix() {// Destructor
        for (int i = 0; i < n; i++) delete[] data[i];// Free each row
        delete[] data;// Free row pointers
    }

    void read(ifstream &fin) { // Read matrix from file
        for (int i = 0; i < n; i++) // For each row
            for (int j = 0; j < n; j++)// For each column
                fin >> data[i][j];// Read value
    }

    void print() const {// Print matrix
        for (int i = 0; i < n; i++) {// For each row    
            for (int j = 0; j < n; j++)// For each column
                cout << setw(4) << data[i][j];// Print value
            cout << "\n";/// New line
        }
        cout << endl;// Extra new line
    }

    Matrix operator+(const Matrix &m) const {// Addition operator
        Matrix res(n);// Create result matrix
        for (int i = 0; i < n; i++)// For each row
            for (int j = 0; j < n; j++)// For each column
                res.data[i][j] = data[i][j] + m.data[i][j];// Add elements
        return res;// Return result
    }

    Matrix operator*(const Matrix &m) const {// Multiplication operator
        Matrix res(n);// Create result matrix
        for (int i = 0; i < n; i++)// For each row
            for (int j = 0; j < n; j++) {// For each column
                res.data[i][j] = 0;// Initialize to 0
                for (int k = 0; k < n; k++)// For each element in product
                    res.data[i][j] += data[i][k] * m.data[k][j];// Multiply and add
            }
        return res;// Return result
    }

    void diagonal_sum() const {// Calculate diagonal sums
        int mainD = 0, secD = 0;// Initialize diagonal sums
        for (int i = 0; i < n; i++) {// For each row
            mainD += data[i][i];// Add main diagonal element
            secD += data[i][n - i - 1];// Add secondary diagonal element
        }
        cout << "Main diagonal sum: " << mainD << "\nSecondary diagonal sum: " << secD << "\n";// Print results
    }

    void swap_rows(int r1 = 0, int r2 = 1) const {// Swap two rows
        Matrix copy = *this;// Create copy of matrix
        if (r1 >= 0 && r2 >= 0 && r1 < n && r2 < n) {// Validate indices
            for (int j = 0; j < n; j++)// For each column
                swap(copy.data[r1][j], copy.data[r2][j]);// Swap elements
        }
        cout << "\nAfter swapping rows " << r1 << " and " << r2 << ":\n";// Print message
        copy.print();// Print swapped matrix
    }

    void swap_cols(int c1 = 0, int c2 = 1) const {// Swap two columns
        Matrix copy = *this;// Create copy of matrix
        if (c1 >= 0 && c2 >= 0 && c1 < n && c2 < n) {// Validate indices
            for (int i = 0; i < n; i++)// For each row
                swap(copy.data[i][c1], copy.data[i][c2]);// Swap elements
        }
        cout << "\nAfter swapping columns " << c1 << " and " << c2 << ":\n";// Print message
        copy.print();// Print swapped matrix
    }

    void update_value(int r = 0, int c = 0, int val = 100) {// Update a matrix element
        if (r >= 0 && c >= 0 && r < n && c < n) data[r][c] = val;// Validate and update if valid
        cout << "\nAfter update (" << r << "," << c << ") = " << val << ":\n";// Print message
        print();// Print updated matrix
    }
};

int main() {// Main function
    string filename;// Filename variable
    cout << "Enter input file name: ";// Prompt user
    cin >> filename;// Read filename

    ifstream fin(filename);// Open file
    if (!fin) { cout << "File not found!\n"; return 1; }// Check if file opened successfully

    int n;// Matrix size
    fin >> n;// Read matrix size
    Matrix A(n), B(n);// Create two matrices
    A.read(fin); B.read(fin);// Read matrix data

    cout << "\nMatrix A:\n"; A.print();// Print Matrix A
    cout << "Matrix B:\n"; B.print();// Print Matrix B

    cout << "A + B:\n"; (A + B).print();// Print sum
    cout << "A * B:\n"; (A * B).print();// Print product

    A.diagonal_sum();// Calculate diagonal sums

    int r1 = 0, r2 = 1, c1 = 0, c2 = 1;// Initialize swap indices
    cout << "Enter two row indices to swap: ";// Prompt user
    if (!(cin >> r1 >> r2)) { cin.clear(); cin.ignore(1000,'\n'); r1 = 0; r2 = 1; }// Read and validate

    cout << "Enter two column indices to swap: ";// Prompt user
    if (!(cin >> c1 >> c2)) { cin.clear(); cin.ignore(1000,'\n'); c1 = 0; c2 = 1; }// Read and validate

    A.swap_rows(r1, r2);// Swap rows
    A.swap_cols(c1, c2);// Swap columns

    int row = 0, col = 0, val = 100;// Initialize update variables
    cout << "Enter row, column, and value to update: ";// Prompt user
    if (!(cin >> row >> col >> val)) { cin.clear(); cin.ignore(1000,'\n'); row=0; col=0; val=100; }// Read and validate

    A.update_value(row, col, val);// Update matrix element

    return 0;// End program
}


