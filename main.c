#include "platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void menu() {
  printf("\n---- GAuth Commands ----\n");
  printf("1. Create Platform\n");
  printf("2. Add Post\n");
  printf("3. View Post (by number)\n");
  printf("4. Delete Post\n");
  printf("5. Current Post\n");
  printf("6. Next Post\n");
  printf("7. Previous Post\n");
  printf("8. Add Comment\n");
  printf("9. View Comments\n");
  printf("10. Delete Comment\n");
  printf("11. Add Reply\n");
  printf("12. Delete Reply\n");
  printf("0. Exit\n");
  printf("-----------------------------\n");
  printf("Choice: ");
}

int main() {
  Platform *pf = NULL; // let user make the pf
  int choice;
  char name[100];
  char text[200];
  char *pos;
  int n, m;

  printf("Welcome to the GAuth\n");

  while (1) {
    menu(); // commnads
    scanf("%d", &choice);
    getchar(); // remove newline \n

    switch (choice) {
    case 1:
      pf = platform_create_instance();
      printf("GAuth Platform created successfully\n");
      break;

    case 2:
      if (!pf) {
        printf("Create a GAuth platform \n");
        break;
      }
      printf("Enter username: ");
      fgets(name, 100, stdin);
      pos = strchr(name, '\n');
      if (pos)
        *pos = '\0';

      printf("Enter caption: ");
      fgets(text, 200, stdin);
      pos = strchr(text, '\n');
      if (pos)
        *pos = '\0';

      if (!addPost(name, text))
        printf("Error adding post\n");
      else
        printf("Post added\n");
      break;

    case 3:
      if (!pf) {
        printf("GAuth Platform not created yet\n");
        break;
      }
      printf("Enter post that you want to view: ");
      scanf("%d", &n);
      getchar();
      {
        Post *p = viewPost(n);
        if (p)
          printf("#%d %s: %s\n", n, p->username, p->caption);
        else
          printf("Not found\n");
      }
      break;

    case 4:
      printf("Enter number to delete: ");
      scanf("%d", &n);
      getchar();
      if (deletePost(n))
        printf("deleted\n");
      else
        printf("Not found\n");
      break;

    case 5: {
      Post *p = currPost();
      if (p)
        printf("%s: %s\n", p->username, p->caption);
      else
        printf("No posts yet\n");
      break;
    }

    case 6: {
      Post *p = nextPost();
      if (p)
        printf("%s: %s\n", p->username, p->caption);
      else
        printf("No post\n");
      break;
    }

    case 7: {
      Post *p = previousPost();
      if (p)
        printf("%s: %s\n", p->username, p->caption);
      else
        printf("No post\n");
      break;
    }

    case 8:
      printf("Enter username: ");
      fgets(name, sizeof(name), stdin);
      pos = strchr(name, '\n');
      if (pos)
        *pos = '\0';

      printf("Enter comment: ");
      fgets(text, sizeof(text), stdin);
      pos = strchr(text, '\n');
      if (pos)
        *pos = '\0';

      if (!addComment(name, text))
        printf("No current GAuth post to comment on\n");
      else
        printf("Comment added\n");
      break;

    case 9: {
      int comments = 0;
      Comment **list = viewComments(&comments);
      if (!list || comments == 0) {
        printf("No comments available\n");
      } else {
        printf("Comments:\n");
        for (int i = 0; i < comments; i++) {
          printf("%d %s: %s\n", i + 1, list[i]->username, list[i]->content);
        }
        free(list);
      }
      break;
    }

    case 10:
      printf("Enter number to delete: ");
      scanf("%d", &n);
      getchar();
      if (deleteComment(n))
        printf("Comment deleted\n");
      else
        printf("Comment not found\n");
      break;

    case 11:
      printf("Enter number to reply to: ");
      scanf("%d", &n);
      getchar();
      printf("Enter your username: ");
      fgets(name, sizeof(name), stdin);
      pos = strchr(name, '\n');
      if (pos)
        *pos = '\0';

      printf("Enter your reply: ");
      fgets(text, sizeof(text), stdin);
      pos = strchr(text, '\n');
      if (pos)
        *pos = '\0';

      if (addReply(name, text, n))
        printf("Reply added\n");
      else
        printf("Could not add reply\n");
      break;

    case 12:
      printf("Enter comment number: ");
      scanf("%d", &n);
      getchar();
      printf("Enter reply number to delete: ");
      scanf("%d", &m);
      getchar();
      if (deleteReply(n, m))
        printf("Deleted\n");
      else
        printf("Not found\n");
      break;

    case 0:
      freePlatform();
      return 0;

    default:
      printf("Not a valid option\n");
    }
  }

  return 0;
}
