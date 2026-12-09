#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "common.h"

time_t get_creation_time(const char* filename) {
  struct statx stx;
  if (statx(AT_FDCWD, filename, 0, STATX_BTIME, &stx) == 0 &&
      (stx.stx_mask & STATX_BTIME)) {
    return stx.stx_btime.tv_sec;
  }
  return 0;
} 

int compare_files(const void* a, const void* b) {
  const struct file_info* fa = (const struct file_info*)a;
  const struct file_info* fb = (const struct file_info*)b;
  if (fa->btime < fb->btime) return -1;
  if (fa->btime > fb->btime) return 1;
  return 0;
}

int main(void) {
  key_t key = ftok("/tmp", 'A');
  if (key == -1) {
    fprintf(stderr, "ftok failed\n");
    exit(1);
  }

  int qid = msgget(key, 0);
  if (qid == -1) {
    fprintf(stderr, "msgget failed\n");
    exit(1);
  }

  struct msg_buf buf;
  struct file_info files[MAX_FILES];
  char dir[MAX_TEXT] = "";
  int file_count = 0;
  int got = 0;

  while (msgrcv(qid, &buf, MAX_TEXT, 0, IPC_NOWAIT) != -1) {
    got = 1;
    if (buf.mtype == 1) {
      strcpy(dir, buf.mtext);
    } else if (buf.mtype == 2) {
      if (file_count < MAX_FILES) {
        strcpy(files[file_count].name, buf.mtext);
        files[file_count].btime = get_creation_time(buf.mtext);
        file_count++;
      }
    }
  }

  if (!got) {
    fprintf(stderr, "queue is empty\n");
    exit(1);
  }

  qsort(files, file_count, sizeof(struct file_info), compare_files);

  printf("Current directory: %s\n", dir);
  printf("Sorted files by creation time:\n");
  for (int i = 0; i < file_count; i++) {
    char time_str[64];
    struct tm* tm = localtime(&files[i].btime);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm);
    printf("  %s - %s\n", files[i].name, time_str);
  }

  struct msqid_ds ds;
  if (msgctl(qid, IPC_STAT, &ds) == -1) {
    fprintf(stderr, "msgctl IPC_STAT failed\n");
    exit(1);
  }

  printf("Last sender PID: %d\n", ds.msg_lspid);
  printf("Max queue bytes: %lu\n", (unsigned long)ds.msg_qbytes);

  getchar();

  if (msgctl(qid, IPC_RMID, NULL) == -1) {
    fprintf(stderr, "msgctl IPC_RMID failed\n");
    exit(1);
  }
  printf("Queue deleted\n");

  return 0;
}