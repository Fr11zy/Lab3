#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>

#define MAX_TEXT 512
#define LINE_SIZE 1024
#define MAX_FILES 128

struct msg_buf {
    long mtype;
    char mtext[MAX_TEXT];
};

struct file_info {
  char name[MAX_TEXT];
  time_t btime;
};

#endif /* COMMON_H */