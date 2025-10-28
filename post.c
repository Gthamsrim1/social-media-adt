#include "post.h"
#include "comment.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Post *createPost(const char *username, const char *caption) {
  Post *p = (Post *)malloc(sizeof(Post));
  if (!p)
    return NULL;
  if (!username || !caption)
    return NULL;
  // dupli user name because pointers don't create new loc
  p->username = strdup(username);
  p->caption = strdup(caption);
  p->prev = p->next = NULL;
  p->comments = createCommentList();
  return p;
}

void freePost(Post *p) {
  if (!p)
    return;
  if (p->username)
    free(p->username);
  if (p->caption)
    free(p->caption);
  // free comment list becuase no dangling points
  if (p->comments)
    freeCommentList(p->comments);
  free(p);
}
