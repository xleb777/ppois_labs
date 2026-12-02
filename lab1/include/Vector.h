#ifndef LAB1_VECTOR_H
#define LAB1_VECTOR_H

#include <iosfwd>

/**
 * @brief Геометрический вектор в трёхмерном пространстве.
 *
 * Объект задаётся координатами начальной и конечной точек. Арифметические
 * операции работают с направляющими компонентами (конец минус начало),
 * а их результаты имеют начало в координатах (0, 0, 0).
 * Операции сравнения порядка сопоставляют длины векторов.
 */
class Vector {
public:
    /** @brief Создаёт нулевой вектор. */
    Vector() noexcept;

    /** @brief Создаёт вектор по координатам начала и конца. */
    Vector(double x1, double y1, double z1,
           double x2, double y2, double z2) noexcept;

    /** @brief Конструктор копирования. */
    Vector(const Vector&) = default;

    /** @brief Оператор присваивания копированием. */
    Vector& operator=(const Vector&) = default;

    /** @brief Деструктор. Ресурсы класса управляются автоматически. */
    ~Vector() = default;

    /** @name Координаты начальной точки */
    ///@{
    /** @brief Возвращает координату X начальной точки. */
    double getX1() const noexcept;
    /** @brief Возвращает координату Y начальной точки. */
    double getY1() const noexcept;
    /** @brief Возвращает координату Z начальной точки. */
    double getZ1() const noexcept;
    ///@}

    /** @name Координаты конечной точки */
    ///@{
    /** @brief Возвращает координату X конечной точки. */
    double getX2() const noexcept;
    /** @brief Возвращает координату Y конечной точки. */
    double getY2() const noexcept;
    /** @brief Возвращает координату Z конечной точки. */
    double getZ2() const noexcept;
    ///@}

    /** @name Изменение координат */
    ///@{
    /** @brief Изменяет координату X начальной точки. */
    void setX1(double value) noexcept;
    /** @brief Изменяет координату Y начальной точки. */
    void setY1(double value) noexcept;
    /** @brief Изменяет координату Z начальной точки. */
    void setZ1(double value) noexcept;
    /** @brief Изменяет координату X конечной точки. */
    void setX2(double value) noexcept;
    /** @brief Изменяет координату Y конечной точки. */
    void setY2(double value) noexcept;
    /** @brief Изменяет координату Z конечной точки. */
    void setZ2(double value) noexcept;
    ///@}

    /** @brief Возвращает длину вектора. */
    double length() const noexcept;

    /** @brief Сравнивает направляющие компоненты с допуском точности. */
    bool operator==(const Vector& other) const noexcept;
    bool operator!=(const Vector& other) const noexcept;

    /** @brief Сравнивает векторы по длине. */
    bool operator<(const Vector& other) const noexcept;
    bool operator<=(const Vector& other) const noexcept;
    bool operator>(const Vector& other) const noexcept;
    bool operator>=(const Vector& other) const noexcept;

    /** @brief Возвращает сумму направляющих компонентов двух векторов. */
    Vector operator+(const Vector& other) const noexcept;
    /** @brief Прибавляет направляющие компоненты другого вектора. */
    Vector& operator+=(const Vector& other) noexcept;
    /** @brief Возвращает разность направляющих компонентов векторов. */
    Vector operator-(const Vector& other) const noexcept;
    /** @brief Вычитает направляющие компоненты другого вектора. */
    Vector& operator-=(const Vector& other) noexcept;

    /** @brief Вычисляет векторное произведение. */
    Vector operator*(const Vector& other) const noexcept;
    /** @brief Присваивает векторное произведение. */
    Vector& operator*=(const Vector& other) noexcept;

    /** @brief Умножает направляющие компоненты на скаляр. */
    Vector operator*(double scalar) const noexcept;
    /** @brief Умножает вектор на скаляр с присваиванием. */
    Vector& operator*=(double scalar) noexcept;
    /** @brief Делит направляющие компоненты на ненулевой скаляр. */
    Vector operator/(double scalar) const;
    /** @brief Делит вектор на скаляр с присваиванием. */
    Vector& operator/=(double scalar);

    /** @brief Возвращает косинус угла между векторами. */
    double operator^(const Vector& other) const;

    /** @brief Умножает вектор на скаляр слева. */
    friend Vector operator*(double scalar, const Vector& vector) noexcept;
    /** @brief Записывает начальную и конечную точки в поток. */
    friend std::ostream& operator<<(std::ostream& out, const Vector& vector);
    /** @brief Читает шесть координат из потока. */
    friend std::istream& operator>>(std::istream& in, Vector& vector);

private:
    double x1_;
    double y1_;
    double z1_;
    double x2_;
    double y2_;
    double z2_;

    double dx() const noexcept;
    double dy() const noexcept;
    double dz() const noexcept;
    static Vector fromComponents(double x, double y, double z) noexcept;
};

#endif // LAB1_VECTOR_H
