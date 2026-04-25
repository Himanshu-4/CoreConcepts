#include <iostream>
#include <memory>
#include <stdexcept>

template <typename T> class DLL {
  struct Node {
    T data;
    Node *prev{nullptr};
    std::unique_ptr<Node> next;
  };
  std::unique_ptr<Node> head_;
  Node *tail_{nullptr};
  size_t size_{0};

public:
  void push_front(const T &v) {
    auto n = std::make_unique<Node>();
    n->data = v;
    if (head_)
      head_->prev = n.get();
    n->next = std::move(head_);
    head_ = std::move(n);
    if (!tail_)
      tail_ = head_.get();
    size_++;
  }
  void push_back(const T &v) {
    auto n = std::make_unique<Node>();
    n->data = v;
    n->prev = tail_;
    Node *raw = n.get();
    if (tail_)
      tail_->next = std::move(n);
    else
      head_ = std::move(n);
    tail_ = raw;
    size_++;
  }
  T pop_front() {
    if (!head_)
      throw std::underflow_error("empty");
    T v = head_->data;
    head_ = std::move(head_->next);
    if (head_)
      head_->prev = nullptr;
    else
      tail_ = nullptr;
    size_--;
    return v;
  }
  T pop_back() {
    if (!tail_)
      throw std::underflow_error("empty");
    T v = tail_->data;
    Node *prev = tail_->prev;
    if (prev) {
      prev->next.reset();
      tail_ = prev;
    } else {
      head_.reset();
      tail_ = nullptr;
    }
    size_--;
    return v;
  }
  size_t size() const { return size_; }
  void print() const {
    for (Node *c = head_.get(); c; c = c->next.get())
      std::cout << c->data << " <-> ";
    std::cout << "nullptr\n";
  }
};

int main() {
  DLL<int> l;
  l.push_back(1);
  l.push_back(2);
  l.push_back(3);
  l.push_front(0);
  l.print();
  std::cout << "pop_front → " << l.pop_front() << "\n";
  l.print();
  std::cout << "pop_back  → " << l.pop_back() << "\n";
  l.print();
  return 0;
}
