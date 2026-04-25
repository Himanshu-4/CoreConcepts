// Table-driven FSM — traffic light example
#include <stdio.h>

typedef enum { ST_RED, ST_GREEN, ST_YELLOW, ST_COUNT } state_t;
typedef enum { EV_TIMER, EV_FAULT, EV_COUNT } event_t;

typedef struct {
  state_t next;
  void (*action)(void);
} transition_t;

static void act_red(void) { printf("  → RED: stop\n"); }
static void act_green(void) { printf("  → GREEN: go\n"); }
static void act_yellow(void) { printf("  → YELLOW: slow\n"); }
static void act_fault(void) { printf("  → FAULT: blinking red\n"); }

static const transition_t table[ST_COUNT][EV_COUNT] = {
    /* RED    */ {{ST_GREEN, act_green}, {ST_RED, act_fault}},
    /* GREEN  */ {{ST_YELLOW, act_yellow}, {ST_RED, act_fault}},
    /* YELLOW */ {{ST_RED, act_red}, {ST_RED, act_fault}},
};

void fsm_run(state_t *state, event_t ev) {
  const transition_t *t = &table[*state][ev];
  t->action();
  *state = t->next;
}

int main(void) {
  state_t s = ST_RED;
  fsm_run(&s, EV_TIMER); /* RED → GREEN */
  fsm_run(&s, EV_TIMER); /* GREEN → YELLOW */
  fsm_run(&s, EV_TIMER); /* YELLOW → RED */
  fsm_run(&s, EV_FAULT); /* RED → FAULT(RED) */
  return 0;
}
