#include "applicative.h"
#include "obj.h"

struct obj *display(struct obj *args, struct env *env) {
  (void)env;
  if (args->type != OBJ_TYPE_CONS_CELL || args->cons_cell.cdr->type != OBJ_TYPE_NIL) {
    return create_error("display: expected 1 argument");
  }

  print_obj(args->cons_cell.car);
  return create_nil();
}

struct obj *sum(struct obj *args, struct env *env) {
  (void)env;
  int r = 0;
  const struct obj *current = args;

  while (current->type != OBJ_TYPE_NIL) {
    const struct obj *car = current->cons_cell.car;
    if (car->type != OBJ_TYPE_NUMBER) {
      return create_error("+: contract violation");
    }

    r += car->num;
    current = current->cons_cell.cdr;
  }

  return create_number(r);
}

struct obj *subtract(struct obj *args, struct env *env) {
  (void)env;
  if (args->type != OBJ_TYPE_CONS_CELL) {
    return create_error("-: expected at least 1 argument");
  }

  const struct obj *first = args->cons_cell.car;
  if (first->type != OBJ_TYPE_NUMBER) {
    return create_error("-: contract violation");
  }

  const struct obj *current = args->cons_cell.cdr;
  if (current->type == OBJ_TYPE_NIL) {
    return create_number(-first->num);   // (- n) → -n
  }

  int r = first->num;
  while (current->type != OBJ_TYPE_NIL) {
    const struct obj *car = current->cons_cell.car;
    if (car->type != OBJ_TYPE_NUMBER) {
      return create_error("-: contract violation");
    }

    r -= car->num;
    current = current->cons_cell.cdr;
  }

  return create_number(r);
}

struct obj *multiply(struct obj *args, struct env *env) {
  (void)env;
  int r = 1;
  const struct obj *current = args;

  while (current->type != OBJ_TYPE_NIL) {
    const struct obj *car = current->cons_cell.car;
    if (car->type != OBJ_TYPE_NUMBER) {
      return create_error("*: contract violation");
    }

    r *= car->num;
    current = current->cons_cell.cdr;
  }

  return create_number(r);
}

struct obj *divide(struct obj *args, struct env *env) {
  (void)env;
  if (args->type != OBJ_TYPE_CONS_CELL) {
    return create_error("div: expected at least 1 argument");
  }

  int r;
  struct obj *cur;

  if (args->cons_cell.cdr->type == OBJ_TYPE_NIL) {
    // (/ x) -> / (1 x)
    r = 1;
    cur = args;
  } else {
    struct obj *first = args->cons_cell.car;
    if (first->type != OBJ_TYPE_NUMBER) {
      return create_error("div: contract violation");
    }
    r = first->num;
    cur = args->cons_cell.cdr;
  }

  for (; cur->type != OBJ_TYPE_NIL; cur = cur->cons_cell.cdr) {
    struct obj *car = cur->cons_cell.car;
    if (car->type != OBJ_TYPE_NUMBER) {
      return create_error("div: contract violation");
    }
    if (car->num == 0) {
      return create_error("div: division by zero");
    }
    r /= car->num;
  }

  return create_number(r);
}

struct obj *wrap(struct obj *expr, struct env *env) {
  (void)env;

  if (expr->type != OBJ_TYPE_CONS_CELL || expr->cons_cell.cdr->type != OBJ_TYPE_NIL) {
    return create_error("wrap: expected 1 argument (combiner)");
  }

  struct obj *combiner = expr->cons_cell.car;
  if (combiner->type != OBJ_TYPE_OPERATIVE && combiner->type != OBJ_TYPE_APPLICATIVE) {
    return create_error("wrap: expected a combiner");
  }

  return create_applicative(combiner);
}
