#ifndef COMMON_H
#define COMMON_H

#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <time.h>

#define MAX_TEXT 512
#define MAX_FILES 128

struct msgbuf {
  long mtype;
  char mtext[MAX_TEXT];
};

struct file_info {
  char name[MAX_TEXT];
  time_t btime;
};

#endif /* COMMON_H */