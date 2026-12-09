#include "eval.h"


static struct obj *eval_args(struct obj *lst, struct obj *env) {
  struct obj *args = NULL;
  struct obj *tail = create_nil();

  for (struct obj *cur = lst; cur->type != OBJ_TYPE_NIL;
       ) {
    struct obj *val = eval(cur->cons_cell.car, env);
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

struct obj *eval(struct obj *prg, struct obj *env) {
  switch (prg->type) {
  case OBJ_TYPE_CONS_CELL: {
    struct obj *car = prg->cons_cell.car;
    struct obj *cdr = prg->cons_cell.cdr;

    struct obj *op = eval(car, env);
    if (op->type == OBJ_TYPE_ERROR) {
      return op;
    }

    if (op->type != OBJ_TYPE_OPERATIVE && op->type != OBJ_TYPE_APPLICATIVE) {
      return create_error("operator expected");
    }

    while (op->type != OBJ_TYPE_OPERATIVE) {
      cdr = eval_args(cdr, env);
      if (cdr->type == OBJ_TYPE_ERROR) {
        return cdr;
      }
      op = op->applicative.combiner;
    }

    if (op->operative.is_native) {
      return op->operative.logic.native(cdr, env);
    }

    // user-defined operative
    struct obj *formals = op->operative.logic.compound.formals;
    struct obj *body = op->operative.logic.compound.body;

    struct obj *local = create_environment();
    if (!local) {
      return create_error("memory allocation for env failed");
    }

    local->environment.parent = op->operative.logic.compound.parent_env;

    struct obj *k = formals; // keys
    struct obj *v = cdr;  // values

    while (k->type == OBJ_TYPE_CONS_CELL && v->type == OBJ_TYPE_CONS_CELL) {
      environment_register(local, k->cons_cell.car, v->cons_cell.car);

      k = k->cons_cell.cdr;
      v = v->cons_cell.cdr;
    }

    if (k->type != v->type) {
      return create_error("wrong number of operands");
    }

    return eval(body->cons_cell.car, local);
  }
  case OBJ_TYPE_SYMBOL: {
    struct obj *value = environment_lookup(env, prg);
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
