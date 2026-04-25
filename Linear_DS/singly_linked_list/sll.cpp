#include <iostream>
#include <memory>
#include <stdexcept>

template <typename T> class SLL {
  struct Node {
    T data;
    std::unique_ptr<Node> next;
  };
  std::unique_ptr<Node> head_;
  size_t size_{0};

public:
  void push_front(const T &v) {
    auto n = std::make_unique<Node>();
    n->data = v;
    n->next = std::move(head_);
    head_ = std::move(n);
    size_++;
  }
  void push_back(const T &v) {
    auto n = std::make_unique<Node>();
    n->data = v;
    if (!head_) {
      head_ = std::move(n);
      size_++;
      return;
    }
    Node *cur = head_.get();
    while (cur->next)
      cur = cur->next.get();
    cur->next = std::move(n);
    size_++;
  }
  T pop_front() {
    if (!head_)
      throw std::underflow_error("empty");
    T v = head_->data;
    head_ = std::move(head_->next);
    size_--;
    return v;
  }
  bool remove(const T &v) {
    std::unique_ptr<Node> *cur = &head_;
    while (*cur) {
      if ((*cur)->data == v) {
        *cur = std::move((*cur)->next);
        size_--;
        return true;
      }
      cur = &(*cur)->next;
    }
    return false;
  }
  int find(const T &v) const {
    int i = 0;
    for (Node *c = head_.get(); c; c = c->next.get(), i++)
      if (c->data == v)
        return i;
    return -1;
  }
  void reverse() {
    SLL<T> tmp;
    while (head_)
      tmp.push_front(pop_front());
    *this = std::move(tmp);
  }
  size_t size() const { return size_; }
  void print() const {
    for (Node *c = head_.get(); c; c = c->next.get())
      std::cout << c->data << " -> ";
    std::cout << "nullptr\n";
  }
};

int main() {
  SLL<int> l;
  l.push_back(1);
  l.push_back(2);
  l.push_back(3);
  l.push_front(0);
  l.print();
  std::cout << "find 2 → " << l.find(2) << "\n";
  l.remove(2);
  l.print();
  l.reverse();
  l.print();
  return 0;
}
