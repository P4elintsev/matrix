#include <matrix.h>
#include <iostream>
#include <cmath>

using namespace math;

real &Matrix::operator()(int row, int col)
{
    if (row >= this->rows_)
    {
        std::cerr << "Matrix: row number out of bounds" << std::endl;
        // return 0;
    }
    if (col >= this->cols_)
    {
        std::cerr << "Matrix: col number out of bounds" << std::endl;
        // return 0;
    }

    int pos{0};

    pos = cols_ * row + col;

    return this->mvec_.at(pos);
}

real Matrix::operator()(int row, int col) const
{
    if (row >= this->rows_)
    {
        std::cerr << "Matrix: row number out of bounds" << std::endl;
        // return 0;
    }
    if (col >= this->cols_)
    {
        std::cerr << "Matrix: col number out of bounds" << std::endl;
        // return 0;
    }

    int pos{0};

    pos = cols_ * row + col;

    return this->mvec_.at(pos);
}

void Matrix::print()
{
    for (int i = 0; i < this->rows_; ++i)
    {
        for (int j = 0; j < this->cols_; ++j)
        {
            std::cout << this->mvec_.at(cols_ * i + j) << " ";
        }
        std::cout << std::endl;
    }
}

Matrix math::operator+(const Matrix &A, const Matrix &B)
{
    if ((A.cols_ != B.cols_) || (A.rows_ != B.rows_))
    {
        std::cerr << "Matrix: Matrices can't be added!" << std::endl;
        return Matrix(0, 0);
    }

    Matrix M(A.cols_, A.rows_);

    for (int i = 0; i < M.mvec_.size(); ++i)
    {
        M.mvec_.at(i) = A.mvec_.at(i) + B.mvec_.at(i);
    }

    return M;
}

Matrix math::operator-(const Matrix &A, const Matrix &B)
{
    if ((A.cols_ != B.cols_) || (A.rows_ != B.rows_))
    {
        std::cerr << "Matrix: Matrices can't be subtracted!" << std::endl;
        return Matrix(0, 0);
    }

    Matrix M(A.cols_, A.rows_);

    for (int i = 0; i < M.mvec_.size(); ++i)
    {
        M.mvec_.at(i) = A.mvec_.at(i) - B.mvec_.at(i);
    }

    return M;
}

Matrix math::operator*(const Matrix &A, const Matrix &B)
{
    if (A.cols_ != B.rows_)
    {
        std::cerr << "Matrix: Matrices can't be multiplied!" << std::endl;
        return Matrix(0, 0);
    }

    Matrix M(A.rows_, B.cols_);

    for (int pos = 0; pos < M.mvec_.size(); ++pos)
    {
        int row = (int)std::floor(pos / M.cols_);
        int col = pos - row * M.cols_;

        for (int k = 0; k < A.cols_; ++k)
        {
            M.mvec_.at(pos) += A(row, k) * B(k, col);
        }
    }

    return M;
}

Matrix &Matrix::operator+=(const Matrix &M)
{
    if ((this->cols_ != M.cols_) || (this->rows_ != M.rows_))
    {
        throw std::invalid_argument("Matrix sizes do not match.");
    }

    for (size_t i = 0; i < this->mvec_.size(); ++i)
    {
        this->mvec_.at(i) += M.mvec_.at(i);
    }
    return *this;
}

Matrix &math::Matrix::operator-=(const Matrix &M)
{
    if ((this->cols_ != M.cols_) || (this->rows_ != M.rows_))
    {
        throw std::invalid_argument("Matrix sizes do not match.");
    }

    for (size_t i = 0; i < this->mvec_.size(); ++i)
    {
        this->mvec_.at(i) -= M.mvec_.at(i);
    }
    return *this;
}

Matrix &math::Matrix::operator*=(const Matrix &M)
{
    if ((this->cols_ != M.cols_) || (this->rows_ != M.rows_))
    {
        throw std::invalid_argument("Matrix sizes do not match.");
    }

    for (size_t i = 0; i < this->mvec_.size(); ++i)
    {
        this->mvec_.at(i) *= M.mvec_.at(i);
    }
    return *this;
}

int math::Matrix::cols() const
{
    return this->cols_;
}

int math::Matrix::rows() const
{
    return this->rows_;
}

void math::Matrix::getVec(std::vector<real> &mvec) const
{
    mvec = this->mvec_;
}

namespace math
{
std::ostream &operator<<(std::ostream &out, const Matrix &matrix)
{
    for (int i = 0; i < matrix.rows(); ++i)
    {
        for (int j = 0; j < matrix.cols(); ++j)
        {
            out << matrix.mvec_.at(matrix.cols() * i + j) << " ";
        }
        out << std::endl;
    }

    // for (int i = 0; i < this->rows_; ++i)
    // {
    //     for (int j = 0; j < this->cols_; ++j)
    //     {
    //         out << this->mvec_.at(cols_ * i + j) << " ";
    //     }
    //     out << std::endl;
    // }

    return out;
}


std::istream &operator>>(std::istream &in, Matrix &matrix)
{
    for (size_t i = 0; i < matrix.rows(); ++i)
    {
        for (size_t j = 0; j < matrix.cols(); ++j)
        {
            in >> matrix(i, j);
        }
    }

    return in;
}
}
