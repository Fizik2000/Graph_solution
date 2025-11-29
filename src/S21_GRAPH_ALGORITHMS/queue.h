#ifndef queue_h
#define queue_h

#include <cstddef>

template <typename T> class node2 {
public:
  T value;
  node2 *prev;
  node2 *next = prev;
  node2 *right;
  node2 *left = prev;
};

template <typename T> class queue {
private:
  node2<T> *first_element;
  node2<T> *last_element;
  int m_size;

public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = size_t;

  queue();
  ~queue();

  const_reference front();
  const_reference back();

  bool empty();
  size_type size();

  void push(const_reference value);
  T pop();
};

template <typename T> queue<T>::queue() { m_size = 0; }

template <typename T> queue<T>::~queue() {
  while (m_size)
    pop();
}

template <typename T> void queue<T>::push(const_reference value) {
  if (!m_size) {
    first_element = new node2<T>;
    first_element->next = nullptr;
    last_element = first_element;
  } else {
    node2<T> *time_node = new node2<T>;
    time_node->next = first_element;
    first_element = time_node;
  }
  first_element->value = value;
  ++m_size;
}

template <typename T> T queue<T>::pop() {
  T t = first_element->value;
  if (m_size) {
    node2<T> *time_node = first_element;
    first_element = first_element->next;
    --m_size;
    delete time_node;
  }
  return t;
}

template <typename T> typename queue<T>::const_reference queue<T>::front() {
  return last_element->value;
}

template <typename T> typename queue<T>::const_reference queue<T>::back() {
  return first_element->value;
}

template <typename T> bool queue<T>::empty() { return !m_size; }

#endif