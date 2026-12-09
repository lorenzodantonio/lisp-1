#ifndef LANG_OBJ_H
#define LANG_OBJ_H

#include <stddef.h>
#include <stdbool.h>

struct obj;

enum obj_type {
  OBJ_TYPE_BOOLEAN,
  OBJ_TYPE_NUMBER,
  OBJ_TYPE_CONS_CELL,
  OBJ_TYPE_STRING,
  OBJ_TYPE_SYMBOL,
  OBJ_TYPE_ERROR,
  OBJ_TYPE_OPERATIVE,
  OBJ_TYPE_APPLICATIVE,
  OBJ_TYPE_NIL,
  OBJ_TYPE_ENVIRONMENT,
};

struct cons_cell {
  struct obj *car;
  struct obj *cdr;
};

struct string {
  char *value;
  size_t len;
};

union operative {
  struct obj *(*native)(struct obj *args, struct obj *env);
  struct {
    struct obj *formals;
    struct obj *parent_env;
    struct obj *body;
  } compound;
};

struct obj {
  enum obj_type type;
  union {
    struct cons_cell cons_cell;
    struct string str;
    int num;
    bool boolean;
    struct {
      bool is_native;
      union operative logic;
    } operative;
    struct {
      struct obj *combiner;
    } applicative;
    struct {
      struct obj *parent;
      struct obj *bindings;
    } environment;
  };
};

struct obj *create_boolean(bool value);
struct obj *create_number(int n);
struct obj *create_string(char *s, size_t len);
struct obj *create_symbol(char *s, size_t len);

struct obj *create_cons_cell(struct obj *car, struct obj *cdr);

struct obj *create_native_operative(struct obj *(*fn)(struct obj *args,
                                                      struct obj *env));
struct obj *create_compound_operative(struct obj *formals, struct obj *parent_env, struct obj *body);
struct obj *create_applicative(struct obj *combiner);

struct obj *create_error(char *msg);
struct obj *create_nil(void);

struct obj *create_environment(void);
int environment_register(struct obj *env, struct obj *key, struct obj *val);
struct obj *environment_lookup(struct obj *env, struct obj *key);

void print_obj(struct obj *o);

#endif
