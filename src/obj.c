#include "obj.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct obj *create_obj(enum obj_type type) {
  struct obj *o = malloc(sizeof(*o));
  if (!o) {
    return NULL;
  }
  o->type = type;
  return o;
}

static struct obj obj_true = { .type = OBJ_TYPE_BOOLEAN };
static struct obj obj_false = { .type = OBJ_TYPE_BOOLEAN };

struct obj *create_boolean(bool value) {
  return value ? &obj_true : &obj_false;
}

struct obj *create_number(int n) {
  struct obj *o = create_obj(OBJ_TYPE_NUMBER);
  o->num = n;
  return o;
}

struct obj *create_string(char *s, size_t len) {
  struct obj *o = create_obj(OBJ_TYPE_STRING);
  o->str.value = malloc(len + 1);
  memcpy(o->str.value, s, len);
  o->str.value[len] = '\0';
  return o;
}

struct obj *create_symbol(char *s, size_t len) {
  struct obj *o = create_string(s, len);
  o->type = OBJ_TYPE_SYMBOL;
  return o;
}

struct obj *create_native_operative(struct obj *(*fn)(struct obj *args, struct obj *env)) {
  struct obj *o = create_obj(OBJ_TYPE_OPERATIVE);
  o->operative.is_native = true;
  o->operative.logic.native = fn;
  return o;
}

struct obj *create_compound_operative(struct obj *formals, struct obj *parent_env, struct obj *body) {
  struct obj *o = create_obj(OBJ_TYPE_OPERATIVE);
  o->operative.is_native = false;

  o->operative.logic.compound.parent_env = parent_env;
  o->operative.logic.compound.formals = formals;
  o->operative.logic.compound.body = body;

  return o;
}

struct obj *create_applicative(struct obj *combiner) {
  struct obj *o = create_obj(OBJ_TYPE_APPLICATIVE);
  o->applicative.combiner = combiner;
  return o;
}

struct obj *create_error(char *msg) {
  struct obj *o = create_string(msg, strlen(msg));
  o->type = OBJ_TYPE_ERROR;
  return o;
}

struct obj *create_cons_cell(struct obj *car, struct obj *cdr) {
  struct obj *o = create_obj(OBJ_TYPE_CONS_CELL);

  o->cons_cell.car = car;
  o->cons_cell.cdr = cdr;

  return o;
}

static struct obj nil_obj = { .type = OBJ_TYPE_NIL };

struct obj *create_nil(void) {
  return &nil_obj;
}

struct obj *create_environment(void) {
  struct obj *o = create_obj(OBJ_TYPE_ENVIRONMENT);
  o->environment.parent = create_nil();
  o->environment.bindings = create_nil();
  return o;
}

int environment_register(struct obj *env, struct obj *key, struct obj *val) {
  env->environment.bindings = create_cons_cell(create_cons_cell(key, val), env->environment.bindings);
  return 0;
}

struct obj *environment_lookup(struct obj *env, struct obj *key) {
  do {
    for (struct obj *bindings = env->environment.bindings; bindings->type != OBJ_TYPE_NIL;
     bindings = bindings->cons_cell.cdr) {
      struct obj *slot = bindings->cons_cell.car;

      struct obj *k = slot->cons_cell.car;
      if (strcmp(k->str.value, key->str.value) == 0) {
        return slot->cons_cell.cdr;
      }
     }
    env = env->environment.parent;
  } while (env->type == OBJ_TYPE_ENVIRONMENT);

  return create_nil();
}

void print_obj(struct obj *o) {
  if (o == NULL) {
    return;
  }

  switch (o->type) {
  case OBJ_TYPE_BOOLEAN:
    printf("#%c", o == &obj_true ? 't' : 'f');
    break;
  case OBJ_TYPE_NUMBER:
    printf("%d", o->num);
    break;
  case OBJ_TYPE_SYMBOL:
  case OBJ_TYPE_STRING:
    printf("%s", o->str.value);
    break;
  case OBJ_TYPE_ERROR:
    printf("error: %s", o->str.value);
    break;
  case OBJ_TYPE_CONS_CELL: {
    printf("(");
    print_obj(o->cons_cell.car);
    printf(" . ");
    print_obj(o->cons_cell.cdr);
    printf(")");
    break;
  }
  case OBJ_TYPE_OPERATIVE:
    printf("struct obj *(*fn)(struct obj *args, struct obj *env)");
    break;
  case OBJ_TYPE_APPLICATIVE:
    printf("struct obj *(*fn)(struct obj *args)");
    break;
  case OBJ_TYPE_NIL:
    printf("()");
    break;
  default:
    printf("unknown type");
  }
  printf("\n");
}
