#ifndef STACK_HPP
#define STACK_HPP

#include <cstdint>
#include <stdexcept>

template<typename T1, typename T2>
struct IsSame {
	static constexpr bool value = false;
};

template<typename T>
struct IsSame<T,T> {
	static constexpr bool value = true;
};

template<typename Target, typename Head, typename... Tail>
struct Index {
	static constexpr int8_t value = IsSame<Target, Head>::value ? 0 : (Index<Target, Tail...>::value != -1 ? 1 + Index<Target, Tail...>::value : -1);
};

template<typename Target, typename T>
struct Index<Target, T> {
	static constexpr int8_t value = IsSame<Target, T>::value ? 0 : -1;
};

template<typename Head, typename... Tail>
struct RawUnion {
	union {
		Head data;
		RawUnion<Tail...> tree;
	};

	template<typename U>
	RawUnion(U data) {
		set(data);
	}

	template<typename U>
	void set(U data) {
		if (IsSame<U, Head>::value) {
			this->data = data;
		} else {
			this->tree.set(data);
		}
	}

	template<typename U>
	explicit operator U() const {
		if (IsSame<U, Head>::value) {
			return data;
		} else {
			return (U) tree;
		}
	}
};

template<typename T>
struct RawUnion<T> {
	union {
		T data;
	};

	template<typename U>
	RawUnion(U data) {
		set(data);
	}

	template<typename U>
	void set(U data) {
		this->data = data;
	}

	template<typename U>
	explicit operator U() const {
		return data;
	}
};

template<typename Head, typename... Tail>
class TaggedUnion {
private:
	RawUnion<Head, Tail...> data;
	int8_t tag;
public:
	TaggedUnion() : data(0), tag(-1) {}
	template<typename T> TaggedUnion(T data) : data(data) {
		if (Index<T, Head, Tail...>::value != -1) {
			tag = Index<T, Head, Tail...>::value;
		} else {
			throw std::runtime_error("incompatible data type");
		}
	}

	template<typename T>
	T& operator=(T& data) {
		if (Index<T, Head, Tail...>::value != -1) {
			tag = Index<T, Head, Tail...>::value;
			this->data = data;
		} else {
			throw std::runtime_error("incompatible data type");
		}

		return *this;
	}

	template<typename T> bool compare_type() const {
		return tag == Index<T, Head, Tail...>::value;
	}

	template<typename T> explicit operator T() const {
		if (this->compare_type<T>()) {
			return (T) data;
		} else {
			throw std::runtime_error("incompatible data type");
		}
	}
};

template<typename T>
class Stack {
private:
	T* data;
	size_t length;
	size_t capacity;
public:
	Stack() : data(nullptr), length(0), capacity(0) {}
	~Stack() {
		delete[] data;
	}

	void push(T value) {
		length += 1;
		if (length > capacity) {
			capacity = 2 * length;
			T* temp = new T[capacity]();
			for (size_t i = 0; i < length - 1; i++) {
				temp[i] = (T) data[i];
			}
			delete[] data;
			data = temp;
		}

		data[length - 1] = (T) value;
	}

	T pop() {
		if (length == 0) {
			throw std::runtime_error("stack underflow");
		}

		length -= 1;
		return (T) data[length];
	}

	T peek() {
		if (length == 0) {
			throw std::runtime_error("stack underflow");
		}

		return (T) data[length-1];
	}
};

#endif
