#include "env.h"
#include "eval.h"
#include <stdlib.h>


struct obj *eval_list(struct obj *lst, struct env *e) {
  struct obj *args = NULL;
  struct obj *tail = create_nil();

  for (struct obj *cur = lst; cur->type != OBJ_TYPE_NIL;
       ) {
    struct obj *val = eval(cur->cons_cell.car, e);
    if (val->type == OBJ_TYPE_ERROR) {
      return val;
    }

    if (args == NULL) {
      args = create_cons_cell(val, create_nil());
      cur = cur->cons_cell.cdr;
      tail = args;
    } else {
      args->cons_cell.cdr = create_cons_cell(val, args->cons_cell.cdr);
      args = args->cons_cell.cdr;
      cur = cur->cons_cell.cdr;
    }
  }

  return tail;
}

struct obj *eval(struct obj *prg, struct env *e) {
  switch (prg->type) {
  case OBJ_TYPE_CONS_CELL: {
    struct obj *car = prg->cons_cell.car;
    struct obj *cdr = prg->cons_cell.cdr;

    struct obj *op = eval(car, e);
    if (op->type == OBJ_TYPE_ERROR) {
      return op;
    }

    if (op->type != OBJ_TYPE_OPERATIVE && op->type != OBJ_TYPE_APPLICATIVE) {
      return create_error("operator expected");
    }

    while (op->type != OBJ_TYPE_OPERATIVE) {
      cdr = eval_list(cdr, e);
      if (cdr->type == OBJ_TYPE_ERROR) {
        return cdr;
      }
      op = op->applicative.combiner;
    }

    if (op->operative.is_native) {
      return op->operative.logic.native(cdr, e);
    }

    // user-defined operative
    struct obj *formals = op->operative.logic.expr->cons_cell.car;
    struct obj *body = op->operative.logic.expr->cons_cell.cdr;

    struct env *local = malloc(sizeof(*local));
    if (!local) {
      return create_error("memory allocation for env failed");
    }

    local->bindings = e->bindings;

    struct obj *k = formals; // keys
    struct obj *v = cdr;  // values

    while (k->type == OBJ_TYPE_CONS_CELL && v->type == OBJ_TYPE_CONS_CELL) {
      env_register(local, k->cons_cell.car, v->cons_cell.car);

      k = k->cons_cell.cdr;
      v = v->cons_cell.cdr;
    }

    if (k->type != v->type) {
      return create_error("wrong number of operands");
    }

    return eval(body->cons_cell.car, local);
  }
  case OBJ_TYPE_SYMBOL: {
    struct obj *value = env_lookup(e, prg);
    if (value->type == OBJ_TYPE_NIL) {
      return create_error("symbol not found");
    }
    return value;
  }
  case OBJ_TYPE_BOOLEAN:
  case OBJ_TYPE_NUMBER:
  case OBJ_TYPE_STRING:
  case OBJ_TYPE_ERROR:
    return prg;
  default:
    return create_error("attempted to evaluate an unknown type");
  }
}
