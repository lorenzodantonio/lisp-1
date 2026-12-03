#ifndef LANG_APPLICATIVE_H
#define LANG_APPLICATIVE_H

struct obj *sum(struct obj *args);
struct obj *subtract(struct obj *args);
struct obj *multiply(struct obj *args);
struct obj *divide(struct obj *args);

struct obj *display(struct obj *param);

#endif
