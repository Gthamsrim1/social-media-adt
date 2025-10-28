#ifndef PLATFORM_H
#define PLATFORM_H

#include "comment.h"
#include "post.h"
#include "reply.h"
#include <stdbool.h>

typedef struct Platform {
  Post *head;
  Post *tail;
  int postCount;
  Post *lastViewedPost;
} Platform;

extern Platform *platform_create_instance();

Platform *createPlatform();
bool addPost(const char *username, const char *caption);
bool deletePost(int n);
Post *viewPost(int n);
Post *currPost();
Post *nextPost();
Post *previousPost();
bool addComment(const char *username, const char *content);
bool deleteComment(int n);
Comment **viewComments(int *outSize);
bool addReply(const char *username, const char *content, int n);
bool deleteReply(int n, int m);

void freePlatform();

#endif