/*
  EECS — Matrix OOP Assignment (Fixed)
  Author: Bradley Buah-Kwofie (KUID 3198230)

  Highlights:
    • Custom Matrix class (private data, unique_ptr<int[]> storage)
    • Rule of Five implemented (deep copy + moves) so pass-by-value works
    • Read two N×N matrices from file
    • Pretty printing (aligned columns)
    • operator+ (add) and operator* (multiply)
    • Main/secondary diagonal sums
    • swap_rows / swap_cols / update_cell — all PASS BY VALUE (original unchanged)
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>
#include <algorithm>  // for std::copy
#include <utility>    // for std::pair, std::make_pair

class Matrix {
private:
    std::size_t n_{0};                 // size (N×N)
    std::unique_ptr<int[]> data_{nullptr};

    static std::size_t idx(std::size_t r, std::size_t c, std::size_t n) {
        return r * n + c;
    }

public:
    // ----- ctors / dtor -----
    Matrix() = default;
    explicit Matrix(std::size_t n) : n_(n), data_(n ? std::make_unique<int[]>(n*n) : nullptr) {
        if (data_) std::fill(data_.get(), data_.get() + n_*n_, 0);
    }
    ~Matrix() = default;

    // ----- Rule of Five (deep copy + moves) -----
    Matrix(const Matrix& other) : n_(other.n_), data_(other.n_ ? std::make_unique<int[]>(other.n_*other.n_) : nullptr) {
        if (data_) std::copy(other.data_.get(), other.data_.get() + n_*n_, data_.get());
    }

    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            n_ = other.n_;
            if (n_) {
                data_ = std::make_unique<int[]>(n_*n_);
                std::copy(other.data_.get(), other.data_.get() + n_*n_, data_.get());
            } else {
                data_.reset();
            }
        }
        return *this;
    }

    Matrix(Matrix&& other) noexcept : n_(other.n_), data_(std::move(other.data_)) {
        other.n_ = 0;
    }

    Matrix& operator=(Matrix&& other) noexcept {
        if (this != &other) {
            n_ = other.n_;
            data_ = std::move(other.data_);
            other.n_ = 0;
        }
        return *this;
    }

    // ----- size -----
    std::size_t size() const { return n_; }

    // ----- element access -----
    int at(std::size_t r, std::size_t c) const {
        if (r >= n_ || c >= n_) throw std::out_of_range("Matrix::at() const OOB");
        return data_[idx(r,c,n_)];
    }
    int& at(std::size_t r, std::size_t c) {
        if (r >= n_ || c >= n_) throw std::out_of_range("Matrix::at() OOB");
        return data_[idx(r,c,n_)];
    }

    // ----- printing -----
    void print(std::ostream& os = std::cout, int width = 4) const {
        for (std::size_t r = 0; r < n_; ++r) {
            for (std::size_t c = 0; c < n_; ++c) {
                os << std::setw(width) << at(r,c);
                if (c + 1 < n_) os << ' ';
            }
            os << '\n';
        }
    }

    // ----- operator+ (matrix addition) -----
    Matrix operator+(const Matrix& other) const {
        if (n_ != other.n_) throw std::invalid_argument("Add: size mismatch");
        Matrix out(n_);
        for (std::size_t i = 0; i < n_*n_; ++i)
            out.data_[i] = this->data_[i] + other.data_[i];
        return out;
    }

    // ----- operator* (matrix multiplication) -----
    Matrix operator*(const Matrix& other) const {
        if (n_ != other.n_) throw std::invalid_argument("Multiply: size mismatch");
        Matrix out(n_);
        for (std::size_t r = 0; r < n_; ++r) {
            for (std::size_t c = 0; c < n_; ++c) {
                long long acc = 0;
                for (std::size_t k = 0; k < n_; ++k) {
                    acc += static_cast<long long>(at(r,k)) * other.at(k,c);
                }
                out.at(r,c) = static_cast<int>(acc);
            }
        }
        return out;
    }

    // ----- diagonal sums -----
    long long mainDiagSum() const {
        long long s = 0;
        for (std::size_t i = 0; i < n_; ++i) s += at(i,i);
        return s;
    }
    long long secondaryDiagSum() const {
        long long s = 0;
        for (std::size_t i = 0; i < n_; ++i) s += at(i, n_ - 1 - i);
        return s;
    }

    // ----- file reading for two matrices -----
    static std::pair<Matrix, Matrix> readTwoFromFile(const std::string& filename) {
        std::ifstream fin(filename);
        if (!fin) throw std::runtime_error("Cannot open file: " + filename);

        std::size_t N;
        if (!(fin >> N) || N == 0) throw std::runtime_error("Invalid N in file");

        Matrix A(N), B(N);
        for (std::size_t r = 0; r < N; ++r)
            for (std::size_t c = 0; c < N; ++c)
                fin >> A.at(r,c);

        for (std::size_t r = 0; r < N; ++r)
            for (std::size_t c = 0; c < N; ++c)
                fin >> B.at(r,c);

        // return using pair ctor / moves
        return std::pair<Matrix, Matrix>(std::move(A), std::move(B));
    }
};

/* -------- free helpers that PASS Matrix BY VALUE (original unchanged) -------- */

