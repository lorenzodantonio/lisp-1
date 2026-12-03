#include "applicative.h"
#include "obj.h"

struct obj *display(struct obj *args) {
  if (args->type != OBJ_TYPE_CONS_CELL || args->cons_cell.cdr->type != OBJ_TYPE_NIL) {
    return create_error("display: expected 1 argument");
  }

  print_obj(args->cons_cell.car);
  return create_nil();
}

struct obj *sum(struct obj *args) {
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
