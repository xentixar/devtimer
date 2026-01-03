#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define STATE_FILE ".devtimer"

typedef struct {
  int running;
  time_t start_time;
  int sessions;
  int seconds;
} State;

void print_usage() {
  printf("Usage:\n  devtimer start minutes\n  devtimer stop\n  devtimer stats");
}

char *get_path() {
  static char path[512];
  sprintf(path, "%s/%s", getenv("HOME"), STATE_FILE);
  return path;
}

void load_state(State *s) {
  FILE *fp = fopen(get_path(), "rb");
  if (!fp) {
    memset(s, 0, sizeof(State));
    return;
  }

  fread(s, sizeof(State), 1, fp);
  fclose(fp);
}

void save_state(State *s) {
  FILE *fp = fopen(get_path(), "wb");
  if (!fp) {
    return;
  }

  fwrite(s, sizeof(State), 1, fp);
  fclose(fp);
}

void start(int minutes) {
  State state;
  load_state(&state);

  if (state.running) {
    printf("The timer is already running!\n");
    return;
  }

  state.running = 1;
  state.start_time = time(NULL);
  save_state(&state);

  printf("The timer is focused for %d minutes.\n", minutes);
  sleep(minutes * 60);

  load_state(&state);
  if (state.running) {
    time_t end = time(NULL);
    state.running = 0;
    state.seconds += (end - state.start_time);
    state.sessions++;
    save_state(&state);
    printf("Time up!!\n");
  }
}

void stop() {
  State state;
  load_state(&state);

  if (!state.running) {
    printf("Timer is not running!!\n");
    return;
  }

  time_t end = time(NULL);
  state.running = 0;
  state.seconds += (end - state.start_time);
  state.sessions++;
  save_state(&state);

  printf("Timer has stopped!!\n");
}

void stats() {
  State state;
  load_state(&state);

  printf("Total focused time: %.2f minutes\n", (double)(state.seconds / 60.0));
  printf("Total session: %d\n", state.sessions);

  if (state.running) {
    printf("The timer is running now\n");
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_usage();
    return 1;
  }

  if (strcmp(argv[1], "start") == 0) {
    if (argc != 3) {
      print_usage();
      return 1;
    }

    start(atoi(argv[2]));
  } else if (strcmp(argv[1], "stop") == 0) {
    stop();
  } else if (strcmp(argv[1], "stats") == 0) {
    stats();
  } else {
    print_usage();
    return 1;
  }
  return 0;
}
