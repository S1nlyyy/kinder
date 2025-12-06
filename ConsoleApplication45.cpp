#pragma once
#include <iostream>
#include <cassert>

template<typename T>
class Array
{
    T* m_data;           
    int m_size;          
    int m_upperBound;   
    int m_grow;         

public:

    Array(int size = 0, int grow = 1)
        : m_size(size), m_upperBound(-1), m_grow(grow)
    {
        if (size < 0) size = 0;
        m_data = (size > 0 ? new T[size] : nullptr);
    }

    Array(const Array& other)
        : m_size(other.m_size),
        m_upperBound(other.m_upperBound),
        m_grow(other.m_grow)
    {
        if (m_size > 0)
        {
            m_data = new T[m_size];
            for (int i = 0; i <= m_upperBound; i++)
                m_data[i] = other.m_data[i];
        }
        else m_data = nullptr;
    }

    Array& operator=(const Array& other)
    {
        if (this == &other) return *this;

        delete[] m_data;

        m_size = other.m_size;
        m_upperBound = other.m_upperBound;
        m_grow = other.m_grow;

        if (m_size > 0)
        {
            m_data = new T[m_size];
            for (int i = 0; i <= m_upperBound; i++)
                m_data[i] = other.m_data[i];
        }
        else m_data = nullptr;

        return *this;
    }

    ~Array()
    {
        delete[] m_data;
    }

    int GetSize() const { return m_size; }

    int GetUpperBound() const { return m_upperBound; }

    bool IsEmpty() const { return m_upperBound < 0; }

    void SetSize(int size, int grow = 1)
    {
        if (size < 0) size = 0;
        m_grow = grow;

        if (size == m_size) return;

        if (size == 0)
        {
            delete[] m_data;
            m_data = nullptr;
            m_size = 0;
            m_upperBound = -1;
            return;
        }

        T* newData = new T[size];

        int limit = (size < m_size ? size : m_size);
        if (m_upperBound >= limit - 1)
            m_upperBound = limit - 1;

        for (int i = 0; i <= m_upperBound; i++)
            newData[i] = m_data[i];

        delete[] m_data;
        m_data = newData;
        m_size = size;
    }

    void FreeExtra()
    {
        if (m_upperBound + 1 < m_size)
            SetSize(m_upperBound + 1, m_grow);
    }

    void RemoveAll()
    {
        delete[] m_data;
        m_data = nullptr;
        m_size = 0;
        m_upperBound = -1;
    }

  
    T& GetAt(int index)
    {
        assert(index >= 0 && index <= m_upperBound);
        return m_data[index];
    }

    void SetAt(int index, T value)
    {
        assert(index >= 0 && index < m_size);
        if (index > m_upperBound)
            m_upperBound = index;

        m_data[index] = value;
    }

    T& operator[](int index)
    {
        return GetAt(index);
    }

    const T& operator[](int index) const
    {
        assert(index >= 0 && index <= m_upperBound);
        return m_data[index];
    }


    void Add(const T& value)
    {
        if (m_upperBound + 1 >= m_size)
            SetSize(m_size + m_grow, m_grow);

        m_data[++m_upperBound] = value;
    }


    void Append(const Array& other)
    {
        for (int i = 0; i <= other.m_upperBound; i++)
            Add(other.m_data[i]);
    }

    T* GetData() { return m_data; }


    void InsertAt(int index, const T& value, int count = 1)
    {
        assert(index >= 0);

        if (index > m_upperBound + 1)
            index = m_upperBound + 1;

        if (m_upperBound + count >= m_size)
            SetSize(m_size + count + m_grow, m_grow);

        for (int i = m_upperBound; i >= index; i--)
            m_data[i + count] = m_data[i];

        for (int i = 0; i < count; i++)
            m_data[index + i] = value;

        m_upperBound += count;
    }

    void RemoveAt(int index, int count = 1)
    {
        assert(index >= 0 && index <= m_upperBound);

        for (int i = index; i <= m_upperBound - count; i++)
            m_data[i] = m_data[i + count];

        m_upperBound -= count;
        if (m_upperBound < -1)
            m_upperBound = -1;
    }
};


template<typename T>
std::ostream& operator<<(std::ostream& os, const Array<T>& arr)
{
    os << "{ ";
    for (int i = 0; i <= arr.GetUpperBound(); i++)
        os << arr[i] << " ";
    os << "}";

    return os;
}
