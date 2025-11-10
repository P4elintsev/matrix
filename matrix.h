#pragma once

#include <vector>
#include <iostream>

namespace math
{
    typedef double real;

    class Matrix
    {
    protected:
        int cols_;
        int rows_;
        std::vector<real> mvec_;

    public:
        Matrix() {};

        Matrix(int rows, int cols) : cols_(cols), rows_(rows), mvec_(std::vector<real>(rows * cols)) {};

        ~Matrix() {};

        int rows() const;
        int cols() const;
        void getVec(std::vector<real> &mvec) const;

        real &operator()(int row, int col);

        real operator()(int row, int col) const;

        void print();

        friend Matrix operator+(const Matrix &A, const Matrix &B);

        friend Matrix operator-(const Matrix &A, const Matrix &B);

        friend Matrix operator*(const Matrix &A, const Matrix &B);

        Matrix &operator+=(const Matrix &M);

        Matrix &operator-=(const Matrix &M);

        Matrix &operator*=(const Matrix &M);

        friend std::ostream &operator<<(std::ostream &out, const Matrix &matrix);

        friend std::istream &operator>>(std::istream &in, Matrix &matrix);
    };

    // std::ostream &operator<<(std::ostream &out, const Matrix &matrix);
    

}