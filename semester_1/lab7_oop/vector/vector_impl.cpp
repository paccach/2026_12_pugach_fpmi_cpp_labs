#include "vector_impl.h"
#include <algorithm>
#include <ostream>

Vector::Vector() = default;

Vector::Vector(size_t size):
    data_(new int[size]()), size_(size), capacity_(size) {}

Vector::Vector(std::initializer_list<int> list):
    data_(new int[list.size()]), size_(list.size()), capacity_(list.size())
    {
        std::copy(list.begin(), list.end(), data_);
    }

Vector::Vector(const Vector &vector):
    data_(new int[vector.capacity_]), size_(vector.size_), capacity_(vector.capacity_)
    {
        std::copy(vector.data_, vector.data_ + vector.size_, data_);
    }

Vector &Vector::operator=(const Vector &vector)
{
    if (this != &vector)
    {
        Vector temp(vector);
        Swap(temp);
    }
    return *this;
}

Vector::~Vector()
{
    delete[] data_;
}

void Vector::Swap(Vector &vector)
{
    std::swap(data_, vector.data_);
    std::swap(capacity_, vector.capacity_);
    std::swap(size_, vector.size_);
}

int &Vector::operator[](size_t index)
{
    return data_[index];
}

const int &Vector::operator[](size_t index) const
{
    return data_[index];
}

int &Vector::At(size_t index)
{
    if (index >= size_)
        throw std::out_of_range("out of range");
    return data_[index];
}

const int &Vector::At(size_t index) const
{
    if (index >= size_)
        throw std::out_of_range("out of range");
    return data_[index];
}

size_t Vector::Size() const
{
    return size_;
}

size_t Vector::Capacity() const
{
    return capacity_;
}

void Vector::PushBack(int element)
{
    if (size_ == capacity_)
    {
        if (capacity_ == 0)
            Reserve(1);
        else
            Reserve(capacity_ * 2);
    }
    data_[size_] = element;
    size_++;
}

void Vector::PopBack()
{
    if (size_ > 0)
        size_--;
}

void Vector::Clear()
{
    size_ = 0;
}

void Vector::Reserve(size_t capacity)
{
    if (capacity > capacity_)
    {
        int *data = new int[capacity];
        std::copy(data_, data_ + size_, data);
        delete[] data_;
        data_ = data;
        capacity_ = capacity;
    }
}

std::ostream &operator<<(std::ostream &stream, const Vector &vector)
{
    stream << '[';
    if (vector.Size() > 0)
    {
        for (size_t i = 0; i < vector.Size() - 1; i++)
            stream << vector[i] << ", ";
        stream << vector[vector.Size() - 1];
    }
    stream << ']';
    return stream;
}
