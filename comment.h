#ifndef COMMENT_H
#define COMMENT_H

#include "reply.h"
#include <stdbool.h>

typedef struct Comment {
  char *username;
  char *content;
  struct Comment *prev;
  struct Comment *next;
  ReplyList *replies;
} Comment;

typedef struct CommentList {
  Comment *head;
  Comment *tail;
  int size;
} CommentList;

Comment *createComment(const char *username, const char *content);
void freeComment(Comment *c);

CommentList *createCommentList();
bool addCommentToList(CommentList *list, Comment *c);
bool deleteNthRecentComment(CommentList *list, int n);
Comment **getAllCommentsArray(CommentList *list, int *outSize);
void freeCommentList(CommentList *list);

#endif