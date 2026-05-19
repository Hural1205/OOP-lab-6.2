#include "Array.h"
#include <iostream>
#include <stdexcept>
#include <exception>
#include <math.h>
#include <time.h>
using namespace std;

// ─── Конструктори ───────────────────────────────────────────────────────────

Array::Array(const Array::size_type n)
{
    First = 0;
    Count = size_array = n;
    data = new value_type[size_array];
    for (UINT i = 0; i < size_array; i++)
        data[i] = 0;
}

Array::Array(const iterator first, const iterator last)
throw(bad_alloc, invalid_argument)
{
    First = 0;
    if (first <= last)
    {
        Count = size_array = (last - first) + 1;
        data = new value_type[size_array];
        for (UINT i = 0; i < size_array; ++i)
            data[i] = 0;
    }
    else
        throw invalid_argument("!!!");
}

Array::Array(const size_type first, const size_type last)
throw(bad_alloc, invalid_argument)
{
    if (first <= last)
    {
        First = first;
        Count = size_array = (last - first) + 1;
        data = new value_type[size_array];
        for (UINT i = 0; i < size_array; ++i)
            data[i] = 0;
    }
    else
        throw invalid_argument("!!!");
}

Array::Array(const Array& t) throw(bad_alloc)
    : size_array(t.size_array),
    Count(t.Count),
    First(t.First),
    data(new value_type[t.size_array])
{
    for (UINT i = 0; i < size_array; ++i)
        data[i] = t.data[i];
}

Array::~Array()
{
    delete[] data;
    data = 0;
}

// ─── Присвоєння ─────────────────────────────────────────────────────────────

Array& Array::operator=(const Array& rhs)
{
    if (this != &rhs)
    {
        size_array = rhs.size_array;
        Count = rhs.Count;
        First = rhs.First;
        value_type* new_data = new value_type[size_array];
        for (UINT i = 0; i < size_array; ++i)
            new_data[i] = rhs.data[i];
        delete[] data;
        data = new_data;
    }
    return *this;
}

// ─── Індексування ───────────────────────────────────────────────────────────

Array::reference Array::operator[](UINT index) throw(out_of_range)
{
    if (index < size_array)
        return data[index];
    else
        throw out_of_range("Index out of range!");
}

Array::const_reference Array::operator[](UINT index) const throw(out_of_range)
{
    if (index < size_array)
        return data[index];
    else
        throw out_of_range("Index out of range!");
}

// ─── Розмір ─────────────────────────────────────────────────────────────────

Array::UINT Array::size() const
{
    return size_array;
}

// ─── Ввід / вивід ───────────────────────────────────────────────────────────

ostream& operator<<(ostream& out, const Array& tmp)
{
    for (size_t j = 0; j < tmp.size_array; j++)
        out << tmp.data[j] << " ";
    out << endl;
    return out;
}

istream& operator>>(istream& in, Array& tmp)
{
    for (size_t j = 0; j < tmp.size_array; j++)
        in >> tmp.data[j];
    return in;
}

// ═══════════════════════════════════════════════════════════════════════════
//  Варіант 3 — Арифметичні операції між масивами
// ═══════════════════════════════════════════════════════════════════════════

// Елементи операнда, що виходять за розмір меншого масиву, копіюються як є.

Array Array::operator+(const Array& rhs) const
{
    UINT maxSize = (size_array > rhs.size_array) ? size_array : rhs.size_array;
    Array result(maxSize);
    result.Count = maxSize;
    result.First = First;
    for (UINT i = 0; i < maxSize; ++i)
    {
        value_type a = (i < size_array) ? data[i] : 0;
        value_type b = (i < rhs.size_array) ? rhs.data[i] : 0;
        result.data[i] = a + b;
    }
    return result;
}

Array Array::operator-(const Array& rhs) const
{
    UINT maxSize = (size_array > rhs.size_array) ? size_array : rhs.size_array;
    Array result(maxSize);
    result.Count = maxSize;
    result.First = First;
    for (UINT i = 0; i < maxSize; ++i)
    {
        value_type a = (i < size_array) ? data[i] : 0;
        value_type b = (i < rhs.size_array) ? rhs.data[i] : 0;
        result.data[i] = a - b;
    }
    return result;
}

