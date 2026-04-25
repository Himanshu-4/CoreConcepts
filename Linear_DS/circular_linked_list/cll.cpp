#include <iostream>
#include <memory>
#include <stdexcept>

// Circular linked list using raw pointer for the ring
// (unique_ptr can't easily model cycles; we manage memory manually)
template <typename T> class CLL {
  struct Node {
    T data;
    Node *next{nullptr};
  };
  Node *tail_{nullptr};
  size_t size_{0};

  static Node *make(const T &v) { return new Node{v}; }

public:
  ~CLL() {
    while (size_)
      pop_front();
  }

  void push_front(const T &v) {
    Node *n = make(v);
    if (!tail_) {
      n->next = n;
      tail_ = n;
    } else {
      n->next = tail_->next;
      tail_->next = n;
    }
    size_++;
  }
  void push_back(const T &v) {
    push_front(v);
    tail_ = tail_->next;
  }
  T pop_front() {
    if (!tail_)
      throw std::underflow_error("empty");
    Node *h = tail_->next;
    T v = h->data;
    if (h == tail_)
      tail_ = nullptr;
    else
      tail_->next = h->next;
    delete h;
    size_--;
    return v;
  }
  size_t size() const { return size_; }
  void print() const {
    if (!tail_) {
      std::cout << "(empty)\n";
      return;
    }
    Node *cur = tail_->next;
    do {
      std::cout << cur->data << " -> ";
      cur = cur->next;
    } while (cur != tail_->next);
    std::cout << "(head)\n";
  }
};

int main() {
  CLL<int> l;
  l.push_back(1);
  l.push_back(2);
  l.push_back(3);
  l.push_front(0);
  l.print();
  std::cout << "pop_front → " << l.pop_front() << "\n";
  l.print();
  return 0;
}
