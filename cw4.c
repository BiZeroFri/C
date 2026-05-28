/* 
 program realizuje "problem producenta i konsumenta"
 ----------------------------------------------------------------------
 Autor: Wiktoria Brozek,                             Bochnia, 18.04.2026
 ----------------------------------------------------------------------
*/ 

#define _POSIX_C_SOURCE 200112L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>
#include <string.h>

// rózne porcje danych dla producenta i konsumenta
#define PROD_BUF 10
#define KONS_BUF 7

void wypisz_status(const char *rola, const char *towar, ssize_t rozmiar) {
    write(STDOUT_FILENO, rola, strlen(rola));
    write(STDOUT_FILENO, ": [", 3);
    write(STDOUT_FILENO, towar, rozmiar);
    write(STDOUT_FILENO, "]\n", 2);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        const char err[] = "NIE ZAPOMNIJ!!!: ./program <plik_wej> <plik_wyj>\n";
        write(STDERR_FILENO, err, sizeof(err) - 1);
        exit(EXIT_FAILURE);
    }

    int fd[2]; // fd[0]-odczyt, fd[1]-zapis
    if (pipe(fd) == -1) {
        perror("pipe error");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork error");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        //KONSUMENT
        close(fd[1]); // konsument nie pisze do potoku
        
        int file_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (file_out == -1) { perror("open out"); exit(1); }

        char buffer[KONS_BUF];
        ssize_t n_read;
        srand(time(NULL) ^ getpid()); // dla konsumenta

        while ((n_read = read(fd[0], buffer, KONS_BUF)) > 0) {
            // ypisanie towaru na ekran 
            wypisz_status("  [KONSUMENT]", buffer, n_read);

            // zapis do pliku
            if (write(file_out, buffer, n_read) == -1) {
                perror("write file error");
                exit(1);
            }

            // usypianie
            sleep(rand() % 5); 
        }

        close(file_out);
        close(fd[0]);
        _exit(0);

    } else {
        //PRODUCENT
        close(fd[0]); // producent nie czyta z potoku
        
        int file_in = open(argv[1], O_RDONLY);
        if (file_in == -1) { perror("open in"); exit(1); }

        char buffer[PROD_BUF];
        ssize_t n_read;
        srand(time(NULL));

        while ((n_read = read(file_in, buffer, PROD_BUF)) > 0) {
            wypisz_status("[PRODUCENT]", buffer, n_read);

            // Przesłanie  do potoku !!!
            if (write(fd[1], buffer, n_read) == -1) {
                perror("write pipe error");
                exit(1);
            }

            // usypianie
            sleep(rand() % 5); 
        }

        close(file_in);
        close(fd[1]); //  koniec danych dla konsumenta

        wait(NULL); // Czekanie na zakończenie konsumenta
        
        const char msg[] = "\nZakonczono\n";
        write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    }

    return 0;
}