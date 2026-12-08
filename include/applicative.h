#ifndef LANG_APPLICATIVE_H
#define LANG_APPLICATIVE_H

struct env;

struct obj *sum(struct obj *args, struct env *env);
struct obj *subtract(struct obj *args, struct env *env);
struct obj *multiply(struct obj *args, struct env *env);
struct obj *divide(struct obj *args, struct env *env);

struct obj *wrap(struct obj *args, struct env *env);

struct obj *display(struct obj *param, struct env *env);

#endif