Array Array::operator*(const Array& rhs) const
{
    UINT maxSize = (size_array > rhs.size_array) ? size_array : rhs.size_array;
    Array result(maxSize);
    result.Count = maxSize;
    result.First = First;
    for (UINT i = 0; i < maxSize; ++i)
    {
        value_type a = (i < size_array) ? data[i] : 0;
        value_type b = (i < rhs.size_array) ? rhs.data[i] : 0;
        result.data[i] = a * b;
    }
    return result;
}

Array Array::operator/(const Array& rhs) const
{
    UINT maxSize = (size_array > rhs.size_array) ? size_array : rhs.size_array;
    Array result(maxSize);
    result.Count = maxSize;
    result.First = First;
    for (UINT i = 0; i < maxSize; ++i)
    {
        value_type a = (i < size_array) ? data[i] : 0;
        value_type b = (i < rhs.size_array) ? rhs.data[i] : 0;
        if (b == 0)
            throw invalid_argument("Division by zero in Array::operator/");
        result.data[i] = a / b;
    }
    return result;
}

// ─── Арифметичні операції з скаляром ────────────────────────────────────────

Array Array::operator+(value_type scalar) const
{
    Array result(*this);
    for (UINT i = 0; i < size_array; ++i)
        result.data[i] = data[i] + scalar;
    return result;
}

Array Array::operator-(value_type scalar) const
{
    Array result(*this);
    for (UINT i = 0; i < size_array; ++i)
        result.data[i] = data[i] - scalar;
    return result;
}

Array Array::operator*(value_type scalar) const
{
    Array result(*this);
    for (UINT i = 0; i < size_array; ++i)
        result.data[i] = data[i] * scalar;
    return result;
}

Array Array::operator/(value_type scalar) const
{
    if (scalar == 0)
        throw invalid_argument("Division by zero in Array::operator/(scalar)");
    Array result(*this);
    for (UINT i = 0; i < size_array; ++i)
        result.data[i] = data[i] / scalar;
    return result;
}

// ─── Складені оператори присвоєння (масив) ──────────────────────────────────

Array& Array::operator+=(const Array& rhs)
{
    *this = *this + rhs;
    return *this;
}

Array& Array::operator-=(const Array& rhs)
{
    *this = *this - rhs;
    return *this;
}

Array& Array::operator*=(const Array& rhs)
{
    *this = *this * rhs;
    return *this;
}

Array& Array::operator/=(const Array& rhs)
{
    *this = *this / rhs;
    return *this;
}

// ─── Складені оператори присвоєння (скаляр) ─────────────────────────────────

Array& Array::operator+=(value_type scalar)
{
    for (UINT i = 0; i < size_array; ++i)
        data[i] += scalar;
    return *this;
}

Array& Array::operator-=(value_type scalar)
{
    for (UINT i = 0; i < size_array; ++i)
        data[i] -= scalar;
    return *this;
}

Array& Array::operator*=(value_type scalar)
{
    for (UINT i = 0; i < size_array; ++i)
        data[i] *= scalar;
    return *this;
}

Array& Array::operator/=(value_type scalar)
{
    if (scalar == 0)
        throw invalid_argument("Division by zero in Array::operator/=(scalar)");
    for (UINT i = 0; i < size_array; ++i)
        data[i] /= scalar;
    return *this;
}

// ─── Унарний мінус ──────────────────────────────────────────────────────────

Array Array::operator-() const
{
    Array result(*this);
    for (UINT i = 0; i < size_array; ++i)
        result.data[i] = -data[i];
    return result;
}

// ═══════════════════════════════════════════════════════════════════════════
//  Варіант 3 — Операції порівняння (рівність / нерівність)
// ═══════════════════════════════════════════════════════════════════════════

// Масиви рівні, якщо однаковий розмір і всі елементи попарно рівні.
bool Array::operator==(const Array& rhs) const
{
    if (size_array != rhs.size_array)
        return false;
    for (UINT i = 0; i < size_array; ++i)
        if (data[i] != rhs.data[i])
            return false;
    return true;
}

bool Array::operator!=(const Array& rhs) const
{
    return !(*this == rhs);
}