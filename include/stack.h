// объ€вление и реализаци€ шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// - просмотр верхнего элемента (без удалени€)
// - проверка на пустоту, 
// - получение количества элементов в стеке
// - очистка стека
// при вставке в полный стек должна перевыдел€тьс€ пам€ть

#ifndef TStack_H
#define TStack_H

#include <stdexcept>
#include <algorithm>
#include <cstdint>

template <typename T>
class TStack {
private:
	T* memPointer;
	size_t memSize;
	int64_t topIndex;

protected:
	void memRealloc() {
		size_t newMemSize;
		if (memSize == 0)
			newMemSize = 1;
		else
			newMemSize = memSize * 2;

		T* newMemPointer = new T[newMemSize];

		if (memPointer != nullptr) {
			if (topIndex >= 0)
				std::copy(memPointer, memPointer + (topIndex + 1), newMemPointer);
			delete[] memPointer;
		}
		memPointer = newMemPointer;
		memSize = newMemSize;
	}
public:
	//конструктор по размеру
	TStack(size_t size) : memSize(size), topIndex(-1) {

		if (memSize > 0)
			memPointer = new T[memSize];
		else
			memPointer = nullptr;
	}
	//конструктор копировани€
	TStack(const TStack& stack) : memSize(stack.memSize), topIndex(stack.topIndex) {
		if (memSize > 0) {
			memPointer = new T[memSize];
			if (topIndex > -1)
				std::copy(stack.memPointer, stack.memPointer + (topIndex + 1), memPointer);
		}
		else
			memPointer = nullptr;
	}

	~TStack() {
		delete[] memPointer;
	}

	//присваивание
	TStack& operator=(const TStack& stack) {
		if (this == &stack)
			return *this;

		T* newMemPointer = nullptr;
		if (stack.memSize > 0) {
			newMemPointer = new T[stack.memSize];
			if (stack.topIndex > -1)
				std::copy(stack.memPointer, stack.memPointer + (stack.topIndex + 1), newMemPointer);
		}
		delete[] memPointer;
		memPointer = newMemPointer;
		memSize = stack.memSize;
		topIndex = stack.topIndex;
		return *this;
	}
	
	bool isEmpty() const noexcept {
		return topIndex == -1;
	}

	//заполнен ли стек
	bool isFull() const noexcept {
		return (topIndex + 1) == memSize;
	}

	size_t getSize() const noexcept {
		return memSize;
	}

	size_t getAmount() const noexcept {
		return (topIndex + 1);
	}

	void clear() noexcept {
		topIndex = -1;
	}

	void push(const T& elem) {
		if (isFull())
			memRealloc();

		memPointer[++topIndex] = elem;
	}

	T pop() {
		if (isEmpty())
			throw std::out_of_range("cannot pop, stack is empty");

		return memPointer[topIndex--];
	}

	T top() const {
		if (isEmpty())
			throw std::out_of_range("cannot top, stack is empty");

		return memPointer[topIndex];
	}
};

#endif