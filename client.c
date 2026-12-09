#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "common.h"

int file_has_define(const char *filename) {
  FILE *f = fopen(filename, "r");
  if (!f) {
    return 0;
  }

  char line[LINE_SIZE];
  int found = 0;
  while (fgets(line, sizeof(line), f)) {
    if (strstr(line, "define")) {
      found = 1;
      break;
    }
  }
  fclose(f);
  return found;
}

int main(void) {
  key_t key = ftok("/tmp", 'A');
  if (key == -1) {
    fprintf(stderr, "ftok failed\n");
    exit(1);
  }

  int qid = msgget(key, IPC_CREAT | 0666);
  if (qid == -1) {
    fprintf(stderr, "msgget failed\n");
    exit(1);
  }

  struct msg_buf buf;

  char cwd[MAX_TEXT];
  if (!getcwd(cwd, sizeof(cwd))) {
    fprintf(stderr, "getcwd failed\n");
    exit(1);
  }

  buf.mtype = 1;
  strncpy(buf.mtext, cwd, MAX_TEXT - 1);
  buf.mtext[MAX_TEXT - 1] = '\0';
  if (msgsnd(qid, &buf, strlen(buf.mtext) + 1, 0) == -1) {
    fprintf(stderr, "msgsnd directory failed\n");
    exit(1);
  }

  DIR *d = opendir(".");
  if (!d) {
    fprintf(stderr, "opendir failed\n");
    exit(1);
  }

  struct dirent *entry;
  struct stat st;
  int files_sent = 0;

  while ((entry = readdir(d))) {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
      continue;
    }

    if (stat(entry->d_name, &st) == -1) {
      continue;
    }

    if (S_ISREG(st.st_mode) && file_has_define(entry->d_name)) {
      buf.mtype = 2;
      strncpy(buf.mtext, entry->d_name, MAX_TEXT - 1);
      buf.mtext[MAX_TEXT - 1] = '\0';
      if (msgsnd(qid, &buf, strlen(buf.mtext) + 1, 0) == -1) {
        fprintf(stderr, "msgsnd file failed\n");
        exit(1);
      }
      files_sent++;
    }
  }
  closedir(d);

  printf("Client: PID=%d, sent directory and %d files to queue id=%d\n",
         getpid(), files_sent, qid);
  return 0;
}