#ifndef REPLY_H
#define REPLY_H

#include <stdbool.h>

typedef struct Reply {
  char *username;
  char *content;
  struct Reply *prev;
  struct Reply *next;
} Reply;

typedef struct ReplyList {
  Reply *head;
  Reply *tail;
  int size;
} ReplyList;

Reply *createReply(const char *username, const char *content);
void freeReply(Reply *r);

ReplyList *createReplyList();
bool addReplyToList(ReplyList *list, Reply *r);
bool deleteMthRecentReply(ReplyList *list, int m);
Reply **getAllRepliesArray(ReplyList *list, int *outSize);
void freeReplyList(ReplyList *list);

#endif