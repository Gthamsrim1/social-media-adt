#ifndef POST_H
#define POST_H

#include "comment.h"
#include <stdbool.h>

typedef struct Post {
  char *username;
  char *caption;
  struct Post *prev;
  struct Post *next;
  CommentList *comments;
} Post;

Post *createPost(const char *username, const char *caption);
void freePost(Post *p);

#endif