#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "common.h"

int main(void) {
  key_t key = ftok("/tmp", 'A');
  if (key == -1) {
    perror("ftok");
    exit(1);
  }

  int qid = msgget(key, IPC_CREAT | 0666);
  if (qid == -1) {
    perror("msgget");
    exit(1);
  }

  struct msgbuf buf;

  /* Получаем полный путь текущего каталога с помощью утилиты pwd */
  FILE *fp = popen("pwd", "r");
  if (!fp) {
    perror("popen pwd");
    exit(1);
  }

  if (!fgets(buf.mtext, MAX_TEXT, fp)) {
    fprintf(stderr, "Failed to read pwd output\n");
    pclose(fp);
    exit(1);
  }
  pclose(fp);
  buf.mtext[strcspn(buf.mtext, "\r\n")] = '\0';

  buf.mtype = 1;
  if (msgsnd(qid, &buf, strlen(buf.mtext) + 1, 0) == -1) {
    perror("msgsnd directory");
    exit(1);
  }

  /* Находим обычные файлы текущего каталога с подстрокой "define" через grep */
  fp = popen("grep -I -d skip -l \"define\" *", "r");
  if (!fp) {
    perror("popen grep");
    exit(1);
  }

  char line[MAX_TEXT];
  int files_sent = 0;

  while (fgets(line, sizeof(line), fp)) {
    line[strcspn(line, "\r\n")] = '\0';
    if (line[0] == '\0') {
      continue;
    }

    buf.mtype = 2;
    strncpy(buf.mtext, line, MAX_TEXT - 1);
    buf.mtext[MAX_TEXT - 1] = '\0';

    if (msgsnd(qid, &buf, strlen(buf.mtext) + 1, 0) == -1) {
      perror("msgsnd file");
      pclose(fp);
      exit(1);
    }
    files_sent++;
  }
  pclose(fp);

  printf("Client: PID=%d, sent directory and %d files to queue id=%d\n",
         getpid(), files_sent, qid);
  return 0;
}