Matrix swap_rows(Matrix m, std::size_t r1 = 0, std::size_t r2 = 1) {
    std::size_t N = m.size();
    if (r1 >= N || r2 >= N || r1 == r2) return m;
    for (std::size_t c = 0; c < N; ++c) {
        std::swap(m.at(r1,c), m.at(r2,c));
    }
    return m;
}

Matrix swap_cols(Matrix m, std::size_t c1 = 0, std::size_t c2 = 1) {
    std::size_t N = m.size();
    if (c1 >= N || c2 >= N || c1 == c2) return m;
    for (std::size_t r = 0; r < N; ++r) {
        std::swap(m.at(r,c1), m.at(r,c2));
    }
    return m;
}

Matrix update_cell(Matrix m, std::size_t r = 0, std::size_t c = 0, int value = 100) {
    if (r < m.size() && c < m.size()) {
        m.at(r,c) = value;
    }
    return m;
}

/* ---------------------------------- driver ---------------------------------- */

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string filename;
    std::cout << "Enter input file name: ";
    std::getline(std::cin, filename);
    if (filename.empty()) std::getline(std::cin, filename);

    try {
        auto pairAB = Matrix::readTwoFromFile(filename);
        Matrix A = pairAB.first;
        Matrix B = pairAB.second;

        std::cout << "\nMatrix A:\n";
        A.print();

        std::cout << "\nMatrix B:\n";
        B.print();

        // Addition
        Matrix C = A + B;
        std::cout << "\nA + B:\n";
        C.print();

        // Multiplication
        Matrix D = A * B;
        std::cout << "\nA * B:\n";
        D.print();

        // Diagonal sums
        std::cout << "\nDiagonal sums of A:\n";
        std::cout << "  Main diagonal sum: " << A.mainDiagSum() << "\n";
        std::cout << "  Secondary diagonal sum: " << A.secondaryDiagSum() << "\n";

        // Swaps and update (by value)
        std::cout << "\nSwap rows 0 and 1 of A (original A unchanged):\n";
        Matrix A_rows_swapped = swap_rows(A, 0, 1);
        A_rows_swapped.print();

        std::cout << "\nSwap cols 0 and 1 of A (original A unchanged):\n";
        Matrix A_cols_swapped = swap_cols(A, 0, 1);
        A_cols_swapped.print();

        std::cout << "\nUpdate A at (2, 3) to 999 (original A unchanged):\n";
        Matrix A_updated = update_cell(A, 2, 3, 999);
        A_updated.print();

        std::cout << "\nOriginal A (unchanged):\n";
        A.print();

    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
