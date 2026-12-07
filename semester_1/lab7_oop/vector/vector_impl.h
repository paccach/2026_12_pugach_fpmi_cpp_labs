#ifndef VECTOR_IMPL_H_INCLUDED
#define VECTOR_IMPL_H_INCLUDED

#include <cstddef>
#include <initializer_list>
#include <ostream>

class Vector
{
private:
    int *data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;
public:
    Vector();
    explicit Vector(size_t size);
    Vector(std::initializer_list<int> list);
    Vector(const Vector &vector);
    Vector &operator=(const Vector &vector);
    ~Vector();
    void Swap(Vector &vector);
    int &operator[](size_t index);
    const int &operator[](size_t index) const;
    int &At(size_t index);
    const int &At(size_t index) const;
    size_t Size() const;
    size_t Capacity() const;
    void PushBack(int element);
    void PopBack();
    void Clear();
    void Reserve(size_t capacity);
    friend std::ostream &operator<<(std::ostream &stream, const Vector &vector);
};

#endif // VECTOR_IMPL_H_INCLUDED
