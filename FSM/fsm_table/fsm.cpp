#include <array>
#include <functional>
#include <iostream>

enum class State { Red, Green, Yellow };
enum class Event { Timer, Fault };

struct Transition {
  State next;
  std::function<void()> action;
};

class TrafficFSM {
  State state_{State::Red};
  static constexpr int NS = 3, NE = 2;
  std::array<std::array<Transition, NE>, NS> table_{
      {/* Red    */ {
           {Transition{State::Green, [] { std::cout << "→ GREEN: go\n"; }},
            Transition{State::Red,
                       [] { std::cout << "→ FAULT: blink red\n"; }}}},
       /* Green  */
       {{Transition{State::Yellow, [] { std::cout << "→ YELLOW: slow\n"; }},
         Transition{State::Red, [] { std::cout << "→ FAULT: blink red\n"; }}}},
       /* Yellow */
       {{Transition{State::Red, [] { std::cout << "→ RED: stop\n"; }},
         Transition{State::Red,
                    [] { std::cout << "→ FAULT: blink red\n"; }}}}}};

public:
  void process(Event ev) {
    auto &t = table_[(int)state_][(int)ev];
    t.action();
    state_ = t.next;
  }
  State state() const { return state_; }
};

int main() {
  TrafficFSM fsm;
  fsm.process(Event::Timer); // Red→Green
  fsm.process(Event::Timer); // Green→Yellow
  fsm.process(Event::Timer); // Yellow→Red
  fsm.process(Event::Fault); // Red→Fault(Red)
  return 0;
}
