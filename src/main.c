#include "eval.h"
#include "obj.h"
#include "parser.h"
#include "operative.h"
#include "applicative.h"
#include <stdio.h>
#include <stdlib.h>


char *loadfile(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return NULL;
  }

  fseek(fp, 0, SEEK_END);
  const size_t fsize = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  char *buffer = malloc(fsize + 1);
  if (buffer == NULL) {
    return NULL;
  }

  fread(buffer, fsize, 1, fp);
  buffer[fsize] = '\0';

  fclose(fp);

  return buffer;
}

void run(char *src, struct obj *env) {
  struct parser p;
  parser_init(&p, src);

  struct obj *parsed;
  while ((parsed = parse(&p)) != NULL) {
    struct obj *value = eval(parsed, env);
    if (value->type == OBJ_TYPE_ERROR) {
      print_obj(value);
    }
  }

  parser_deinit(&p);
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "missing filename\n");
    return -1;
  }

  struct obj *env = create_environment();

  environment_register(env, create_symbol("$define!", 8), create_native_operative(define));
  environment_register(env, create_symbol("$vau", 4), create_native_operative(vau));
  environment_register(env, create_symbol("$if", 3), create_native_operative(if_));

  environment_register(env, create_symbol("+", 1), create_applicative(create_native_operative(sum)));
  environment_register(env, create_symbol("-", 1), create_applicative(create_native_operative(subtract)));
  environment_register(env, create_symbol("*", 1), create_applicative(create_native_operative(multiply)));
  environment_register(env, create_symbol("/", 1), create_applicative(create_native_operative(divide)));

  environment_register(env, create_symbol("wrap", 4), create_applicative(create_native_operative(wrap)));

  environment_register(env, create_symbol("display", 7), create_applicative(create_native_operative(display)));

  char *src = loadfile(argv[1]);
  if (!src) {
    fprintf(stderr, "error loading file\n");
    return -1;
  }

  run(src, env);
  free(src);

  return 0;
}
