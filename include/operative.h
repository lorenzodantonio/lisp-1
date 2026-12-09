#ifndef LANG_OPERATIVE_H
#define LANG_OPERATIVE_H

struct obj *define(struct obj *param, struct obj *env);
struct obj *vau(struct obj *expr, struct obj *env);
struct obj *if_(struct obj *expr, struct obj *env);

#endif
