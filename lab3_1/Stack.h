#pragma once

#include "Sequence.h"
#include "ArraySequence.h"

#include <stdexcept>

template <class T>
class Stack {
private:
    Sequence<T>* data;

public:

    // Конструктор
    Stack() {
        data = new ArraySequence<T>();
    }
    //Копирующий конструктор
    Stack(const Stack<T>& other) {
        data = new ArraySequence<T>();

        for (int i = 0; i < other.GetSize(); i++) {
            data->Append(other.data->Get(i));
        }
    }

    // Деструктор
    ~Stack() {
        delete data;
    }

    // Размер стека
    int GetSize() const {
        return data->GetSize();
    }

    // Проверка на пустоту
    bool IsEmpty() const {
        return GetSize() == 0;
    }

    // Добавление элемента
    void Push(const T& item) {
        data->Append(item);
    }

    // Верхний элемент
    T Top() const {
        if (IsEmpty()) {
            throw std::out_of_range("Stack is empty");
        }

        return data->Get(data->GetSize() - 1);
    }

    // Удаление верхнего элемента
    T Pop() {

        if (IsEmpty()) {
            throw std::out_of_range("Stack is empty");
        }

        T value = Top();

        data->RemoveAt(data->GetSize() - 1);

        return value;
    }

    // Конкатенация стеков
    Stack<T> Concat(const Stack<T>& other) const {
        Stack<T> result;
        delete result.data;

        ArraySequence<T>* newData =
            new ArraySequence<T>(
                GetSize() + other.GetSize()
            );
        for (int i = 0; i < GetSize(); i++) {
            newData->Set(i, data->Get(i));
        }

        for (int i = 0; i < other.GetSize(); i++) {
            newData->Set(i + GetSize(),
                         other.data->Get(i));
        }

        result.data = newData;

        return result;
    }
    //оператор перегрузки
    Stack<T> operator+(const Stack<T>& other) const {
        return Concat(other);
    }

    Stack<T> Map(T (*func)(const T&)) const {
        Stack<T> result;
        delete result.data;

        ArraySequence<T>* newData = new ArraySequence<T>(GetSize());
        for (int i = 0; i < GetSize(); i++) {
            newData->Set(i, func(data->Get(i)));
        }
        result.data = newData;
        return result;
    }

    // Where
    Stack<T> Where(bool (*predicate)(const T&))const {
        Stack<T> result;

        for (int i = 0; i < GetSize(); i++) {
            const T& value = data->Get(i);
            if (predicate(value)) {
                result.Push(value);
            }
        }
        return result;
    }
    // Reduce
    T Reduce(T (*func)(const T&,const T&), const T& startValue) const {
        T result = startValue;
        for (int i = 0; i < GetSize(); i++) {

            result = func(
                result,
                data->Get(i)
            );
        }

        return result;
    }

    // Получение подпоследовательности
    Stack<T> GetSubsequence(int startIndex,int endIndex) const {

        if (startIndex < 0 ||endIndex >= GetSize() ||startIndex > endIndex) {

            throw std::out_of_range(
                "Wrong indexes"
            );
            }

        Stack<T> result;

        delete result.data;

        int newSize = endIndex - startIndex + 1;

        ArraySequence<T>* newData =
            new ArraySequence<T>(newSize);

        for (int i = 0; i < newSize; i++) {

            newData->Set(i,data->Get(startIndex + i));
        }

        result.data = newData;

        return result;
    }

    // Поиск подпоследовательности
    bool FindSubsequence(const Stack<T>& subsequence) const {

        if (subsequence.GetSize() > GetSize()) {
            return false;
        }
        for (int i = 0;i <= GetSize() - subsequence.GetSize(); i++) {

            bool found = true;
            for (int j = 0;j < subsequence.GetSize();j++) {
                if (data->Get(i + j) !=subsequence.data->Get(j)) {
                    found = false;
                    break;
                    }
                 }

            if (found) {
                return true;
            }
             }
        return false;
    }
};