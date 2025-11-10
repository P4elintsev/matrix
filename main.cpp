#include <matrix.h>
#include <iostream>

int main()
{
    math::Matrix m(3, 3);
    m(0, 0) = 1.;
    m(1, 1) = 1.;
    m(0, 2) = 2.;
    m(2, 2) = 3.;

    math::Matrix m1(3, 3);
    m1(0, 0) = 5.;
    m1(1, 1) = 5.;
    m1(0, 2) = 8.;
    m1(2, 2) = 3.;

    math::Matrix m10(3, 3);

    std::cout << "Enter matrix" << std::endl;
    std::cin >> m10;

    math::Matrix m11(m10);
    for (int i = 0; i < m11.rows(); ++i)
        for (int j = 0; j < m11.cols(); ++j)
            m11(i, j) += 1.;

    std::cout << "Matrix m10: \n"
              << m10 << std::endl
              << "Matrix m11: \n"
              << m11 << std::endl;

    std::cout << "Matrix m is:"
              << std::endl;
    m.print();

    std::cout << std::endl
              << "Matrix m1 is:"
              << std::endl;
    m1.print();

    std::cout << std::endl
              << "Sum of matrices m and m1 is:"
              << std::endl;
    math::Matrix m2 = m + m1;
    m2.print();

    std::cout << std::endl
              << "Subtract of matrices m and m1 is:"
              << std::endl;
    math::Matrix m3 = m - m1;
    m3.print();

    std::cout << std::endl
              << "Multiplication of matrices m and m1 is:"
              << std::endl;
    math::Matrix m4 = m * m1;
    m4.print();

    m += m1;
    std::cout << std::endl
              << "Add m and m1 is: \n"
              << std::endl;
    m.print();

    m -= m1;
    std::cout << std::endl
              << "Sub m and m1 is: \n"
              << std::endl;
    m.print();

    m *= m1;
    std::cout << std::endl
              << "Multiply m and m1 is: \n"
              << std::endl;
    m.print();

    return 0;
}