#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    // 1. mkdir brankas_kedai
    pid = fork();
    if (pid == 0) {
        execl("/bin/mkdir", "mkdir", "brankas_kedai", NULL);
        perror("mkdir failed");
        exit(EXIT_FAILURE);
    }
    wait(&status);
    if (status != 0) {
        printf("[ERROR] Aiya! Proses gagal, file atau folder tidak ditemukan.\n");
        exit(EXIT_FAILURE);
    }

    // 2. copy buku_hutang.csv
    pid = fork();
    if (pid == 0) {
        execl("/bin/cp", "cp", "buku_hutang.csv", "brankas_kedai/", NULL);
        perror("cp failed");
        exit(EXIT_FAILURE);
    }
    wait(&status);
    if (status != 0) {
        printf("[ERROR] Aiya! Proses gagal, file atau folder tidak ditemukan.\n");
        exit(EXIT_FAILURE);
    }

    // 3. grep "Belum Lunas"
    pid = fork();
    if (pid == 0) {
        execl("/bin/sh", "sh", "-c",
              "grep 'Belum Lunas' buku_hutang.csv > brankas_kedai/daftar_penunggak.txt",
              NULL);
        perror("grep failed");
        exit(EXIT_FAILURE);
    }
    wait(&status);
    if (status != 0) {
        printf("[ERROR] Aiya! Proses gagal, file atau folder tidak ditemukan.\n");
        exit(EXIT_FAILURE);
    }

    // 4. zip folder
    pid = fork();
    if (pid == 0) {
        execl("/usr/bin/zip", "zip", "-r", "rahasia_muthu.zip", "brankas_kedai", NULL);
        perror("zip failed");
        exit(EXIT_FAILURE);
    }
    wait(&status);
    if (status != 0) {
        printf("[ERROR] Aiya! Proses gagal, file atau folder tidak ditemukan.\n");
        exit(EXIT_FAILURE);
    }

    printf("[INFO] Huhh, selamat! Buku hutang dan daftar penagihan berhasil diamankan.\n");

    return 0;
}
