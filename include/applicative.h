#ifndef LANG_APPLICATIVE_H
#define LANG_APPLICATIVE_H


struct obj *sum(struct obj *args, struct obj *env);
struct obj *subtract(struct obj *args, struct obj *env);
struct obj *multiply(struct obj *args, struct obj *env);
struct obj *divide(struct obj *args, struct obj *env);

struct obj *wrap(struct obj *args, struct obj *env);

struct obj *display(struct obj *param, struct obj *env);

#endif
