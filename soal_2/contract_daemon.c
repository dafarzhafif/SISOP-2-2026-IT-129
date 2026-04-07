#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <sys/stat.h>

void get_time(char *buf) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, 100, "%Y-%m-%d %H:%M:%S", tm_info);
}

void write_log(const char *msg) {
    FILE *f = fopen("work.log", "a");
    if (f) {
        fprintf(f, "%s\n", msg);
        fclose(f);
    }
}

void create_contract() {
    FILE *f = fopen("contract.txt", "w");
    char timebuf[100];
    get_time(timebuf);

    fprintf(f, "A promise to keep going, even when unseen.\n");
    fprintf(f, "created at: %s\n", timebuf);
    fclose(f);
}

int main() {
    pid_t pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);

    setsid();
    srand(time(NULL));

    while (1) {
        // log tiap 5 detik
        char *status[] = {"[awake]", "[drifting]", "[numbness]"};
        int r = rand() % 3;

        char logmsg[200];
        sprintf(logmsg, "still working... %s", status[r]);
        write_log(logmsg);

        struct stat st;
        if (stat("contract.txt", &st) != 0) {
            // file hilang
            create_contract();

            char timebuf[100];
            get_time(timebuf);

            FILE *f = fopen("contract.txt", "a");
            fprintf(f, "restored at: %s\n", timebuf);
            fclose(f);
        }

        sleep(5);
    }

    return 0;
}
