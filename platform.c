#include "platform.h"
#include "comment.h"
#include "post.h"
#include "reply.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Platform *singleton = NULL;

Platform *createPlatform() {
  Platform *p = (Platform *)malloc(sizeof(Platform));
  if (!p)
    return NULL;
  p->head = p->tail = NULL;
  p->postCount = 0;
  p->lastViewedPost = NULL;
  return p;
}

Platform *platform_create_instance() {
  if (!singleton)
    singleton = createPlatform();
  return singleton;
}

static Platform *getPlatform() { return platform_create_instance(); }

bool addPost(const char *username, const char *caption) {
  Platform *pl = getPlatform();
  Post *p = createPost(username, caption);
  if (!p)
    return false;
  if (!pl->head) {
    pl->head = pl->tail = p;
  } else {
    pl->head->next = p;
    p->prev = pl->head;
  }
  pl->postCount++;
  // if no lastViewedPost yet, it should be most recent post per spec
  if (!pl->lastViewedPost)
    pl->lastViewedPost = pl->head;
  return true;
}

bool deletePost(int n) {
  Platform *pl = getPlatform();
  if (!pl || n <= 0 || pl->postCount == 0)
    return false;
  // nth recent: n=1 -> head
  Post *cur = pl->head;
  int idx = 1;
  while (cur && idx < n) {
    cur = cur->next;
    idx++;
  }
  if (!cur)
    return false;
  // unlink
  if (cur->prev)
    cur->prev->next = cur->next;
  else
    pl->head = cur->next;

  if (cur->next)
    cur->next->prev = cur->prev;
  else
    pl->tail = cur->prev;

  if (pl->lastViewedPost == cur) {
    if (pl->head)
      pl->lastViewedPost = pl->head;
    else
      pl->lastViewedPost = NULL;
  }
  pl->postCount--;
  freePost(cur);
  return true;
}

Post *viewPost(int n) {
  Platform *pl = getPlatform();
  if (!pl || n <= 0 || pl->postCount == 0)
    return NULL;
  Post *cur = pl->head;
  int idx = 1;
  while (cur && idx < n) {
    cur = cur->next;
    idx++;
  }
  if (!cur)
    return NULL;
  pl->lastViewedPost = cur;
  return cur;
}

Post *currPost() {
  Platform *pl = getPlatform();
  if (!pl)
    return NULL;
  if (pl->lastViewedPost)
    return pl->lastViewedPost;
  return pl->head;
}

Post *nextPost() {
  Platform *pl = getPlatform();
  if (!pl || pl->postCount == 0)
    return NULL;
  Post *cur = pl->lastViewedPost ? pl->lastViewedPost : pl->head;
  if (cur->next) {
    pl->lastViewedPost = cur->next;
    return pl->lastViewedPost;
  } else {
    pl->lastViewedPost = cur;
    return cur;
  }
}

Post *previousPost() {
  Platform *pl = getPlatform();
  if (!pl || pl->postCount == 0)
    return NULL;
  Post *cur = pl->lastViewedPost ? pl->lastViewedPost : pl->head;
  if (cur->prev) {
    pl->lastViewedPost = cur->prev;
    return pl->lastViewedPost;
  } else {
    pl->lastViewedPost = cur;
    return cur;
  }
}

bool addComment(const char *username, const char *content) {
  Platform *pl = getPlatform();
  if (!pl)
    return false;
  Post *p = pl->lastViewedPost ? pl->lastViewedPost : pl->head;
  if (!p)
    return false;
  Comment *c = createComment(username, content);
  return addCommentToList(p->comments, c);
}

bool deleteComment(int n) {
  Platform *pl = getPlatform();
  if (!pl)
    return false;
  Post *p = pl->lastViewedPost ? pl->lastViewedPost : pl->head;
  if (!p)
    return false;
  return deleteNthRecentComment(p->comments, n);
}

Comment *getNthRecentComment(Post *p, int n) {
  if (!p || !p->comments || n <= 0 || p->comments->size == 0)
    return NULL;
  Comment *cur = p->comments->tail;
  int idx = 1;
  while (cur && idx < n) {
    cur = cur->prev;
    idx++;
  }
  return cur;
}

Comment **viewComments(int *outSize) {
  Platform *pl = getPlatform();
  if (!pl || pl->postCount == 0) {
    if (outSize)
      *outSize = 0;
    return NULL;
  }
  Post *p = pl->lastViewedPost ? pl->lastViewedPost : pl->head;
  if (!p || !p->comments) {
    if (outSize)
      *outSize = 0;
    return NULL;
  }
  return getAllCommentsArray(p->comments, outSize);
}

bool addReply(const char *username, const char *content, int n) {
  Platform *pl = getPlatform();
  if (!pl)
    return false;
  Post *p = pl->lastViewedPost ? pl->lastViewedPost : pl->head;
  if (!p)
    return false;
  Comment *c = getNthRecentComment(p, n);
  if (!c)
    return false;
  Reply *r = createReply(username, content);
  return addReplyToList(c->replies, r);
}

bool deleteReply(int n, int m) {
  Platform *pl = getPlatform();
  if (!pl)
    return false;
  Post *p = pl->lastViewedPost ? pl->lastViewedPost : pl->head;
  if (!p)
    return false;
  Comment *c = getNthRecentComment(p, n);
  if (!c)
    return false;
  return deleteMthRecentReply(c->replies, m);
}

void freePlatform() {
  if (!singleton)
    return;
  // free all posts because dangling points
  Post *cur = singleton->head;
  while (cur) {
    Post *nx = cur->next;
    freePost(cur);
    cur = nx;
  }
  free(singleton);
  singleton = NULL;
}
