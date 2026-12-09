/**
 * @mainpage Библиотека работы с комплексными числами
 *
 * @section intro_sec Введение
 *
 * Данная библиотека реализует класс Complex, предназначенный для хранения
 * и обработки комплексных чисел вида a + bi, где a — действительная часть,
 * b — мнимая часть.
 *
 * @section feat_sec Реализованные возможности
 * - создание числа и его копии, установка значения методом set();
 * - вычисление модуля числа и приведение к типу double;
 * - арифметические операции +, -, * с комплексным числом и с числом double;
 * - операции присваивания и составного присваивания +=, -=, *=, /=;
 * - ввод и вывод в поток в формате "a+bi".
 *
 * @section build_sec Сборка
 * @code
 * g++ -std=c++17 -Wall -Wextra complex.cpp testcmp.cpp -o app
 * @endcode
 *
 * @author Хэ Кансюань
 * @date 2026-12-10
 */

/**
 * @file complex.h
 * @brief Заголовочный файл класса Complex (комплексное число).
 * @details Содержит объявление класса Complex и объявления дружественных
 *          операторов ввода-вывода и операторов с участием типа double.
 * @author Хэ Кансюань
 * @version 1.0
 * @date 2026-12-10
 */

#ifndef COMPLEX_H_
#define COMPLEX_H_

#include <iostream>

/**
 * @brief Класс комплексного числа вида a + bi.
 * @details Класс хранит действительную и мнимую части в закрытых полях
 *          re_ и im_, предоставляет конструкторы, метод установки значения,
 *          вычисление модуля и полный набор арифметических операторов.
 *          Все методы, не изменяющие состояние объекта, объявлены как const.
 */
class Complex {
    double re_;  ///< Действительная часть комплексного числа.
    double im_;  ///< Мнимая часть комплексного числа.

public:
    /**
     * @brief Основной конструктор комплексного числа.
     * @param aRe Действительная часть (по умолчанию 0).
     * @param aIm Мнимая часть (по умолчанию 0).
     */
    explicit Complex(double aRe = 0, double aIm = 0);

    /**
     * @brief Конструктор копирования.
     * @param aRval Копируемое комплексное число.
     */
    Complex(const Complex& aRval);

    /// @brief Деструктор. Ресурсов класс не захватывает.
    ~Complex();

    /**
     * @brief Устанавливает новое значение комплексного числа.
     * @param aRe Новое значение действительной части.
     * @param aIm Новое значение мнимой части (по умолчанию 0).
     */
    void set(double aRe, double aIm = 0);

    /**
     * @brief Приведение комплексного числа к типу double.
     * @return Модуль комплексного числа.
     */
    explicit operator double() const;

    /**
     * @brief Вычисляет модуль комплексного числа.
     * @return Значение sqrt(re_*re_ + im_*im_).
     */
    double abs() const;

    /**
     * @brief Читает комплексное число из входного потока.
     * @param stream Входной поток.
     * @param a Приёмник результата.
     * @return Ссылка на входной поток для организации цепочки вызовов.
     * @note Формат ввода: действительная часть, мнимая часть и
     *       произвольный хвостовой символ (например, "i").
     */
    friend std::istream& operator>>(std::istream& stream, Complex& a);

    /**
     * @brief Выводит комплексное число в выходной поток.
     * @param stream Выходной поток.
     * @param a Выводимое значение.
     * @return Ссылка на выходной поток.
     * @note Формат вывода: "a+bi", знак мнимой части выводится явно.
     */
    friend std::ostream& operator<<(std::ostream& stream, const Complex& a);

    /// @brief Сложение комплексного числа с комплексным.
    /// @param aRval Второе слагаемое.
    /// @return Новое комплексное число — сумма.
    Complex operator+(const Complex&) const;

    /// @brief Вычитание комплексного числа из комплексного.
    /// @param aRval Вычитаемое.
    /// @return Новое комплексное число — разность.
    Complex operator-(const Complex&) const;

    /// @brief Сложение с действительным числом.
    /// @param aval Действительное слагаемое.
    /// @return Новое комплексное число — сумма.
    Complex operator+(const double&) const;

    /// @brief Сложение действительного числа с комплексным.
    /// @param aLval Действительное слагаемое.
    /// @param aRval Комплексное слагаемое.
    /// @return Новое комплексное число — сумма.
    friend Complex operator+(const double&, const Complex&);

    /// @brief Вычитание действительного числа из комплексного.
    /// @param aRval Вычитаемое действительное число.
    /// @return Новое комплексное число — разность.
    Complex operator-(const double&) const;

    /// @brief Вычитание комплексного числа из действительного.
    /// @param aLval Действительное уменьшаемое.
    /// @param aRval Комплексное вычитаемое.
    /// @return Новое комплексное число — разность.
    friend Complex operator-(const double&, const Complex&);

    /// @brief Умножение двух комплексных чисел.
    /// @param aRval Второй множитель.
    /// @return Новое комплексное число — произведение.
    Complex operator*(const Complex&) const;

    /// @brief Умножение комплексного числа на действительное.
    /// @param aRval Действительный множитель.
    /// @return Новое комплексное число — произведение.
    Complex operator*(const double&) const;

    /// @brief Умножение действительного числа на комплексное.
    /// @param aLval Действительный множитель.
    /// @param a Комплексный множитель.
    /// @return Новое комплексное число — произведение.
    friend Complex operator*(const double&, const Complex&);

    /// @brief Деление комплексного числа на действительное.
    /// @param aRval Делитель; не должен быть равен нулю.
    /// @return Новое комплексное число — частное.
    Complex operator/(const double&) const;

    /// @brief Составное присваивание сложения с комплексным числом.
    Complex& operator+=(const Complex&);

    /// @brief Составное присваивание вычитания комплексного числа.
    Complex& operator-=(const Complex&);

    /// @brief Составное присваивание умножения на комплексное число.
    Complex& operator*=(const Complex&);

    /// @brief Составное присваивание сложения с действительным числом.
    Complex& operator+=(const double&);

    /// @brief Составное присваивание вычитания действительного числа.
    Complex& operator-=(const double&);

    /// @brief Составное присваивание умножения на действительное число.
    Complex& operator*=(const double&);

    /// @brief Составное присваивание деления на действительное число.
    Complex& operator/=(const double&);

    /// @brief Присваивание комплексного числа.
    Complex& operator=(const Complex&);

    /**
     * @brief Присваивание действительного числа.
     * @param aRval Значение действительной части; мнимая часть обнуляется.
     */
    Complex& operator=(const double&);
};

#endif  // COMPLEX_H_
