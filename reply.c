#include "reply.h"
#include <stdlib.h>
#include <string.h>

Reply *createReply(const char *username, const char *content) {
  Reply *r = (Reply *)malloc(sizeof(Reply));
  if (!r)
    return NULL;
  if (!username || !content)
    return NULL;
  r->username = strdup(username);
  r->content = strdup(content);
  r->prev = r->next = NULL;
  return r;
}

void freeReply(Reply *r) {
  if (!r)
    return;
  if (r->username)
    free(r->username);
  if (r->content)
    free(r->content);
  free(r);
}

ReplyList *createReplyList() {
  ReplyList *l = (ReplyList *)malloc(sizeof(ReplyList));
  l->head = l->tail = NULL;
  l->size = 0;
  return l;
}

bool addReplyToList(ReplyList *list, Reply *r) {
  if (!list || !r)
    return false;
  if (!list->head) {
    list->head = list->tail = r;
  } else {
    list->tail->next = r;
    r->prev = list->tail;
    list->tail = r;
  }
  list->size++;
  return true;
}

bool deleteMthRecentReply(ReplyList *list, int m) {
  if (!list || m <= 0 || list->size == 0)
    return false;
  Reply *cur = list->tail;
  int idx = 1;
  while (cur && idx < m) {
    cur = cur->prev;
    idx++;
  }
  if (!cur)
    return false;
  if (cur->prev)
    cur->prev->next = cur->next;
  else
    list->head = cur->next;

  if (cur->next)
    cur->next->prev = cur->prev;
  else
    list->tail = cur->prev;

  list->size--;
  freeReply(cur);
  return true;
}

Reply **getAllRepliesArray(ReplyList *list, int *outSize) {
  if (!list) {
    if (outSize)
      *outSize = 0;
    return NULL;
  }
  int n = list->size;
  *outSize = n;
  if (n == 0)
    return NULL;
  Reply **arr = (Reply **)malloc(sizeof(Reply *) * n);
  Reply *cur = list->head;
  int i = 0;
  while (cur) {
    arr[i++] = cur;
    cur = cur->next;
  }
  return arr;
}

void freeReplyList(ReplyList *list) {
  if (!list)
    return;
  Reply *cur = list->head;
  while (cur) {
    Reply *nx = cur->next;
    freeReply(cur);
    cur = nx;
  }
  free(list);
}