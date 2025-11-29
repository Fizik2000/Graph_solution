#ifndef stack_h
#define stack_h

#include <cstddef>

template <typename T> class node {
public:
  T value;
  node *prev;
  node *next = prev;
  node *right;
  node *left = prev;
};

template <typename T> class stack {
private:
  node<T> *top_element;
  int m_size;

public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = size_t;

private:
  T element(size_type i) const;

public:
  stack();
  ~stack();

  // Element acsess
  const_reference top();

  // Stack Capacity
  bool empty();

  // Stack Modifiers
  void push(const_reference value);
  T pop();
};

template <typename T> stack<T>::stack() { m_size = 0; }

template <typename T> stack<T>::~stack() {
  while (m_size)
    this->pop();
}

template <typename T> T stack<T>::pop() {
  T t = top_element->value;
  if (m_size) {
    --m_size;
    node<T> *time_top_element = top_element;
    top_element = top_element->prev;
    delete time_top_element;
  }
  return t;
}

template <typename T> void stack<T>::push(const_reference value) {
  if (!m_size) {
    top_element = new node<T>;
    top_element->prev = nullptr;
  } else {
    node<T> *time_top_element = new node<T>;
    time_top_element->prev = top_element;
    top_element = time_top_element;
  }
  top_element->value = value;
  ++m_size;
}

template <typename T> typename stack<T>::const_reference stack<T>::top() {
  return top_element->value;
}

template <typename T> bool stack<T>::empty() { return !m_size; }

#endif
