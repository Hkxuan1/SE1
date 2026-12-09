/**
 * @file complex.cpp
 * @brief Реализация класса Complex (комплексное число).
 * @details Содержит определения конструкторов, методов и перегруженных
 *          операторов, объявленных в файле complex.h.
 * @author Хэ Кансюань
 * @version 1.0
 * @date 2026-12-10
 */

#include <iostream>
#include <string>
#include <cmath>
#include "complex.h"

using namespace std;

/**
 * @brief Основной конструктор комплексного числа.
 * @details Инициализация выполняется списком инициализации, поэтому поля
 *          сразу получают нужные значения и не переприсваиваются в теле.
 */
Complex::Complex(double aRe, double aIm) : re_(aRe), im_(aIm) {
}

/**
 * @brief Конструктор копирования.
 */
Complex::Complex(const Complex& aRval)
    : re_(aRval.re_), im_(aRval.im_) {
}

/**
 * @brief Деструктор.
 * @details Класс не владеет динамическими ресурсами, поэтому деструктор пуст.
 */
Complex::~Complex() {
}

/**
 * @brief Устанавливает новое значение комплексного числа.
 */
void Complex::set(double aRe, double aIm) {
    re_ = aRe;
    im_ = aIm;
}

/**
 * @brief Приведение комплексного числа к типу double.
 */
Complex::operator double() const {
    return abs();
}

/**
 * @brief Вычисляет модуль комплексного числа.
 */
double Complex::abs() const {
    return sqrt(re_ * re_ + im_ * im_);
}

/**
 * @brief Сложение двух комплексных чисел.
 */
Complex Complex::operator+(const Complex& aRval) const {
    Complex Result;
    Result.re_ = re_ + aRval.re_;
    Result.im_ = im_ + aRval.im_;
    return Result;
}

/**
 * @brief Вычитание комплексных чисел.
 */
Complex Complex::operator-(const Complex& aRval) const {
    Complex Result;
    Result.re_ = re_ - aRval.re_;
    Result.im_ = im_ - aRval.im_;
    return Result;
}

/**
 * @brief Сложение комплексного числа с действительным.
 */
Complex Complex::operator+(const double& aval) const {
    Complex result;
    result.re_ = re_ + aval;
    result.im_ = im_;
    return result;
}

/**
 * @brief Вычитание действительного числа из комплексного.
 */
Complex Complex::operator-(const double& aRval) const {
    Complex Result(*this);
    Result.re_ = re_ - aRval;
    return Result;
}

/**
 * @brief Умножение двух комплексных чисел.
 *         (a*c - b*d) + (a*d + b*c)i.
 */
Complex Complex::operator*(const Complex& aRval) const {
    Complex Result;
    Result.re_ = re_ * aRval.re_ - im_ * aRval.im_;
    Result.im_ = re_ * aRval.im_ + im_ * aRval.re_;
    return Result;
}

/**
 * @brief Умножение комплексного числа на действительное.
 */
Complex Complex::operator*(const double& aRval) const {
    Complex Result;
    Result.re_ = re_ * aRval;
    Result.im_ = im_ * aRval;
    return Result;
}

/**
 * @brief Деление комплексного числа на действительное.
 */
Complex Complex::operator/(const double& aRval) const {
    Complex Result;
    Result.re_ = re_ / aRval;
    Result.im_ = im_ / aRval;
    return Result;
}

/**
 * @brief Составное присваивание сложения с комплексным числом.
 */
Complex& Complex::operator+=(const Complex& arval) {
    re_ += arval.re_;
    im_ += arval.im_;
    return *this;
}

/**
 * @brief Составное присваивание вычитания комплексного числа.
 */
Complex& Complex::operator-=(const Complex& aRval) {
    re_ -= aRval.re_;
    im_ -= aRval.im_;
    return *this;
}

/**
 * @brief Составное присваивание умножения на комплексное число.
 * @details Старое значение действительной части сохраняется во временной
 *          переменной, иначе при вычислении новой мнимой части оно было бы
 *          уже потеряно.
 */
Complex& Complex::operator*=(const Complex& aRval) {
    double tmpRe = re_;
    re_ = re_ * aRval.re_ - im_ * aRval.im_;
    im_ = im_ * aRval.re_ + tmpRe * aRval.im_;
    return *this;
}

/**
 * @brief Составное присваивание сложения с действительным числом.
 */
Complex& Complex::operator+=(const double& aRval) {
    re_ += aRval;
    return *this;
}

/**
 * @brief Составное присваивание вычитания действительного числа.
 */
Complex& Complex::operator-=(const double& aRval) {
    re_ -= aRval;
    return *this;
}

/**
 * @brief Составное присваивание умножения на действительное число.
 */
Complex& Complex::operator*=(const double& aRval) {
    re_ *= aRval;
    im_ *= aRval;
    return *this;
}

/**
 * @brief Составное присваивание деления на действительное число.
 */
Complex& Complex::operator/=(const double& aRval) {
    re_ /= aRval;
    im_ /= aRval;
    return *this;
}

/**
 * @brief Присваивание комплексного числа.
 */
Complex& Complex::operator=(const Complex& aRval) {
    re_ = aRval.re_;
    im_ = aRval.im_;
    return *this;
}

/**
 * @brief Присваивание действительного числа.
 */
Complex& Complex::operator=(const double& aRval) {
    re_ = aRval;
    im_ = 0.0;
    return *this;
}

/**
 * @brief Ввод комплексного числа из потока.
 * @details Сначала читаются действительная и мнимая части, затем
 *          хвостовой символ "i". Для хвоста используется std::string,
 *          поэтому длина ввода не ограничена фиксированным буфером.
 */
istream& operator>>(istream& stream, Complex& a) {
    std::string tmp;
    stream >> a.re_ >> a.im_ >> tmp;
    return stream;
}

/**
 * @brief Вывод комплексного числа в поток.
 * @details Формат "a+bi": для положительной мнимой части знак "+"
 *          добавляется принудительно, для отрицательной он уже есть в числе.
 */
ostream& operator<<(ostream& stream, const Complex& a) {
    stream << a.re_;
    if (!(a.im_ < 0)) {
        stream << '+';
    }
    stream << a.im_ << 'i';
    return stream;
}

/**
 * @brief Сложение действительного числа с комплексным.
 */
Complex operator+(const double& aLval, const Complex& aRval) {
    Complex Result;
    Result.re_ = aLval + aRval.re_;
    Result.im_ = aRval.im_;
    return Result;
}

/**
 * @brief Вычитание комплексного числа из действительного.
 */
Complex operator-(const double& aLval, const Complex& aRval) {
    Complex Result;
    Result.re_ = aLval - aRval.re_;
    Result.im_ = -aRval.im_;
    return Result;
}

/**
 * @brief Умножение действительного числа на комплексное.
 */
Complex operator*(const double& aLval, const Complex& a) {
    Complex r;
    r.re_ = aLval * a.re_;
    r.im_ = aLval * a.im_;
    return r;
}
