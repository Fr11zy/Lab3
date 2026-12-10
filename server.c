#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "common.h"

time_t get_creation_time(const char *filepath) {
  char cmd[MAX_TEXT * 2 + 64];
  snprintf(cmd, sizeof(cmd), "stat -c '%%W' '%s'", filepath);

  FILE *fp = popen(cmd, "r");
  if (!fp) {
    return 0;
  }

  long long btime = 0;
  if (fscanf(fp, "%lld", &btime) < 1) {
    pclose(fp);
    return 0;
  }
  pclose(fp);

  return (time_t)(btime);
}

int compare_files(const void *a, const void *b) {
  const struct file_info *fa = (const struct file_info *)a;
  const struct file_info *fb = (const struct file_info *)b;
  if (fa->btime < fb->btime) return -1;
  if (fa->btime > fb->btime) return 1;
  return 0;
}

int main(void) {
  key_t key = ftok("/tmp", 'A');
  if (key == -1) {
    perror("ftok");
    exit(1);
  }

  int qid = msgget(key, 0666);
  for (int i = 0; i < 10 && qid == -1 && errno == ENOENT; i++) {
    sleep(1);
    qid = msgget(key, 0666);
  }
  if (qid == -1) {
    perror("msgget");
    exit(1);
  }

  struct msgbuf buf;
  struct file_info files[MAX_FILES];
  char dir[MAX_TEXT] = "";
  int file_count = 0;
  int got = 0;

  errno = 0;
  while (msgrcv(qid, &buf, MAX_TEXT, 0, IPC_NOWAIT) != -1) {
    got = 1;
    buf.mtext[MAX_TEXT - 1] = '\0';

    if (buf.mtype == 1) {
      strncpy(dir, buf.mtext, MAX_TEXT - 1);
      dir[MAX_TEXT - 1] = '\0';
    } else if (buf.mtype == 2) {
      if (file_count < MAX_FILES) {
        strncpy(files[file_count].name, buf.mtext, MAX_TEXT - 1);
        files[file_count].name[MAX_TEXT - 1] = '\0';
        files[file_count].btime = get_creation_time(files[file_count].name);
        file_count++;
      }
    }
    errno = 0;
  }

  if (errno != ENOMSG) {
    perror("msgrcv");
    exit(1);
  }

  if (!got) {
    fprintf(stderr, "Queue is empty\n");
    exit(1);
  }

  qsort(files, file_count, sizeof(struct file_info), compare_files);

  printf("Current directory: %s\n", dir);
  printf("Sorted files by creation time:\n");
  for (int i = 0; i < file_count; i++) {
    char time_str[64] = "unknown";
    struct tm *tm = localtime(&files[i].btime);
    if (tm) {
      strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm);
    }
    printf("  %s - %s\n", files[i].name, time_str);
  }

  struct msqid_ds ds;
  if (msgctl(qid, IPC_STAT, &ds) == -1) {
    perror("msgctl IPC_STAT");
    exit(1);
  }

  printf("Last sender PID: %d\n", ds.msg_lspid);
  printf("Max queue bytes: %lu\n", (unsigned long)ds.msg_qbytes);

  printf("Press Enter to delete the queue...");
  getchar();

  if (msgctl(qid, IPC_RMID, NULL) == -1) {
    perror("msgctl IPC_RMID");
    exit(1);
  }
  printf("Queue deleted\n");

  return 0;
}