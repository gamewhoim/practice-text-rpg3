#pragma once
#include <iostream>
#include <algorithm> 
#include <utility>   

template <typename T>
bool compareItemsByPrice(const T& a, const T& b) {
    return a.GetPrice() < b.GetPrice();
}

template <typename T>
class Inventory {
private:
    T* pItems_;     
    int capacity_;   
    int size_;       

public:
    explicit Inventory(int capacity = 10)
        : pItems_(nullptr), capacity_(capacity), size_(0)
    {
        if (capacity_ <= 0) capacity_ = 1;   
        pItems_ = new T[capacity_];         
    }

    ~Inventory() {
        delete[] pItems_;
        pItems_ = nullptr;
        capacity_ = 0;
        size_ = 0;
    }

    Inventory(const Inventory& other)
        : pItems_(nullptr), capacity_(other.capacity_), size_(other.size_)
    {
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) {
            pItems_[i] = other.pItems_[i];
        }
        std::cout << "인벤토리 복사 완료\n";
    }

    void Assign(const Inventory& other) {
        if (this == &other) return;                

        T* newBuf = new T[other.capacity_];        
        for (int i = 0; i < other.size_; ++i) {
            newBuf[i] = other.pItems_[i];          
        }

        delete[] pItems_;                           
        pItems_ = newBuf;                         
        capacity_ = other.capacity_;
        size_ = other.size_;
    }


    Inventory& operator=(const Inventory& other) {
        Assign(other);
        return *this;
    }

    void AddItem(const T& item) {
        if (size_ >= capacity_) {
            int newCap = capacity_ * 2;
            if (newCap <= 0) newCap = 1;           
            Resize(newCap);                        
        }
        pItems_[size_] = item;                     
        ++size_;
    }

    void RemoveLastItem() {
        if (size_ > 0) {
            --size_;
        }
        else {
            std::cout << "인벤토리가 비어있습니다.\n";
        }
    }

    int GetSize() const { return size_; }
    int GetCapacity() const { return capacity_; }

    void PrintAllItems() const {
        if (size_ == 0) {
            std::cout << "(비어있음)\n";
            return;
        }
        for (int i = 0; i < size_; ++i) {
            pItems_[i].PrintInfo();
        }
    }

    void Resize(int newCapacity) {
        if (newCapacity <= 0) newCapacity = 1;
        if (newCapacity == capacity_) return;

        T* newBuf = new T[newCapacity];          
        int newSize = (size_ < newCapacity) ? size_ : newCapacity;

        for (int i = 0; i < newSize; ++i) {
            newBuf[i] = std::move(pItems_[i]);
        }

        delete[] pItems_;                           
        pItems_ = newBuf;                         
        capacity_ = newCapacity;
        size_ = newSize;                        
    }


    void SortItems() {
        std::sort(pItems_, pItems_ + size_, compareItemsByPrice<T>);
    }

    const T& operator[](int i) const { return pItems_[i]; }
    T& operator[](int i) { return pItems_[i]; }
};