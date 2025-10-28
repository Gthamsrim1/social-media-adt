#include "comment.h"
#include "reply.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Comment *createComment(const char *username, const char *content) {
  Comment *c = (Comment *)malloc(sizeof(Comment));
  if (!c)
    return NULL;
  c->username = strdup(username ? username : "");
  c->content = strdup(content ? content : "");
  c->prev = c->next = NULL;
  c->replies = createReplyList();
  return c;
}

void freeComment(Comment *c) {
  if (!c)
    return;
  if (c->username)
    free(c->username);
  if (c->content)
    free(c->content);
  if (c->replies)
    freeReplyList(c->replies);
  free(c);
}

CommentList *createCommentList() {
  CommentList *l = (CommentList *)malloc(sizeof(CommentList));
  l->head = l->tail = NULL;
  l->size = 0;
  return l;
}

bool addCommentToList(CommentList *list, Comment *c) {
  if (!list || !c)
    return false;
  // append to the tail
  if (!list->head) {
    list->head = list->tail = c;
  } else {
    list->tail->next = c;
    c->prev = list->tail;
    list->tail = c;
  }
  list->size++;
  return true;
}

bool deleteNthRecentComment(CommentList *list, int n) {
  if (!list || n <= 0 || list->size == 0)
    return false;
  // find list tail
  Comment *cur = list->tail;
  int idx = 1;
  while (cur && idx < n) {
    cur = cur->prev;
    idx++;
  }
  if (!cur)
    return false;
  // remove cur
  if (cur->prev)
    cur->prev->next = cur->next;
  else
    list->head = cur->next;

  if (cur->next)
    cur->next->prev = cur->prev;
  else
    list->tail = cur->prev;

  list->size--;
  freeComment(cur);
  return true;
}

Comment **getAllCommentsArray(CommentList *list, int *outSize) {
  if (!list) {
    if (outSize)
      *outSize = 0;
    return NULL;
  }
  int n = list->size;
  *outSize = n;
  if (n == 0)
    return NULL;
  Comment **arr = (Comment **)malloc(sizeof(Comment *) * n);
  Comment *cur = list->head;
  int i = 0;
  while (cur) {
    arr[i++] = cur;
    cur = cur->next;
  }
  return arr;
}

void freeCommentList(CommentList *list) {
  if (!list)
    return;
  Comment *cur = list->head;
  while (cur) {
    Comment *nx = cur->next;
    freeComment(cur);
    cur = nx;
  }
  free(list);
}
